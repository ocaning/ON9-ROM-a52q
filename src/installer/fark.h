/* ON9 fark: yeni veri = telefondaki eski veri + fark. Hem kurucu hem bilgisayardaki uretici kullanir.
   komut.bin: varint uclu (z n m) dizisi. eski konumu z kadar kaydir; n bayt = fark akisi + eski; sonra ek.bin'den m bayt.
   kaynak.bin: eski dosyalarin super'deki yeri, 12 baytlik kayitlar: u64 (tur << 62 | bayt adresi), u32 acilmis uzunluk.
   tur 0: LZ4 (4 KiB blok), 1: duz, 2: blok icinde donuk duz (EROFS; adresin son 12 biti donme miktari) */
#ifndef ON9_FARK_H
#define ON9_FARK_H
typedef struct { const u8 *k, *ks, *ek, *eks, *eski; u64 eb, e, n, m; Bosalt f; void *fa; u8 *o; } Fark;
#define FARK_TAMPON (1u << 16)
static int fark_vi(Fark *s, u64 *v) { *v = 0; for (int i = 0; i < 64; i += 7) { if (s->k == s->ks) return -1; u8 c = *s->k++; *v |= (u64)(c & 127) << i; if (c < 128) return 0; } return -1; }
static int fark_ilerle(Fark *s) {                                             /* n bitti: ek baytlarini yaz, siradaki komuta gec */
    while (!s->n) {
        if (s->m) { if (s->m > (u64)(s->eks - s->ek) || s->f(s->fa, s->ek, s->m)) return -1; s->ek += s->m; s->m = 0; }
        if (s->k == s->ks) return 0;
        u64 z; if (fark_vi(s, &z) || fark_vi(s, &s->n) || fark_vi(s, &s->m)) return -1;
        s->e += z >> 1 ^ -(z & 1); if (s->e > s->eb || s->n > s->eb - s->e) return -1;
    }
    return 0;
}
static int fark_ver(void *a, const u8 *p, size_t l) {                          /* fark akisi parca parca gelir */
    Fark *s = a;
    while (l) {
        if (!s->n) return -1;
        size_t c = l < s->n ? l : s->n; if (c > FARK_TAMPON) c = FARK_TAMPON;
        const u8 *q = s->eski + s->e; for (size_t i = 0; i < c; i++) s->o[i] = p[i] + q[i];
        if (s->f(s->fa, s->o, c)) return -1;
        p += c; l -= c; s->e += c; s->n -= c; if (!s->n && fark_ilerle(s)) return -1;
    }
    return 0;
}
static int fark_bitti(const Fark *s) { return !s->n && !s->m && s->k == s->ks && s->ek == s->eks; }

static int lz4_uz(const u8 **p, const u8 *s, size_t *l) { u8 x; if (*l != 15) return 0; do { if (*p >= s) return -1; x = *(*p)++; *l += x; } while (x == 255); return 0; }
static int lz4_ac(const u8 *p, size_t gk, u8 *o, size_t n) {                  /* bastaki sifir dolguyu atlar, n bayt dolunca durur */
    const u8 *s = p + gk; size_t y = 0; while (p < s && !*p) p++;
    for (;;) {
        if (p >= s) return -1;
        u8 t = *p++; size_t l = t >> 4, m = t & 15; if (lz4_uz(&p, s, &l)) return -1;
        if (l > n - y) l = n - y;
        if (l > (size_t)(s - p)) return -1;
        memcpy(o + y, p, l); p += l; y += l; if (y == n) return 0;
        if (s - p < 2) return -1;
        size_t d = p[0] | p[1] << 8; p += 2; if (!d || d > y || lz4_uz(&p, s, &m)) return -1;
        m += 4; if (m > n - y) m = n - y;
        for (; m; m--, y++) o[y] = o[y - d];
        if (y == n) return 0;
    }
}
/* kaynak.bin'e gore eski dosyalari bellege acar. oku(fd, tampon, boy, konum) 0 donmeli */
static int kaynak_ac(int fd, const u8 *k, u64 kb, u8 *o, u64 ob, int (*oku)(int, void *, size_t, u64)) {
    u64 y = 0; u8 g[4096]; if (kb % 12) return -1;
    for (; kb; k += 12, kb -= 12) {
        u64 a = r64(k), n = r32(k + 8); int t = a >> 62; a &= ((u64)1 << 62) - 1; if (n > ob - y) return -1;
        if (t == 1) { if (oku(fd, o + y, n, a)) return -1; }
        else {
            u64 b = t == 2 ? a & 4095 : 0; if (t == 3 || oku(fd, g, 4096, a - b)) return -1;
            if (t == 0) { if (lz4_ac(g, 4096, o + y, n)) return -1; }
            else { size_t c = 4096 - b; if (n > 4096) return -1; if (c > n) c = n; memcpy(o + y, g + b, c); memcpy(o + y + c, g, n - c); }
        }
        y += n;
    }
    return y == ob ? 0 : -1;
}
#endif
