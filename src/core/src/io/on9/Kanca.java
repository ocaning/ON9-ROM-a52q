package io.on9;

import android.app.ActivityThread;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.os.Binder;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;

import java.io.File;
import java.util.Arrays;
import java.util.Map;

/**
 * Stok sınıflardan çağrılan tek yer. Kurallar: hiçbir yöntem beklemez, hata dışarı sızmaz, sonuç bilinmiyorsa stok davranış döner.
 * Değerler {@link Durum} içinde önceden hesaplanmış durur; burada ayar okunmaz ve kilit alınmaz (çağıranlar WM/PM kilidi tutuyor olabilir).
 */
public final class Kanca {
    static final String ETIKET = "ON9";
    private static final String KIMLIK = "on9_kimlik";
    private static final String AI_ANAHTAR = "SEC_FLOATING_FEATURE_COMMON_CONFIG_AI_VERSION", AI_YAZI = "20261016";
    private static final int AI_SAYI = 20261;
    private static final String CANLI = "on9_canli", BULANIK_ANAHTAR = "SEC_FLOATING_FEATURE_GRAPHICS_SUPPORT_3D_SURFACE_TRANSITION_FLAG";
    /** Bu süreç başlarken verilen değer; çalışırken değişmez, çünkü özellik sınıfları anahtarı bir kez okur. */
    private static volatile boolean canli;
    static final String ANIM_ANAHTAR = "SEC_FLOATING_FEATURE_LAUNCHER_CONFIG_ANIMATION_TYPE", ANA_EKRAN = "com.sec.android.app.launcher";
    /** Ana ekranın tanıdığı animasyon türleri, ağırdan hafife. */
    static final String[] ANIM = {"HighEnd", "Mass", "LowEnd", "LowestEnd"};
    private static volatile String anim;
    /** Yazılımın geldiği telefon; Samsung sunucusu paketleri buna göre veriyor. Yalnız {@link #magaza} listesine verilir. */
    private static final String[] S23 = {"SM-S911B", "dm1q", "dm1qxxx"};
    private static final String[] AI_GOREN = {"com.sec.android.mimage.photoretouching", "com.samsung.android.smartsuggestions"};
    /** Önceki sürümde telefon genelinde 20261'di; Galeri ve video düzenleyici yine onu görür. */
    private static final String[] AI_VIDEO = {"com.sec.android.gallery3d", "com.sec.android.app.vepreload"};
    private static final String[] ALAN = {"MODEL", "DEVICE", "PRODUCT"};
    private Kanca() {}

    /** ON9 Ayarları bu sayıyla kancaların kurulu olduğunu anlar. */
    public static int surum() { return 1; }

    /** SystemServer: ayar sağlayıcısı kurulduktan hemen sonra. Yalnız arka plan iş parçacığını başlatır. */
    public static void basla(Context c) {
        try { Sistem.basla(c); } catch (Throwable t) { Log.e(ETIKET, "basla", t); }
    }

    /** WindowState.isSecureLocked: FLAG_SECURE'lu pencere korunsun mu? Sistem ve SystemUI pencereleri (PIN girişi) her zaman korunur. */
    public static boolean ekranGuvenli(int uid) {
        Durum d = Durum.simdi;
        return !d.guvenliEkran || Durum.appId(uid) < Durum.ILK_UYGULAMA || Durum.appId(uid) == d.arayuzAppId;
    }

    /** WindowManagerService.notifyScreenshotListeners: true ise uygulamalara haber verilmez. */
    public static boolean goruntuSessiz() { return Durum.simdi.goruntuSessiz; }

    /** PackageManagerService.verifyReplacingVersionCode: stok izin vermese de sürüm düşürülebilsin mi? */
    public static boolean surumDusurme(boolean stok) { return stok || Durum.simdi.surumDusurme; }

    /** InstallPackageHelper.preparePackage: kurulabilen en düşük hedef SDK. */
    public static int enDusukSdk(int stok) { return Durum.simdi.eskiSdk ? 0 : stok; }

    /** InstallPackageHelper.preparePackage: ASKS denetiminin sonucu; -1 = engel yok. */
    public static int asks(int sonuc) { return Durum.simdi.asksKapali ? -1 : sonuc; }

    /** Paket görünürlüğü: çağıran uygulamaya hedef paket "kurulu değil" gibi görünsün mü? */
    public static boolean gizle(int cagiranUid, String hedef) {
        Durum d = Durum.simdi;
        if (!d.gizleme || hedef == null) return false;
        int c = Durum.appId(cagiranUid);
        if (c < Durum.ILK_UYGULAMA || Arrays.binarySearch(d.gorebilen, c) >= 0) return false;
        Integer h = d.gizlenen.get(hedef);
        return h != null && h != c;
    }

    /** SettingsProvider.enforceSettingReadable: on9_* anahtarlarını yalnız sistem ve WRITE_SECURE_SETTINGS sahibi okur (gizleme listesi sızmasın). */
    public static void ayarIzni(String ad) {
        if (ad == null || !ad.startsWith(Anahtar.ON_EK)) return;
        int uid = Binder.getCallingUid();
        if (Durum.appId(uid) < Durum.ILK_UYGULAMA) return;
        if (!Sistem.yazabilir(uid)) throw new SecurityException("on9 ayarlari okunamaz");
    }

    /** SettingsProvider.getEffectiveValue: null = stok değer. */
    public static String ayarOrtusu(String ad) {
        if (!Durum.simdi.gelistiriciGizle || ad == null) return null;
        if (!ad.equals("development_settings_enabled") && !ad.equals("adb_enabled") && !ad.equals("adb_wifi_enabled")) return null;
        int uid = Binder.getCallingUid();
        if (Durum.appId(uid) < Durum.ILK_UYGULAMA || Sistem.sistemUygulamasi(uid)) return null;
        return "0";
    }

    /** SettingsProvider.packageValueForCallResult'ın üretimsiz (generation istemeyen) dalı. */
    public static String ayarOrtusu(String ad, String deger) {
        if (deger == null) return null;
        String o = ayarOrtusu(ad);
        return o != null ? o : deger;
    }

    /** NmRune (system_server) ve NotiRune (SystemUI) sınıfları yüklenirken bir kez sorulur. */
    public static boolean bildirimOnceligi(boolean stok) {
        if (stok) return true;
        try { return Sistem.bildirimOnceligi(); } catch (Throwable t) { Log.e(ETIKET, "bildirimOnceligi", t); return false; }
    }

    /**
     * FreecessController.getAllRunningPackagePids: ölen sürecin silinememiş boş cgroup klasörü. Stok her taramada uyarı yazıp bırakır, klasörler birikir.
     * Süreç yaşıyorsa dokunulmaz; dolu klasörü çekirdek zaten sildirmez.
     */
    public static void bosSurec(String yol, int pid) {
        try { if (pid > 0 && !new File("/proc/" + pid).exists()) new File(yol).getParentFile().delete(); } catch (Throwable t) { Log.e(ETIKET, "bosSurec", t); }
    }

    /** KeyguardSecIndicationController.AddBatteryIcon (SystemUI): şarj yazısı; seçenek kapalıysa aynen döner. */
    public static String sarjYazisi(Object cagiran, String stok) {
        try { return Sarj.yazi(cagiran, stok); } catch (Throwable t) { Log.e(ETIKET, "sarjYazisi", t); return stok; }
    }

    /**
     * ActivityManagerService.attachApplicationLocked: uygulamaya giden ayar paketi. Model adı yalnız kullanıcının seçtiği oyuna ve {@link #magaza} listesine eklenir.
     * Öteki sistem uygulamaları (Google servisleri, Play Store dahil) hiçbir zaman almaz; yapım parmak izine ve doğrulama değerlerine dokunulmaz.
     * Canlı bulanıklık açıksa bu bilgi yalnız sistem uygulamalarına (SystemUI, ana ekran, Galeri), seçilen animasyon türü yalnız ana ekrana aynı yoldan gider.
     */
    public static Bundle kimlikVer(ApplicationInfo a, Bundle b) {
        if (a == null || b == null) return b;
        try {
            Durum d = Durum.simdi;
            boolean sistem = (a.flags & ApplicationInfo.FLAG_SYSTEM) != 0, bulanik = sistem && Sistem.canliBulanik;
            String[] model = null; String tur = null;
            if (!sistem) { if (Arrays.binarySearch(d.oyunlar, Durum.appId(a.uid)) >= 0) model = d.telefon; }
            else if (magaza(a.packageName)) model = S23;
            else if (ANA_EKRAN.equals(a.packageName)) tur = Sistem.anaEkranAnim;
            if (!bulanik && model == null && tur == null) return b;
            Bundle y = new Bundle(b);
            if (bulanik) y.putBoolean(CANLI, true);
            if (model != null) y.putStringArray(KIMLIK, model);
            if (tur != null) y.putString(ANIM_ANAHTAR, tur);
            return y;
        } catch (Throwable t) { Log.e(ETIKET, "kimlikVer", t); return b; }
    }

    /** Galaxy Store ve dil paketlerini listeleyen ses hizmeti. */
    private static boolean magaza(String p) { return "com.sec.android.app.samsungapps".equals(p) || "com.samsung.android.intellivoiceservice".equals(p); }

    /** ActivityThread.handleBindApplication, uygulamanın hiçbir kodu çalışmadan: gelen model adı yalnız bu sürecin Build alanlarına yazılır, bulanıklık seçimi saklanır. */
    public static void kimlikAl(Bundle b) {
        if (b == null) return;
        try {
            canli = b.getBoolean(CANLI, false);
            anim = b.getString(ANIM_ANAHTAR);
            String[] k = b.getStringArray(KIMLIK);
            if (k == null || k.length != ALAN.length) return;
            for (int i = 0; i < ALAN.length; i++) Build.class.getField(ALAN[i]).set(null, k[i]);
        } catch (Throwable t) { Log.e(ETIKET, "kimlikAl", t); }
    }

    /**
     * SemFloatingFeature.getString/getInt başı: fotoğraf düzenleyici Stil ve metinle düzenlemeyi, Now Brief kartlarını ancak AI sürümü 20261 ise gösterir; S23 20253 bildirir.
     * Uygulamanın kendisi yamalanırsa Galaxy Store güncellemesi yamayı götürür; bu yüzden değer burada, yalnız bu iki uygulamaya verilir. Boş dönerse stok sürer.
     * Yazı olarak okuyan yalnız Now Brief: özel kartlar 20263 ve üstünü ister. Düzenleyici sayı okur.
     */
    public static String ozellik(String ad) {
        try {
            if (ad == null) return null;
            if (AI_ANAHTAR.equals(ad)) return aiGoren(ad) ? AI_YAZI : aiVideo() ? "20261" : null;
            if (BULANIK_ANAHTAR.equals(ad)) return canli ? "TRUE" : null;                 // floating_feature.xml'de FALSE: kapalıyken stok okuma sürer
            if (ANIM_ANAHTAR.equals(ad)) return anim;                                     // yalnız ana ekranda dolu; boşsa stok okuma sürer
            String y = duzenleyici(ad);
            return y != null && AI_GOREN[0].equals(ActivityThread.currentPackageName()) ? y : null;
        } catch (Throwable t) { return null; }
    }

    /** Ekran altı okuyucunun türü (FingerprintSensorProperties: 2 ses üstü, 3 optik). Samsung'un kendi ayarından okunur; stok A52'de "optical_display_phone". */
    public static byte okuyucuTuru() {
        String t = com.samsung.android.feature.SemFloatingFeature.getInstance().getString("SEC_FLOATING_FEATURE_BIOAUTH_CONFIG_FINGERPRINT_FEATURES");
        return (byte) (t != null && t.contains("optical") ? 3 : 2);
    }

    /**
     * StorageManagerService.isPassSupport başı: vold bu depoların anahtarını ayrı güvenlik yongasında (StrongBox) üretir; yonga yoksa üretim -68 ile düşer, isteyen uygulama çöker.
     * Yonga varsa Samsung'un kendi denetimleri sürer, yoksa uygulamalar kendi klasörlerini kullanır.
     */
    public static boolean guvenlikYongasi(Context c) {
        try { return c.getPackageManager().hasSystemFeature(PackageManager.FEATURE_STRONGBOX_KEYSTORE); } catch (Throwable t) { Log.e(ETIKET, "guvenlikYongasi", t); return false; }
    }

    /** Aynısı sayı olarak; 0 = stok sürer. */
    public static int ozellikSayi(String ad) { try { return aiGoren(ad) || AI_ANAHTAR.equals(ad) && aiVideo() ? AI_SAYI : 0; } catch (Throwable t) { return 0; } }

    /**
     * Yalnız fotoğraf düzenleyicinin gördüğü değerler. Sistemdeki filtre değeri A52 kamerasınındır; düzenleyicinin yeni filtre bölümü 1,3,4 ister.
     * Boş değer "bu telefonda yok" demektir: S23'ün yapay zekâ işlemcisine göre yazılmış en iyi yüz ve HDR dönüşümü.
     */
    private static String duzenleyici(String ad) {
        switch (ad) {
            case "SEC_FLOATING_FEATURE_CAMERA_CONFIG_MYFILTER": return "1,3,4";
            case "SEC_FLOATING_FEATURE_GALLERY_CONFIG_LIVEFOCUS_EFFECT_DUAL_BOKEH": return "BLUR,EFFECT,PORTRAIT,RELIGHT,REFOCUS,LIGHT360";
            case "SEC_FLOATING_FEATURE_GALLERY_CONFIG_BEST_FACE_MODE": case "SEC_FLOATING_FEATURE_MMFW_SUPPORT_AI_MASTERINGNET": return "";
            default: return null;
        }
    }

    private static boolean aiGoren(String ad) {
        if (!AI_ANAHTAR.equals(ad)) return false;
        String p = ActivityThread.currentPackageName();
        return AI_GOREN[0].equals(p) || AI_GOREN[1].equals(p);
    }

    private static boolean aiVideo() {
        String p = ActivityThread.currentPackageName();
        return AI_VIDEO[0].equals(p) || AI_VIDEO[1].equals(p);
    }

    static boolean dolu(Map<?, ?> m) { return m != null && !m.isEmpty(); }
}
