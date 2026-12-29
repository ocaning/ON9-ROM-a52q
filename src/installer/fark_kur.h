/* ---- fark paketi (bicim 3): zip Samsung dosyasini degil, eski surume gore farkini tasir; yeni surum eskisinin ustune yazilir ----
   1) Uretim: butun yeni bloklar super'in kullanilmayan sonuna (saklama alani) uretilir ve denetlenir; bu bitene kadar telefondaki sisteme dokunulmaz.
   2) Tasima: bloklar parti parti yerlerine gider. Her parti once gunluk alanina yazilip denetlenir, kaydi dusulur, sonra yerine kopyalanir; yarida kalirsa ayni zip bu kayittan surdurur. Kayit, tablo bolgesinin bos son 8 KiB'inda durur: tam paket kurulunca kendiliginden silinir.
   paket.txt (birim 4 KiB blok): parti=N, uretim=<ilk kac parti uretim>, b<i>=<yazilacagi blok> <boy> <ozet>, e<i>=<eski ham bayt> <yeni ham bayt> <ek bayt>, gunluk=<ilk blok>, sabit/s<i> ve yeni/y<i>=<ilk> <boy> <ozet>
   zip: uretim partisi <i>.kaynak <i>.komut <i>.ek.br <i>.fark.br (fark.h) <i>.hedef {u32 ham konum, ham boy (0: duz blok), sikistiriciya verilecek boy}; tasima partisi <i>.tasi {u32 nereden, nereye, boy} */
static int farkli; static char pk_oz[65]; static u64 gnl_yer, gnl_sira, sup_b;
#define GNL_KAYIT(s) (MB - 8192 + ((s) & 1) * 4096)
static int super_oku(int f, void *b, size_t n, u64 o) { return tam_oku(f, b, n, o); }
static int oz_kars(const u8 *p, size_t n, const char *oz) { Sha s; char o[65]; sha_bas(&s); sha_ek(&s, p, n); sha_son(&s, o); return strcmp(o, oz); }
static int gunluk_yaz(unsigned parti, unsigned hal) {                       /* hal 1: gunluk hazir, yerine kopyalanacak; 2: parti bitti */
    void *v, *w; int f = bol_ac("super", O_RDWR | O_DIRECT), r = f < 0 || posix_memalign(&v, 4096, 4096) || posix_memalign(&w, 4096, 4096); if (r) return -1;
    memset(v, 0, 4096); int n = snprintf(v, 200, "ON9GUNLUK %s %llu %u %u\n", pk_oz, (unsigned long long)++gnl_sira, parti, hal); Sha s; sha_bas(&s); sha_ek(&s, v, n); sha_son(&s, (char *)v + n);
    u64 y = GNL_KAYIT(gnl_sira); r = tam_yaz(f, v, 4096, y) || fsync(f) || tam_oku(f, w, 4096, y) || memcmp(v, w, 4096); close(f); free(v); free(w); return r ? -1 : 0;
}
static int gunluk_oku(unsigned *parti, unsigned *hal) {
    int f = bol_ac("super", O_RDONLY), var = 0; char b[4097], o[65]; if (f < 0) return 0;
    for (int i = 0; i < 2; i++) {
        unsigned long long s; unsigned p, h; if (tam_oku(f, b, 4096, GNL_KAYIT(i))) continue; b[4096] = 0; char *e = strchr(b, '\n'); if (!e || sscanf(b, "ON9GUNLUK %64s %llu %u %u", o, &s, &p, &h) != 4 || strcmp(o, pk_oz)) continue;
        char z[65]; memcpy(z, e + 1, 64); z[64] = 0; if (oz_kars((u8 *)b, e + 1 - b, z) || (var && s <= gnl_sira)) continue; gnl_sira = s; *parti = p; *hal = h; var = 1;
    }
    close(f); return var;
}
static int gunluk_sil(void) { void *v; int f = bol_ac("super", O_RDWR | O_DIRECT), r = f < 0 || posix_memalign(&v, 4096, 8192); if (r) return -1; memset(v, 0, 8192); r = tam_yaz(f, v, 8192, MB - 8192) || fsync(f); close(f); free(v); return r ? -1 : 0; }
static u8 *al_no(unsigned i, const char *ek, u64 *n) { char a[40]; snprintf(a, sizeof a, "%u.%s", i, ek); return al(a, n); }
static int no_deger(const char *on, unsigned i, char *o, size_t n) { char a[24]; snprintf(a, sizeof a, "%s%u", on, i); return deger(a, o, n); }
/* s<i>, y<i> ya da d<i> araliklari super'de beklenen icerikte mi */
static int araliklar(const char *on, const char *say) {
    char b[160]; unsigned long long k, n; sabn = sayi(say); free(prc); sab = prc = calloc(sabn + 1, sizeof *prc); is_top = 0; if (sabn < 1 || !prc) return -1;
    for (int i = 0; i < sabn; i++) { if (no_deger(on, i, b, sizeof b) || sscanf(b, "%llu %llu %64s", &k, &n, sab[i].oz) != 3 || !k || !n || k >= sup_b || n > sup_b - k) return -1; sab[i].kon = k * 4096; sab[i].boy = n * 4096; is_top += n * 4096; }
    kos(bakici); return bozuk ? 1 : 0;
}
/* yeni ham veriden bloklar: sistem imajini ureten sikistiriciyla (LZ4 HC 9, blok basina 4 KiB) birebir ayni sonuc */
#define PEN_KAYIT 4096
#define SIK_ISCI 8
static struct { const u8 *h, *y; u64 yn; u8 *o; int n; } sk;
static void *sikistirici(void *x) {
    void *st = malloc(LZ4_sizeofStateHC()); char t[4096]; (void)x; if (!st) bozuk = 1;
    for (int i; !bozuk && (i = atomic_fetch_add(&sira, 1)) < sk.n;) {
        const u8 *r = sk.h + (size_t)i * 12; u8 *o = sk.o + (size_t)i * 4096; u64 k = r32(r), n = r32(r + 4), g = r32(r + 8);
        if (!n) { if (k > sk.yn || sk.yn - k < 4096) { bozuk = 1; break; } memcpy(o, sk.y + k, 4096); continue; }
        int al_ = g; if (g < n || g > 1u << 30 || k > sk.yn || g > sk.yn - k) { bozuk = 1; break; }
        int c = LZ4_compress_HC_destSize(st, (const char *)sk.y + k, t, &al_, 4096, 9); if (c <= 0 || c > 4096 || (u64)al_ != n) { bozuk = 1; break; }
        memset(o, 0, 4096 - c); memcpy(o + 4096 - c, t, c);
    }
    free(st); return 0;
}
static int uret(unsigned p, Hedef *h) {
    char b[160]; unsigned long long en, yn, xn; u64 kb, mb, hb, t; if (no_deger("e", p, b, sizeof b) || sscanf(b, "%llu %llu %llu", &en, &yn, &xn) != 3 || en > 1024 * MB || yn > 1024 * MB || xn > 1024 * MB) return -1;
    char a[40]; u8 *ka = al_no(p, "kaynak", &kb), *ko = al_no(p, "komut", &mb), *he = al_no(p, "hedef", &hb), *E = malloc(en + 1), *Y = malloc(yn + 1), *X = malloc(xn + 1), *T = malloc(FARK_TAMPON), *O = malloc(PEN_KAYIT * 4096); int r = -1, f = -1;
    snprintf(a, sizeof a, "%u.ek.br", p); Girdi *gx = bul(a); snprintf(a, sizeof a, "%u.fark.br", p); Girdi *gf = bul(a); Bellek bx = {X, 0, xn}, by = {Y, 0, yn}; if (!ka || !ko || !he || !E || !Y || !X || !T || !O || !gx || !gf || gx->yontem || gf->yontem || hb % 12) goto son;
    f = bol_ac("super", O_RDONLY); if (f < 0 || kaynak_ac(f, ka, kb, E, en, super_oku) || parca_ac(gx, bellege, &bx, 0) || bx.n != xn) goto son;
    Fark s = {.k = ko, .ks = ko + mb, .ek = X, .eks = X + xn, .eski = E, .eb = en, .f = bellege, .fa = &by, .o = T}; if (fark_ilerle(&s) || parca_ac(gf, fark_ver, &s, &t) || !fark_bitti(&s) || by.n != yn) goto son;
    for (u64 i = 0; i < hb; i += PEN_KAYIT * 12) {
        pthread_t w[SIK_ISCI]; int n = 0; sk.h = he + i; sk.y = Y; sk.yn = yn; sk.o = O; sk.n = (hb - i < PEN_KAYIT * 12 ? hb - i : PEN_KAYIT * 12) / 12; sira = 0; bozuk = 0;
        for (int k = 0; k < SIK_ISCI; k++) if (!pthread_create(w + n, 0, sikistirici, 0)) n++;
        if (!n) sikistirici(0);
        for (int k = 0; k < n; k++) pthread_join(w[k], 0);
        if (bozuk || hedefe(h, O, (size_t)sk.n * 4096)) goto son;
    }
    r = 0;
son: if (f >= 0) close(f); free(ka); free(ko); free(he); free(E); free(Y); free(X); free(T); free(O); return r;
}
static int parti_yeri(unsigned p, u64 *o, u64 *n, char *oz) { char b[160]; unsigned long long y, k; if (no_deger("b", p, b, sizeof b) || sscanf(b, "%llu %llu %64s", &y, &k, oz) != 3 || !k || k % 256 || y % 256 || y < 256 || y >= sup_b || k > sup_b - y) return -1; *o = y * 4096; *n = k * 4096; return 0; }
/* partinin bloklarini alanina yazar, geri okur; ozet tutmazsa hicbir bolume dokunulmaz */
static int hazirla(unsigned p, int uretim) {
    u64 tb = 0, n; char oz[65], o[65]; u8 *ta = uretim ? 0 : al_no(p, "tasi", &tb); void *v = 0, *m = 0; int r = -1; Hedef h = {.fd = -1}; if ((!uretim && !ta) || tb % 12 || parti_yeri(p, &h.o, &n, oz) || posix_memalign(&v, 4096, MB) || posix_memalign(&m, 4096, MB)) goto son;
    u64 bas = h.o; h.son = bas + n; h.b = m; h.fd = bol_ac("super", O_RDWR | O_DIRECT); if (h.fd < 0) goto son; sha_bas(&h.s);
    for (u64 i = 0; i < tb; i += 12) { u64 a = r32(ta + i), k = r32(ta + i + 8); if (!k || a < 256 || a >= sup_b || k > sup_b - a) goto son; for (a *= 4096, k *= 4096; k;) { size_t c = k < MB ? k : MB; if (tam_oku(h.fd, v, c, a) || hedefe(&h, v, c)) goto son; a += c; k -= c; } }
    if (uretim && uret(p, &h)) goto son;
    memset(v, 0, MB); if (h.k && hedefe(&h, v, MB - h.k)) goto son;
    if (h.o != h.son || fsync(h.fd)) goto son;
    sha_son(&h.s, o); r = strcmp(o, oz) || geri_oku("super", bas, n, o, ilerle) || strcmp(o, oz);
son: if (h.fd >= 0) close(h.fd); free(ta); free(v); free(m); return r ? -1 : 0;
}
/* gunlukteki partiyi yerlerine yazar; ayni parti kac kez yazilirsa yazilsin sonuc aynidir */
static int kopyala(unsigned p, int denetle) {                                /* denetle: yarida kalan kurulum surdurulurken gunluk yeniden okunur */
    u64 tb, o, n, yer = 0, son = sayi("ust"); char oz[65], z[65]; u8 *ta = al_no(p, "tasi", &tb); int r = -1, f = -1; void *v = 0; if (!ta || tb % 12 || !son || son > gnl_yer / 4096 || parti_yeri(p, &o, &n, oz) || o != gnl_yer || posix_memalign(&v, 4096, MB) || (denetle && (geri_oku("super", o, n, z, 0) || strcmp(z, oz)))) goto son;
    f = bol_ac("super", O_RDWR); if (f < 0) goto son;
    for (u64 i = 0; i < tb; i += 12) { u64 a = r32(ta + i + 4), k = r32(ta + i + 8); if (!k || a < 256 || a >= son || k > son - a) goto son; for (a *= 4096, k *= 4096; k;) { size_t c = k < MB ? k : MB; if (c > n - yer || tam_oku(f, v, c, o + yer) || tam_yaz(f, v, c, a)) goto son; a += c; k -= c; yer += c; ilerle(c); } }
    r = fsync(f);
son: if (f >= 0) close(f); free(ta); free(v); return r ? -1 : 0;
}
static void fark_ana(void) {
    unsigned pn = sayi("parti"), un = sayi("uretim"), p = 0, hal = 0; int dokunuldu = 0; char oz[65]; u64 g = sayi("gunluk"), top = 0, n, o; sup_b = bol_boy("super") / 4096; gnl_yer = g * 4096;
    { u64 u = strlen(pt); Sha s; sha_bas(&s); sha_ek(&s, (u8 *)pt, u); sha_son(&s, pk_oz); }
    if (!pn || pn > 1000 || un > pn || g < 512 || g % 256 || g >= sup_b) dur("N01", "Paket bicimi taninmadi.", "Unknown package format.");
    for (unsigned i = 0; i < pn; i++) { if (parti_yeri(i, &o, &n, oz) || (i < un ? o + n > gnl_yer : o != gnl_yer)) dur("N01", "Paket bicimi taninmadi.", "Unknown package format."); top += i < un ? 2 * n : 3 * n; }
    yaz("Kurulu surum denetleniyor... / Checking installed version..."); or_bas = 0.03; or_en = 0.25; int k = araliklar("s", "sabit"); if (k < 0) dur("N01", "Paket bicimi taninmadi.", "Unknown package format.");
    if (k) {
        if (gunluk_oku(&p, &hal) && p >= un && p < pn && !araliklar("d", "duran")) {      /* duran: iki surumde de ayni bloklar; tutmuyorsa kayit baska bir sistemden kalmadir */
            dokunuldu = 1; yaz("Yarida kalan kurulum surduruluyor... / Resuming..."); if (hal == 2) p++; }
        else if (!araliklar("y", "yeni")) { yaz("Bu surum zaten kurulu. / Already installed."); return; }
        else dur("N11", "Bu guncelleme telefondaki surume uymuyor, hicbir sey yazilmadi.", "This update does not match the installed version, nothing was written.");
    }
    if (bolumleri_birak()) dur("N12", "Eski sistem hala kullaniliyor, hicbir sey yazilmadi. Recovery'yi yeniden baslatip tekrar deneyin.", "The old system is still in use, nothing was written. Reboot recovery and try again.");
    { int f = bol_ac("super", O_RDONLY), s = 0; if (f >= 0) { ioctl(f, BLKROSET, &s); close(f); } }
    if (!dokunuldu && gunluk_sil()) dur("N13", "Super bolumune yazilamiyor, telefondaki sistem degismedi.", "Cannot write to the super partition, the installed system was not changed.");
    yaz("Sistem yaziliyor... / Writing system..."); or_bas = 0.25; or_en = 0.88; is_yapilan = 0; is_top = top;
    if (!dokunuldu) for (; p < un; p++) if (hazirla(p, 1)) dur("N13", "Yeni dosyalar uretilemedi, telefondaki sistem degismedi.", "New files could not be generated, the installed system was not changed.");
    for (; p < pn; p++, hal = 0) {
        if (hal != 1) {
            if (hazirla(p, 0)) { if (dokunuldu) goto olmadi; dur("N13", "Yeni dosyalar uretilemedi, telefondaki sistem degismedi.", "New files could not be generated, the installed system was not changed."); }
            if (gunluk_yaz(p, 1)) goto olmadi;
        }
        dokunuldu = 1; if (kopyala(p, hal == 1) || gunluk_yaz(p, 2)) goto olmadi;
    }
    yaz("Denetleniyor... / Verifying..."); or_bas = 0.88; or_en = 0.98; if (araliklar("y", "yeni")) goto olmadi;
    return;
olmadi: fprintf(stderr, "ON9: parti %u errno=%d\n", p, errno); dur("N08", "Sistem yazilamadi. Recovery'den cikmadan yeniden kurun.", "Writing system failed. Install again before leaving recovery.");
}
