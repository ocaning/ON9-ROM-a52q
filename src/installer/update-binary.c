/* ON9 kurucusu (update-binary). Recovery cagirir: update-binary <surum> <cikti fd> <zip | @block.map>
 * Sira: cihaz denetimi -> paketteki butun girdilerin CRC'si -> (yama ise) yerindeki sistemin bu yamaya ait oldugunun denetimi -> bolumleri birak
 *       -> super verisi (parca: ac, yaz, diskten geri oku, SHA-256) -> bolum tablosu -> dtbo -> boot. Tablo ve boot en son yazilir.
 * Acilmis icerigin SHA-256'si paket uretilirken (paket.py dogrula) ve yazdiktan sonra diskten denetlenir; indirme bozulmasini ilk yazmadan once CRC yakalar.
 * super verisi: pN.br = brotli (system, product), pN.gz = gzip (vendor, odm, yama paketleri).
 * Statik derlenir; zip, inflate, SHA-256 ve block.map okuyucu buradadir, brotli acicisi kurucu/brotli icindeki Google kaynagidir (MIT).
 * Sinama: -DSINAMA ile bolum yollari ON9_KOK klasorundeki dosyalardir. */
#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/mount.h>
#include <linux/dm-ioctl.h>
#include <linux/fs.h>
#include <pthread.h>
#include <stddef.h>
#include <signal.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>
#include <brotli/decode.h>
#define LZ4_HC_STATIC_LINKING_ONLY
#include "lz4/lz4hc.h"
#ifdef __aarch64__
#include <arm_acle.h>
#include <arm_neon.h>
#include <sys/auxv.h>
#endif
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
#define MB ((u64)1 << 20)
#ifndef ISCI
#define ISCI 4
#endif

/* ---- ekran ---- */
static FILE *cik; static pthread_mutex_t kilit = PTHREAD_MUTEX_INITIALIZER;
static void yaz(const char *f, ...) { va_list a; char b[512]; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); pthread_mutex_lock(&kilit); fprintf(cik, "ui_print %s\nui_print\n", b); fflush(cik); pthread_mutex_unlock(&kilit); fprintf(stderr, "ON9: %s\n", b); }
static void oran(double x) { pthread_mutex_lock(&kilit); fprintf(cik, "set_progress %.3f\n", x); fflush(cik); pthread_mutex_unlock(&kilit); }
static void dur(const char *kod, const char *tr, const char *en) { yaz(" "); yaz("HATA / ERROR %s", kod); yaz("%s", tr); yaz("%s", en); exit(1); }

/* ---- paket okuma: dosya ya da block.map araliklari ---- */
typedef struct { u64 bas, fiz, boy; } Aralik;            /* paketteki konum, aygittaki konum, uzunluk */
static int pfd = -1, arn; static Aralik *ar; static u64 pboy;
static int tam_oku(int fd, void *b, size_t n, u64 o) { u8 *p = b; while (n) { ssize_t r = pread(fd, p, n, o); if (r < 0 && errno == EINTR) continue; if (r <= 0) return -1; p += r; o += r; n -= r; } return 0; }
static int pk_oku(void *b, u64 o, size_t n) {
    u8 *p = b; if (o > pboy || n > pboy - o) return -1;
    while (n) {
        int l = 0, h = arn - 1; while (l < h) { int m = (l + h + 1) / 2; if (ar[m].bas <= o) l = m; else h = m - 1; }
        u64 i = o - ar[l].bas, k = ar[l].boy - i; if (k > n) k = n;
        if (tam_oku(pfd, p, k, ar[l].fiz + i)) return -1;
        p += k; o += k; n -= k;
    }
    return 0;
}
static int pk_ac(const char *y) {
    if (y[0] != '@') { struct stat s; pfd = open(y, O_RDONLY | O_CLOEXEC); if (pfd < 0 || fstat(pfd, &s)) return -1; pboy = s.st_size; ar = malloc(sizeof *ar); ar[0] = (Aralik){0, 0, pboy}; arn = 1; return 0; }
    FILE *f = fopen(y + 1, "re"); char d[512]; unsigned long long n, b, k, x, z; if (!f) return -1;
    if (fscanf(f, "%511s %llu %llu %llu", d, &n, &b, &k) != 4 || !b || !k || k > 1000000) return -1;
    ar = calloc(k, sizeof *ar); u64 t = 0;
    for (u64 i = 0; i < k; i++) { if (fscanf(f, "%llu %llu", &x, &z) != 2 || z <= x) return -1; ar[i] = (Aralik){t, x * b, (z - x) * b}; t += (z - x) * b; }
    fclose(f); if (t < n) return -1; pboy = n; arn = k;
#ifdef SINAMA
    if (getenv("ON9_VERI")) snprintf(d, sizeof d, "%s", getenv("ON9_VERI"));
#endif
    pfd = open(d, O_RDONLY | O_CLOEXEC); return pfd < 0 ? -1 : 0;
}

/* ---- zip dizini (zip64 dahil) ---- */
typedef struct { char ad[128]; u16 yontem; u32 crc; u64 sb, ab, veri; } Girdi;
static Girdi *gir; static int girn;
static u16 r16(const u8 *p) { return p[0] | p[1] << 8; } static u32 r32(const u8 *p) { return r16(p) | (u32)r16(p + 2) << 16; } static u64 r64(const u8 *p) { return r32(p) | (u64)r32(p + 4) << 32; }
static int zip_ac(void) {
    size_t kn = pboy < 66000 ? pboy : 66000; u8 *k = malloc(kn); if (pk_oku(k, pboy - kn, kn)) return -1;
    long e = -1; for (long i = (long)kn - 22; i >= 0; i--) if (r32(k + i) == 0x06054b50 && (size_t)i + 22 + r16(k + i + 20) == kn) { e = i; break; }
    if (e < 0) return -1;
    u64 say = r16(k + e + 10), boy = r32(k + e + 12), yer = r32(k + e + 16);
    if (e >= 20 && r32(k + e - 20) == 0x07064b50) { u8 z[56]; if (pk_oku(z, r64(k + e - 12), 56) || r32(z) != 0x06064b50) return -1; say = r64(z + 32); boy = r64(z + 40); yer = r64(z + 48); }
    free(k); if (!say || say > 4096 || boy > 16 * MB) return -1;
    u8 *d = malloc(boy), *p = d, *s = d + boy; if (pk_oku(d, yer, boy)) return -1;
    gir = calloc(say, sizeof *gir);
    for (u64 i = 0; i < say; i++) {
        if (s - p < 46 || r32(p) != 0x02014b50) return -1;
        Girdi *g = gir + girn++; u32 a = r16(p + 28), x = r16(p + 30), y = r16(p + 32); u64 lh = r32(p + 42); if ((u64)(s - p) < 46 + (u64)a + x + y || a >= sizeof g->ad) return -1;
        memcpy(g->ad, p + 46, a); g->yontem = r16(p + 10); g->crc = r32(p + 16); g->sb = r32(p + 20); g->ab = r32(p + 24);
        for (u8 *q = p + 46 + a, *w = q + x; w - q >= 4;) {
            u32 t = r16(q), l = r16(q + 2); u8 *v = q + 4, *vs = v + l; if (vs > w) return -1;
            if (t == 1) { if (g->ab == 0xffffffff) { if (vs - v < 8) return -1; g->ab = r64(v); v += 8; } if (g->sb == 0xffffffff) { if (vs - v < 8) return -1; g->sb = r64(v); v += 8; } if (lh == 0xffffffff) { if (vs - v < 8) return -1; lh = r64(v); } }
            q = vs;
        }
        u8 h[30]; if (pk_oku(h, lh, 30) || r32(h) != 0x04034b50) return -1;
        g->veri = lh + 30 + r16(h + 26) + r16(h + 28); if (g->veri > pboy || g->sb > pboy - g->veri || (g->yontem != 0 && g->yontem != 8) || (g->yontem == 0 && g->sb != g->ab)) return -1;
        p += 46 + a + x + y;
    }
    free(d); return 0;
}
static Girdi *bul(const char *ad) { for (int i = 0; i < girn; i++) if (!strcmp(gir[i].ad, ad)) return gir + i; return 0; }

/* ---- CRC-32 ---- */
static u32 ct[8][256]; static int crc_hw, sha_hw;
#ifdef __aarch64__
__attribute__((target("+crc"))) static u32 crc_arm(u32 c, const u8 *p, size_t n) { while (n >= 8) { u64 v; memcpy(&v, p, 8); c = __crc32d(c, v); p += 8; n -= 8; } while (n--) c = __crc32b(c, *p++); return c; }
#endif
static void crc_kur(void) { for (int i = 0; i < 256; i++) { u32 c = i; for (int j = 0; j < 8; j++) c = c & 1 ? c >> 1 ^ 0xedb88320u : c >> 1; ct[0][i] = c; } for (int i = 0; i < 256; i++) for (int k = 1; k < 8; k++) ct[k][i] = ct[k - 1][i] >> 8 ^ ct[0][ct[k - 1][i] & 255]; }
static u32 crc(u32 c, const u8 *p, size_t n) {
    c = ~c;
#ifdef __aarch64__
    if (crc_hw) return ~crc_arm(c, p, n);
#endif
    while (n >= 8) { u32 a = r32(p) ^ c, b = r32(p + 4); c = ct[7][a & 255] ^ ct[6][a >> 8 & 255] ^ ct[5][a >> 16 & 255] ^ ct[4][a >> 24] ^ ct[3][b & 255] ^ ct[2][b >> 8 & 255] ^ ct[1][b >> 16 & 255] ^ ct[0][b >> 24]; p += 8; n -= 8; }
    while (n--) c = c >> 8 ^ ct[0][(c ^ *p++) & 255];
    return ~c;
}

/* ---- SHA-256 (FIPS 180-4) ---- */
static const u32 K[64] = {0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
typedef struct { u32 h[8]; u64 n; u8 b[64]; } Sha;
#ifdef __aarch64__
__attribute__((target("+crypto"))) static void sha_arm(u32 *h, const u8 *p, size_t n) {
    uint32x4_t a = vld1q_u32(h), e = vld1q_u32(h + 4);
    for (; n; n--, p += 64) {
        uint32x4_t a0 = a, e0 = e, w[4], t, x; for (int i = 0; i < 4; i++) w[i] = vreinterpretq_u32_u8(vrev32q_u8(vld1q_u8(p + 16 * i)));
        for (int i = 0; i < 16; i++) {
            if (i >= 4) w[i & 3] = vsha256su1q_u32(vsha256su0q_u32(w[i & 3], w[(i + 1) & 3]), w[(i + 2) & 3], w[(i + 3) & 3]);
            t = vaddq_u32(w[i & 3], vld1q_u32(K + 4 * i)); x = a; a = vsha256hq_u32(a, e, t); e = vsha256h2q_u32(e, x, t);
        }
        a = vaddq_u32(a, a0); e = vaddq_u32(e, e0);
    }
    vst1q_u32(h, a); vst1q_u32(h + 4, e);
}
#endif
#define RR(x, n) ((x) >> (n) | (x) << (32 - (n)))
#ifdef HIZLI_SHA                       /* yalniz bilgisayardaki sinama: OpenSSL */
void sha256_block_data_order(void *, const void *, size_t);
#endif
static void sha_blok(u32 *h, const u8 *p, size_t n) {
#ifdef HIZLI_SHA
    { u32 c[64]; memcpy(c, h, 32); sha256_block_data_order(c, p, n); memcpy(h, c, 32); return; }
#endif
#ifdef __aarch64__
    if (sha_hw) { sha_arm(h, p, n); return; }
#endif
    for (; n; n--, p += 64) {
        u32 w[64], s[8]; for (int i = 0; i < 16; i++) w[i] = __builtin_bswap32(r32(p + 4 * i));
        for (int i = 16; i < 64; i++) w[i] = w[i - 16] + (RR(w[i - 15], 7) ^ RR(w[i - 15], 18) ^ w[i - 15] >> 3) + w[i - 7] + (RR(w[i - 2], 17) ^ RR(w[i - 2], 19) ^ w[i - 2] >> 10);
        memcpy(s, h, 32);
        for (int i = 0; i < 64; i++) { u32 a = s[7] + (RR(s[4], 6) ^ RR(s[4], 11) ^ RR(s[4], 25)) + ((s[4] & s[5]) ^ (~s[4] & s[6])) + K[i] + w[i], b = (RR(s[0], 2) ^ RR(s[0], 13) ^ RR(s[0], 22)) + ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2])); memmove(s + 1, s, 28); s[4] += a; s[0] = a + b; }
        for (int i = 0; i < 8; i++) h[i] += s[i];
    }
}
static void sha_bas(Sha *s) { static const u32 h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19}; memcpy(s->h, h, 32); s->n = 0; }
static void sha_ek(Sha *s, const u8 *p, size_t n) { size_t k = s->n & 63; s->n += n; if (k) { size_t a = 64 - k; if (a > n) a = n; memcpy(s->b + k, p, a); p += a; n -= a; if (k + a < 64) return; sha_blok(s->h, s->b, 1); } if (n / 64) sha_blok(s->h, p, n / 64); memcpy(s->b, p + (n & ~(size_t)63), n & 63); }
static void sha_son(Sha *s, char *o) { u64 b = s->n * 8; u8 z = 0x80, l[8]; sha_ek(s, &z, 1); z = 0; while ((s->n & 63) != 56) sha_ek(s, &z, 1); for (int i = 0; i < 8; i++) l[i] = b >> (56 - 8 * i); sha_ek(s, l, 8); for (int i = 0; i < 8; i++) sprintf(o + 8 * i, "%08x", s->h[i]); }

/* ---- inflate (RFC 1951), akis halinde ---- */
#define HB 10
#define PEN 32768u
typedef struct { u16 hiz[1 << HB], say[16], sem[288]; } Huf;
typedef int (*Bosalt)(void *, const u8 *, size_t);
typedef struct { u64 yer, kal; u8 *g, *p, *e, *o; size_t k; u64 bb, top; int bn, bos; Bosalt f; void *fa; Huf L, D; } Acici;
#define GB (1u << 20)
#ifndef GIRB
#define GIRB GB                       /* girdi arabellegi; sinamada kucultulur ki arabellek sinirlari sik denensin */
#endif
static int ac_fd = -1;                /* 0 ve ustu: sikistirilmis veri paketten degil, bu dosyadan (boot bolumu) okunur */
static int doldur(Acici *s) { size_t n = s->kal < GIRB ? s->kal : GIRB; if (!n) return 0; if (ac_fd < 0 ? pk_oku(s->g, s->yer, n) : tam_oku(ac_fd, s->g, n, s->yer)) return -1; s->yer += n; s->kal -= n; s->p = s->g; s->e = s->g + n; return 1; }
static inline int bit_al(Acici *s) {
#ifndef ESKI_HATA
    if (s->bn > 56) return 0;           /* bn 64 olabilir (yavas yol 56'dan 64'e doldurur); asagidaki v << 64 veriyi bozardi */
#endif
    if (s->e - s->p >= 8) { u64 v; memcpy(&v, s->p, 8); s->bb |= v << s->bn; s->p += (63 - s->bn) >> 3; s->bn |= 56; return 0; }
    while (s->bn <= 56) { if (s->p == s->e) { int r = doldur(s); if (r < 0) return -1; if (!r) { if (++s->bos > 8) return -1; s->bn += 8; continue; } } s->bb |= (u64)*s->p++ << s->bn; s->bn += 8; }
    return 0;
}
static inline u32 bit(Acici *s, int n) { u32 v = s->bb & (((u64)1 << n) - 1); s->bb >>= n; s->bn -= n; return v; }
static int huf_kur(Huf *h, const u8 *l, int n) {
    u16 y[16]; int kal = 1; memset(h->say, 0, sizeof h->say); memset(h->hiz, 0, sizeof h->hiz); for (int i = 0; i < n; i++) h->say[l[i]]++;
    h->say[0] = 0; for (int i = 1; i < 16; i++) { kal = kal * 2 - h->say[i]; if (kal < 0) return -1; }
    y[1] = 0; for (int i = 1; i < 15; i++) y[i + 1] = y[i] + h->say[i]; for (int i = 0; i < n; i++) if (l[i]) h->sem[y[l[i]]++] = i;
    for (int b = 1, kod = 0, k = 0; b <= HB; b++, kod <<= 1) for (int j = 0; j < h->say[b]; j++, kod++, k++) { u32 t = 0; for (int q = 0; q < b; q++) t |= (kod >> q & 1) << (b - 1 - q); for (; t < 1u << HB; t += 1u << b) h->hiz[t] = h->sem[k] << 4 | b; }
    return 0;
}
static inline int coz(Acici *s, const Huf *h) {
    u32 v = h->hiz[s->bb & ((1u << HB) - 1)]; if (v) { s->bb >>= v & 15; s->bn -= v & 15; return v >> 4; }
    int kod = 0, ilk = 0, i = 0; for (int b = 1; b < 16; b++) { kod |= s->bb >> (b - 1) & 1; int c = h->say[b]; if (kod - c < ilk) { s->bb >>= b; s->bn -= b; return h->sem[i + kod - ilk]; } i += c; ilk = (ilk + c) << 1; kod <<= 1; }
    return -1;
}
static int bosalt(Acici *s) { size_t n = s->k - PEN; if (n && s->f(s->fa, s->o + PEN, n)) return -1; memmove(s->o, s->o + n, PEN); s->k = PEN; return 0; }
static int ac_(Acici *s) {
    static const u16 lb[] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258}, db[] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
    static const u8 le[] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0}, de[] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13}, sr[] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
    const size_t SON = PEN + GB; int son; u8 l[320];
    do {
        if (bit_al(s)) return -1; son = bit(s, 1); int t = bit(s, 2);
        if (t == 0) {
            bit(s, s->bn & 7); if (bit_al(s)) return -1; u32 n = bit(s, 16), m = bit(s, 16); if ((n ^ m) != 0xffff) return -1;
            while (n && s->bn >= 8) { if (s->k >= SON && bosalt(s)) return -1; s->o[s->k++] = bit(s, 8); s->top++; n--; }
            if (n) { s->bb = 0; s->bn = 0; }
            while (n) { if (s->p == s->e && doldur(s) <= 0) return -1; if (s->k >= SON && bosalt(s)) return -1; size_t c = s->e - s->p; if (c > n) c = n; if (c > SON - s->k) c = SON - s->k; memcpy(s->o + s->k, s->p, c); s->p += c; s->k += c; s->top += c; n -= c; }
            continue;
        }
        if (t == 3) return -1;
        if (t == 1) { memset(l, 8, 144); memset(l + 144, 9, 112); memset(l + 256, 7, 24); memset(l + 280, 8, 8); if (huf_kur(&s->L, l, 288)) return -1; memset(l, 5, 30); if (huf_kur(&s->D, l, 30)) return -1; }
        else {
            int nl = bit(s, 5) + 257, nd = bit(s, 5) + 1, nc = bit(s, 4) + 4, i; if (nl > 286 || nd > 30) return -1;
            memset(l, 0, 19); for (i = 0; i < nc; i++) { if (bit_al(s)) return -1; l[sr[i]] = bit(s, 3); } if (huf_kur(&s->L, l, 19)) return -1;
            for (i = 0; i < nl + nd;) { if (bit_al(s)) return -1; int c = coz(s, &s->L); if (c < 0) return -1; if (c < 16) { l[i++] = c; continue; } int v = 0, r; if (c == 16) { if (!i) return -1; v = l[i - 1]; r = 3 + bit(s, 2); } else if (c == 17) r = 3 + bit(s, 3); else r = 11 + bit(s, 7); if (i + r > nl + nd) return -1; while (r--) l[i++] = v; }
            if (!l[256]) return -1; u8 d[30]; memcpy(d, l + nl, nd); if (huf_kur(&s->L, l, nl) || huf_kur(&s->D, d, nd)) return -1;
        }
        for (;;) {
            if (bit_al(s)) return -1; if (s->k > SON - 300 && bosalt(s)) return -1;
            int c = coz(s, &s->L); if (c < 0) return -1; if (c < 256) { s->o[s->k++] = c; s->top++; c = coz(s, &s->L); if (c < 0) return -1; if (c < 256) { s->o[s->k++] = c; s->top++; continue; } if (bit_al(s)) return -1; }
            if (c == 256) break; c -= 257; if (c > 28) return -1; u32 n = lb[c] + bit(s, le[c]); int d = coz(s, &s->D); if (d < 0 || d > 29) return -1; u32 z = db[d] + bit(s, de[d]); if (z > s->top || z > PEN) return -1;
            u8 *a = s->o + s->k, *b = a - z; s->k += n; s->top += n;
            if (z >= 8) { u8 *x = a + n; do { memcpy(a, b, 8); a += 8; b += 8; } while (a < x); } else while (n--) *a++ = *b++;
        }
    } while (!son);
    if (s->bos && s->bn < 8 * s->bos) return -1;                             /* girdi bitmeden bitmis olmali */
    return bosalt(s);
}
static int ac(u64 yer, u64 boy, Bosalt f, void *fa, u64 *top) {
    Acici *s = calloc(1, sizeof *s); s->g = malloc(GIRB); s->o = calloc(1, PEN + GB + 64); s->p = s->e = s->g; s->yer = yer; s->kal = boy; s->k = PEN; s->f = f; s->fa = fa; int r = ac_(s); if (top) *top = s->top; free(s->g); free(s->o); free(s); return r;
}

/* ---- brotli, akis halinde: girdi tam bitmeli, artan bayt hata sayilir ---- */
static int br_ac(u64 yer, u64 boy, Bosalt f, void *fa, u64 *top) {
    BrotliDecoderState *s = BrotliDecoderCreateInstance(0, 0, 0); u8 *g = malloc(GIRB), *o = malloc(GB), *op = o; const u8 *gp = g; size_t gk = 0, ok = GB; u64 t = 0; int r = -1;
    while (s && g && o) {
        BrotliDecoderResult k = BrotliDecoderDecompressStream(s, &gk, &gp, &ok, &op, 0); if (k == BROTLI_DECODER_RESULT_ERROR) break;
        if (k == BROTLI_DECODER_RESULT_NEEDS_MORE_INPUT) { size_t n = boy < GIRB ? boy : GIRB; if (gk || !n || pk_oku(g, yer, n)) break; yer += n; boy -= n; gp = g; gk = n; continue; }
        size_t n = GB - ok; t += n; if (n && f(fa, o, n)) break; op = o; ok = GB; if (k == BROTLI_DECODER_RESULT_SUCCESS) { r = boy || gk ? -1 : 0; break; }
    }
    if (s) BrotliDecoderDestroyInstance(s); free(g); free(o); if (top) *top = t; return r;
}
static int brmi(const Girdi *g) { size_t n = strlen(g->ad); return n > 3 && !strcmp(g->ad + n - 3, ".br"); }
static int parca_ac(const Girdi *g, Bosalt f, void *fa, u64 *top) { return brmi(g) ? br_ac(g->veri, g->sb, f, fa, top) : ac(g->veri + 10, g->sb - 18, f, fa, top); }
#include "fark.h"

/* ---- bolum yazma ---- */
static char kok[256] = "/dev/block/by-name";
static int bol_ac(const char *ad, int kip) { char y[400]; snprintf(y, sizeof y, "%s/%s", kok, ad); int f = open(y, kip | O_CLOEXEC); if (f < 0 && (kip & O_DIRECT)) { f = open(y, (kip & ~O_DIRECT) | O_CLOEXEC); fprintf(stderr, "ON9: %s icin O_DIRECT yok, onbellekli\n", ad); } return f; }
static u64 bol_boy(const char *ad) { int f = bol_ac(ad, O_RDONLY); u64 n = 0; struct stat s; if (f < 0) return 0; if (ioctl(f, BLKGETSIZE64, &n) && !fstat(f, &s)) n = s.st_size; close(f); return n; }
static int tam_yaz(int fd, const u8 *p, size_t n, u64 o) { while (n) { ssize_t r = pwrite(fd, p, n, o); if (r < 0 && errno == EINTR) continue; if (r <= 0) return -1; p += r; o += r; n -= r; } return 0; }
#ifdef SINAMA
#include "fark_sina.h"
#endif
static int geri_oku(const char *ad, u64 o, u64 n, char *oz, void (*il)(u64)) {
    int f = bol_ac(ad, O_RDONLY | O_DIRECT); void *b; Sha s; if (f < 0 || posix_memalign(&b, 4096, MB)) return -1; posix_fadvise(f, o, n, POSIX_FADV_DONTNEED); sha_bas(&s);
    while (n) { size_t k = n < MB ? n : MB; if (tam_oku(f, b, k, o)) { free(b); close(f); return -1; } sha_ek(&s, b, k); o += k; n -= k; if (il) il(k); }
    free(b); close(f); sha_son(&s, oz); return 0;
}
typedef struct { int fd; u64 o, son; u8 *b; size_t k; Sha s; } Hedef;
static _Atomic u64 is_yapilan; static u64 is_top; static double or_bas, or_en;
static void ilerle(u64 n) { static _Atomic int son = -1; u64 y = atomic_fetch_add(&is_yapilan, n) + n; int x = is_top ? y * 200 / is_top : 0; int e = atomic_exchange(&son, x); if (e != x) oran(or_bas + (or_en - or_bas) * x / 200.0); }
static int hedefe(void *a, const u8 *p, size_t n) {
    Hedef *h = a; sha_ek(&h->s, p, n);
    while (n) { size_t c = MB - h->k; if (c > n) c = n; memcpy(h->b + h->k, p, c); h->k += c; p += c; n -= c; if (h->k == MB) { if (h->o + MB > h->son || tam_yaz(h->fd, h->b, MB, h->o)) return -1; h->o += MB; h->k = 0; ilerle(MB); } }
    return 0;
}
static int crc_f(void *a, const u8 *p, size_t n) { u32 *c = a; *c = crc(*c, p, n); return 0; }
typedef struct { u8 *b; u64 n, cap; } Bellek;
static int bellege(void *a, const u8 *p, size_t n) { Bellek *b = a; if (n > b->cap - b->n) return -1; memcpy(b->b + b->n, p, n); b->n += n; return 0; }
static u8 *al(const char *ad, u64 *boy) {
    Girdi *g = bul(ad); Bellek b = {0}; void *v; if (!g || g->ab > 128 * MB || posix_memalign(&v, 4096, g->ab + 4096)) return 0; b.b = v; b.cap = g->ab; memset(b.b + g->ab, 0, 4096);
    if (g->yontem == 0) { if (pk_oku(b.b, g->veri, g->sb)) return 0; b.n = g->sb; } else if (ac(g->veri, g->sb, bellege, &b, 0)) return 0;
    if (b.n != g->ab || crc(0, b.b, b.n) != g->crc) return 0; *boy = b.n; return b.b;
}

/* ---- takili cekirdek: kucuk OTA, baskasinin cekirdeginin ustune yazmaz ---- */
#define BIZIM "-stok-a52"
typedef struct { char ad[80], son[80]; size_t n, k; int bizim; } Surum;
/* "Linux version 4.14.190-stok-a52 (" yazisini parca parca gelen veride arar */
static int surum_ara(void *a, const u8 *p, size_t n) {
    static const char B[] = "Linux version "; Surum *s = a;
    for (; n--; p++) {
        if (s->n < sizeof B - 1) { s->n = *p == B[s->n] ? s->n + 1 : *p == 'L'; continue; }
        if (*p > ' ' && *p < 127 && s->k < sizeof s->ad - 1) { s->ad[s->k++] = *p; continue; }
        s->ad[s->k] = 0; if (isdigit((u8)s->ad[0])) { strcpy(s->son, s->ad); if (strstr(s->ad, BIZIM)) return s->bizim = 1; }
        s->n = *p == 'L'; s->k = 0;
    }
    return 0;
}
/* 1: boot'ta baskasinin cekirdegi var. Bizimkiyse ya da okunamiyorsa (yarim kalmis yazma) 0 */
static int baska_cekirdek(char *ad, size_t adn) {
    static const u32 SK[] = {0x184c2102, 0x184d2204, 0x587a37fd, 0xfd2fb528}; static u8 h[4096], g[4096]; int f = bol_ac("boot", O_RDONLY), sk = 0; Surum s = {0}; u8 *b = 0;   /* lz4 (iki tur), xz, zstd */
    if (f < 0 || tam_oku(f, h, sizeof h, 0) || memcmp(h, "ANDROID!", 8)) goto son;
    u32 surum = r32(h + 40); u64 n = r32(h + 8), o = surum == 3 || surum == 4 ? 4096 : r32(h + 36);
    if (n < sizeof g || o < 2048 || o > 65536 || o + n > bol_boy("boot") || tam_oku(f, g, sizeof g, o)) goto son;
    for (int i = 0; i < 4; i++) sk |= r32(g) == SK[i];
    if (g[0] == 0x1f && g[1] == 0x8b && g[2] == 8) {
        size_t i = 10; if (g[3] & 4) i += 2 + r16(g + i); for (int k = 8; k <= 16; k *= 2) if (g[3] & k) { while (i < sizeof g && g[i]) i++; i++; } if (g[3] & 2) i += 2;
        if (i < sizeof g) { ac_fd = f; ac(o + i, n - i, surum_ara, &s, 0); ac_fd = -1; }
    } else if (!sk && (b = malloc(MB))) for (u64 i = 0; i < n; i += MB) if (tam_oku(f, b, n - i < MB ? n - i : MB, o + i) || surum_ara(&s, b, n - i < MB ? n - i : MB)) break;
son: if (f >= 0) close(f); free(b); snprintf(ad, adn, "%s", s.son[0] ? s.son : "?"); return !s.bizim && (sk || s.son[0]);
}

/* ---- paket.txt ---- */
static char *pt;
static int deger(const char *a, char *o, size_t n) { size_t l = strlen(a); for (char *p = pt; p && *p; p = strchr(p, '\n'), p = p ? p + 1 : 0) if (!strncmp(p, a, l) && p[l] == '=') { size_t k = strcspn(p + l + 1, "\n"); if (k >= n) return -1; memcpy(o, p + l + 1, k); o[k] = 0; return 0; } return -1; }
static u64 sayi(const char *a) { char b[64]; return deger(a, b, sizeof b) ? 0 : strtoull(b, 0, 10); }

/* ---- paralel isler ---- */
static _Atomic int sira, bozuk; static int parca; static char bozuk_ad[128];
static void *denetci(void *x) {
    u8 *b = malloc(MB); (void)x;
    for (int i; !bozuk && (i = atomic_fetch_add(&sira, 1)) < girn;) {
        Girdi *g = gir + i; u32 c = 0; int r = 0; u64 t = 0;
        if (g->yontem == 8) { r = ac(g->veri, g->sb, crc_f, &c, &t); r |= t != g->ab; ilerle(g->sb); }
        else for (u64 o = 0; o < g->sb && !r;) { size_t k = g->sb - o < MB ? g->sb - o : MB; r = pk_oku(b, g->veri + o, k); if (!r) c = crc(c, b, k); o += k; ilerle(k); }
        if (r || c != g->crc) { if (!atomic_exchange(&bozuk, 1)) snprintf(bozuk_ad, sizeof bozuk_ad, "%.120s", g->ad); }
    }
    free(b); return 0;
}
typedef struct { u64 kon, boy; char oz[65]; Girdi *g; } Parca; static Parca *prc, *sab; static int sabn;
static void *yazici(void *x) {
    void *b; (void)x; if (posix_memalign(&b, 4096, MB)) { bozuk = 1; return 0; }
    for (int i; !bozuk && (i = atomic_fetch_add(&sira, 1)) < parca;) {
        Parca *p = prc + i; int tamam = 0;
        for (int d = 0; d < 2 && !tamam; d++) {
            Hedef h = {.o = p->kon, .son = p->kon + p->boy, .b = b}; char oz[65]; u64 t = 0; h.fd = bol_ac("super", O_RDWR | O_DIRECT); if (h.fd < 0) break; sha_bas(&h.s);
            int r = parca_ac(p->g, hedefe, &h, &t); if (!r) r = t != p->boy || h.k; if (fsync(h.fd)) r = -1; close(h.fd); sha_son(&h.s, oz); if (r || strcmp(oz, p->oz)) { fprintf(stderr, "ON9: parca %d yazma r=%d errno=%d\n", i, r, errno); continue; }
            tamam = !geri_oku("super", p->kon, p->boy, oz, ilerle) && !strcmp(oz, p->oz); if (!tamam) fprintf(stderr, "ON9: parca %d geri okuma tutmadi\n", i);
        }
        if (!tamam && !atomic_exchange(&bozuk, 1)) snprintf(bozuk_ad, sizeof bozuk_ad, "%d", i);
    }
    free(b); return 0;
}
/* yama: degismeyecek her aralik paketin beklediginin ayni olmali (vendor, product, odm ve system'in geri kalani) */
static void *bakici(void *x) { (void)x; for (int i; !bozuk && (i = atomic_fetch_add(&sira, 1)) < sabn;) { char o[65]; if ((geri_oku("super", sab[i].kon, sab[i].boy, o, ilerle) || strcmp(o, sab[i].oz)) && !atomic_exchange(&bozuk, 1)) snprintf(bozuk_ad, sizeof bozuk_ad, "s%d", i); } return 0; }
/* yama: degisecek parcanin her 4 KiB'i ya eski ya yeni icerik olmali; elektrik kesilip yarida kalmis yama da boyle gorunur ve yeniden kurulabilir */
/* OrangeFox ext4 bolumu her baglayisinda ust bloga saat ve sayac yazar: ayni bolumun (UUID, blok ve dugum sayisi ayni) ust blogu ise baska fark aranmaz */
static int ust_blok(const u8 *a, const u8 *b) { a += 1024; b += 1024; return a[56] == 0x53 && a[57] == 0xEF && !memcmp(a, b, 8) && !memcmp(a + 24, b + 24, 4) && !memcmp(a + 56, b + 56, 2) && !memcmp(a + 104, b + 104, 16); }
static int eski_ya_yeni(int i) {
    Parca *p = prc + i; char a[24]; u64 n = 0; void *v = 0; Bellek y = {0}; Sha s; char oz[65]; int r = -1, f = bol_ac("super", O_RDONLY | O_DIRECT); snprintf(a, sizeof a, "e%d.bin", i); u8 *e = al(a, &n); y.cap = p->boy; y.b = malloc(p->boy);
    if (f < 0 || !e || n != p->boy || !y.b || posix_memalign(&v, 4096, p->boy) || parca_ac(p->g, bellege, &y, 0) || y.n != p->boy) goto son;
    sha_bas(&s); sha_ek(&s, y.b, y.n); sha_son(&s, oz); if (strcmp(oz, p->oz)) goto son;
    for (u64 o = 0; o < p->boy; o += MB) if (tam_oku(f, (u8 *)v + o, MB, p->kon + o)) goto son;
    r = 0; for (u64 o = 0; o < p->boy && !r; o += 4096) if (memcmp((u8 *)v + o, e + o, 4096) && memcmp((u8 *)v + o, y.b + o, 4096) && (o || !ust_blok(v, e))) r = 1;
son: if (f >= 0) close(f); free(v); free(y.b); free(e); return r;
}
static void kos(void *(*f)(void *)) { pthread_t t[ISCI]; int n = 0; sira = 0; bozuk = 0; is_yapilan = 0; for (int i = 0; i < ISCI; i++) if (!pthread_create(t + n, 0, f, 0)) n++; if (!n) f(0); for (int i = 0; i < n; i++) pthread_join(t[i], 0); }

/* ---- eski mantiksal bolumleri birak ---- */
#ifndef SINAMA
static void ayir(unsigned mj, unsigned mn) {
    for (int tur = 0; tur < 64; tur++) {
        FILE *f = fopen("/proc/self/mountinfo", "re"); char l[2048], son[1024] = ""; if (!f) return;
        while (fgets(l, sizeof l, f)) { unsigned a, b; char k[512], y[1024]; if (sscanf(l, "%*d %*d %u:%u %511s %1023s", &a, &b, k, y) == 4 && a == mj && b == mn) snprintf(son, sizeof son, "%s", y); }
        fclose(f); if (!son[0]) return; mount(0, son, 0, MS_REMOUNT | MS_RDONLY, 0); if (umount(son) && umount2(son, MNT_DETACH)) return;
    }
}
struct Dm { struct dm_ioctl d; struct dm_target_spec t; char ek[64]; };
static int dm(int f, unsigned long kom, struct Dm *q, const char *ad, u32 bayrak) { memset(q, 0, sizeof *q); q->d.version[0] = 4; q->d.data_size = sizeof *q; q->d.data_start = offsetof(struct Dm, t); q->d.flags = bayrak; snprintf(q->d.name, sizeof q->d.name, "%s", ad); return ioctl(f, kom, q); }
/* Eski system/vendor/... eslemelerini kaldirir. Hala kullanan bir surec varsa esleme "error" hedefine cevrilir: eski dosya sistemi sonradan super'e yazamaz. 0 = guvenli */
static int bolumleri_birak(void) {
    static const char *ad[] = {"system", "system_ext", "vendor", "product", "odm"}; struct Dm q; int kotu = 0, f = open("/dev/device-mapper", O_RDWR | O_CLOEXEC); if (f < 0) f = open("/dev/mapper/control", O_RDWR | O_CLOEXEC);
    if (f < 0) { for (int i = 0; i < 256; i++) { char y[64], b[64] = ""; snprintf(y, sizeof y, "/sys/block/dm-%d/dm/name", i); FILE *n = fopen(y, "re"); if (!n) continue; if (fscanf(n, "%63s", b) == 1) for (int k = 0; k < 5; k++) kotu |= !strcmp(b, ad[k]); fclose(n); } return kotu; }
    for (int i = 0; i < 5; i++) {
        if (dm(f, DM_DEV_STATUS, &q, ad[i], 0)) continue;
        unsigned mj = (q.d.dev >> 8) & 0xfff, mn = (q.d.dev & 0xff) | ((q.d.dev >> 12) & 0xfff00); ayir(mj, mn); sync(); if (!dm(f, DM_DEV_REMOVE, &q, ad[i], 0)) { fprintf(stderr, "ON9: %s birakildi\n", ad[i]); continue; }
        char y[64]; unsigned long long sek = 0; snprintf(y, sizeof y, "/sys/dev/block/%u:%u/size", mj, mn); FILE *n = fopen(y, "re"); if (n) { if (fscanf(n, "%llu", &sek) != 1) sek = 0; fclose(n); }
        memset(&q, 0, sizeof q); q.d.version[0] = 4; q.d.data_size = sizeof q; q.d.data_start = offsetof(struct Dm, t); q.d.target_count = 1; q.d.flags = DM_READONLY_FLAG; snprintf(q.d.name, sizeof q.d.name, "%s", ad[i]); q.t.length = sek; q.t.next = sizeof q.t + 8; strcpy(q.t.target_type, "error");
        int r = !sek || ioctl(f, DM_TABLE_LOAD, &q) || dm(f, DM_DEV_SUSPEND, &q, ad[i], 0); fprintf(stderr, "ON9: %s mesgul, error hedefine cevrildi mi: %d (errno %d)\n", ad[i], !r, r ? errno : 0); if (r) kotu = 1; else dm(f, DM_DEV_REMOVE, &q, ad[i], DM_DEFERRED_REMOVE);
    }
    close(f); return kotu;
}
static int dosyada(const char *y, const char *a) { char b[8192]; int f = open(y, O_RDONLY | O_CLOEXEC); if (f < 0) return 0; ssize_t n = read(f, b, sizeof b - 1); close(f); if (n <= 0) return 0; for (ssize_t i = 0; i < n; i++) if (!b[i]) b[i] = ' '; b[n] = 0; return strstr(b, a) != 0; }
static int a52mi(void) {
    if (dosyada("/proc/cmdline", "em.model=SM-A525") || dosyada("/proc/cmdline", "androidboot.bootloader=A525")) return 1;
    FILE *f = popen("getprop ro.boot.em.model; getprop ro.boot.bootloader", "re"); char l[128]; int r = 0; if (!f) return 0; while (fgets(l, sizeof l, f)) if (!strncmp(l, "SM-A525", 7) || !strncmp(l, "A525", 4)) r = 1; pclose(f); return r;
}
#else
static int bolumleri_birak(void) { return 0; }
static int a52mi(void) { return !getenv("ON9_BASKA"); }
#endif

#include "fark_kur.h"

int main(int c, char **v) {
    if (c < 4) return 2; int fd = atoi(v[2]); cik = fdopen(fd, "w"); if (!cik) cik = stdout; signal(SIGPIPE, SIG_IGN); setvbuf(stderr, 0, _IOLBF, 0); crc_kur();
#ifdef __aarch64__
    unsigned long hw = getauxval(AT_HWCAP); crc_hw = !!(hw & 1 << 7); sha_hw = !!(hw & 1 << 6);
#endif
#ifdef SINAMA
    if (getenv("ON9_KOK")) snprintf(kok, sizeof kok, "%s", getenv("ON9_KOK"));
#else
    if (access("/dev/block/bootdevice/by-name/super", F_OK) == 0) strcpy(kok, "/dev/block/bootdevice/by-name");
#endif
    fputs("progress 1 0\n", cik); fflush(cik);                             /* set_progress bu araligin icinde sayilir; aralik acilmazsa OrangeFox %0'da kalir */
    char ad[128] = "ON9", b[256]; u64 n; if (pk_ac(v[3]) || zip_ac() || !(pt = (char *)al("paket.txt", &n))) dur("N01", "Paket okunamadi. Dosyayi yeniden indirin.", "Package cannot be read. Download again.");
    farkli = sayi("bicim") == 3; if ((sayi("bicim") != 2 && !farkli) || deger("ad", ad, sizeof ad) || (!farkli && sayi("parca") < 1) || sayi("parca") > 64 || (!farkli && sayi("sabit") > 128)) dur("N01", "Paket bicimi taninmadi.", "Unknown package format.");
    parca = farkli ? 0 : sayi("parca"); sabn = farkli ? 0 : sayi("sabit"); int yamali = !farkli && sayi("yama") == 1; if (yamali != (sabn > 0)) dur("N01", "Paket bicimi taninmadi.", "Unknown package format.");
    yaz("%s", ad); yaz("Galaxy A52 4G (a52q)"); yaz(" ");
    /* 1) cihaz ve bolum boylari */
    if (!a52mi()) dur("N02", "Bu paket yalniz Galaxy A52 4G icindir.", "This package is only for Galaxy A52 4G.");
    u64 sb = bol_boy("super"); if (sb != sayi("super_boy")) dur("N03", "Super bolumu beklenen boyda degil.", "Unexpected super partition size.");
    if (bol_boy("boot") < sayi("boot_boy") || bol_boy("dtbo") < sayi("dtbo_boy")) dur("N04", "boot ya da dtbo bolumu yok ya da kucuk.", "boot or dtbo partition is missing or too small.");
    { u8 h[256]; int f = bol_ac("vbmeta", O_RDONLY); if (f < 0 || tam_oku(f, h, sizeof h, 0) || memcmp(h, "AVB0", 4) || !(h[123] & 3)) dur("N10", "Onyukleme dogrulamasi (vbmeta) kapali degil, ROM acilmaz. Once vbmeta'yi kapatin.", "Verified boot (vbmeta) is not disabled, the ROM would not boot. Disable vbmeta first."); close(f); }
    /* parca listesi: super'in 1. MiB'inden baslayip bosluksuz ve cakismasiz olmali */
    prc = calloc(parca + sabn, sizeof *prc); sab = prc + parca; u64 veri = 0, sbit = 0, sm = sb / MB, ust = 0; u8 *dolu = calloc(1, sm + 1); int liste = 0;
    for (int i = 0; i < parca + sabn; i++) {
        Parca *p = prc + i; char a[16], g[24], z[80], fz; unsigned long long k, m; int no = i < parca ? i : i - parca; snprintf(a, sizeof a, "%c%d", i < parca ? 'p' : 's', no); snprintf(g, sizeof g, "p%d.gz", no); u8 h[10];
        if (deger(a, b, sizeof b) || sscanf(b, "%llu %llu %79s %c", &k, &m, z, &fz) != 3 || strlen(z) != 64 || !k || !m || k >= sm || m > sm - k) { liste = 1; break; }
        for (u64 x = k; x < k + m; x++) { if (dolu[x]) liste = 1; dolu[x] = 1; } if (k + m > ust) ust = k + m;
        strcpy(p->oz, z); p->kon = k * MB; p->boy = m * MB; if (i >= parca) { sbit += p->boy; continue; } veri += p->boy;
        p->g = bul(g); snprintf(g, sizeof g, "p%d.br", no); Girdi *br = bul(g); if (!p->g == !br) { liste = 1; break; } if (br) p->g = br;
        if (p->g->yontem || p->g->sb < 20 || pk_oku(h, p->g->veri, 10) || (br ? yamali : memcmp(h, "\x1f\x8b\x08\0", 4)) || (yamali && p->boy > 64 * MB)) { liste = 1; break; }
    }
    for (u64 x = 1; x < ust; x++) if (!dolu[x]) liste = 1;
    free(dolu); snprintf(b, sizeof b, "p%d.gz", parca); liste |= !!bul(b); snprintf(b, sizeof b, "p%d.br", parca); if (liste || bul(b)) dur("N01", "Paketin parca listesi bozuk.", "Package part list is corrupted.");
    /* 2) butun paket: once denetim, sonra yazma */
    yaz("Paket denetleniyor... / Checking package..."); or_bas = 0.02; or_en = yamali ? 0.10 : 0.15; is_top = pboy; kos(denetci); if (bozuk) { fprintf(stderr, "ON9: bozuk girdi %s\n", bozuk_ad); dur("N06", "Paket bozuk, telefona hicbir sey yazilmadi. Yeniden indirin.", "Package is corrupted, nothing was written. Download again."); }
    struct { const char *im, *bol; u8 *v; u64 n; char oz[65]; } K3[] = {{"tablo", "super"}, {"dtbo", "dtbo"}, {"boot", "boot"}}; int k3n = farkli && !bul("boot.img") ? 1 : 3;   /* cekirdek degismediyse fark paketinde boot ve dtbo yoktur */
    for (int i = 0; i < k3n; i++) { Sha s; char o[65]; snprintf(b, sizeof b, "%s.img", K3[i].im); K3[i].v = al(b, &K3[i].n); snprintf(b, sizeof b, "%s_sha", K3[i].im); if (!K3[i].v || K3[i].n % 4096 || deger(b, K3[i].oz, 65)) dur("N05", "Paket bozuk, telefona hicbir sey yazilmadi.", "Package is corrupted, nothing was written."); sha_bas(&s); sha_ek(&s, K3[i].v, K3[i].n); sha_son(&s, o); if (strcmp(o, K3[i].oz)) dur("N05", "Paket bozuk, telefona hicbir sey yazilmadi.", "Package is corrupted, nothing was written."); }
    if (K3[0].n != MB) dur("N05", "Bolum tablosu bozuk.", "Partition table is corrupted.");
    for (int i = 1; i < k3n; i++) if (K3[i].n > bol_boy(K3[i].bol)) dur("N04", "boot ya da dtbo bolumu yok ya da kucuk.", "boot or dtbo partition is missing or too small.");
    /* yama paketi: telefondaki tablo, degismeyecek her aralik ve degisecek parcalar bu yamanin bekledigi gibi olmali; baska bir kuruluma yazilmaz */
    if (yamali) {
        char o[65]; int k = geri_oku("super", 0, MB, o, 0) || strcmp(o, K3[0].oz); yaz("Kurulu surum denetleniyor... / Checking installed version..."); or_bas = 0.10; or_en = 0.85; is_top = sbit; if (!k) { kos(bakici); k = bozuk; } for (int i = 0; i < parca && !k; i++) k = eski_ya_yeni(i);
        if (k) dur("N11", "Bu yama telefondaki kuruluma uymuyor, hicbir sey yazilmadi. Tam paketi kurun.", "This patch does not match the installed system, nothing was written. Install the full package.");
    }
    /* 3) yazma */
    if (farkli) fark_ana(); else {
    if (bolumleri_birak()) dur("N12", "Eski sistem hala kullaniliyor, hicbir sey yazilmadi. Recovery'yi yeniden baslatip tekrar deneyin.", "The old system is still in use, nothing was written. Reboot recovery and try again.");
    static const char *hep[] = {"super", "dtbo", "boot"}; for (int i = 0; i < 3; i++) { int f = bol_ac(hep[i], O_RDONLY), s = 0; if (f >= 0) { ioctl(f, BLKROSET, &s); close(f); } }
    yaz("Sistem yaziliyor... / Writing system..."); or_bas = yamali ? 0.85 : 0.15; or_en = 0.95; is_top = veri * 2; kos(yazici); if (bozuk) { fprintf(stderr, "ON9: yazilamayan parca %s\n", bozuk_ad); dur("N08", "Sistem yazilamadi. Recovery'den cikmadan yeniden kurun.", "Writing system failed. Install again before leaving recovery."); }
    }
    { char c[80]; if (farkli && k3n == 3 && baska_cekirdek(c, sizeof c)) { k3n = 1; yaz("Ozel cekirdek korundu / Custom kernel kept:"); yaz("%s", c); } }
    /* 4) tablo, dtbo, boot */
    for (int i = 0; i < k3n; i++) { char o[65]; int ok = !geri_oku(K3[i].bol, 0, K3[i].n, o, 0) && !strcmp(o, K3[i].oz); for (int d = 0; d < 2 && !ok; d++) { int f = bol_ac(K3[i].bol, O_RDWR | O_DIRECT); if (f < 0) continue; int r = tam_yaz(f, K3[i].v, K3[i].n, 0) || fsync(f); close(f); ok = !r && !geri_oku(K3[i].bol, 0, K3[i].n, o, 0) && !strcmp(o, K3[i].oz); } if (!ok) { fprintf(stderr, "ON9: %s yazilamadi errno=%d\n", K3[i].bol, errno); dur("N09", "Son parcalar yazilamadi. Recovery'den cikmadan yeniden kurun.", "Writing failed. Install again before leaving recovery."); } }
    sync(); oran(1.0); yaz(" "); yaz("%s kuruldu. / installed.", ad); if (!yamali && !farkli) { yaz("Baska ROM'dan geldiysen Format Data yap."); yaz("Other ROM: Format Data."); } return 0;
}
