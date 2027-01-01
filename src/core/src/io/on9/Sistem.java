package io.on9;

import android.app.ActivityThread;
import android.app.IActivityManager;
import android.content.BroadcastReceiver;
import android.content.ContentResolver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.database.ContentObserver;
import android.net.Uri;
import android.os.Binder;
import android.os.Handler;
import android.os.HandlerThread;
import android.os.IBinder;
import android.os.Process;
import android.os.ServiceManager;
import android.provider.Settings;
import android.util.Log;
import android.view.IWindowManager;

import java.util.Arrays;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Set;

/** system_server tarafı: ayarları arka planda okur, {@link Durum} yayınlar. Açılış yolunda bekleyen hiçbir iş yapmaz. */
final class Sistem {
    private static final String ARAYUZ = "com.android.systemui";
    /** Anahtara art arda dokunulursa arayüz bir kez yenilenir. */
    private static final long YENILE_MS = 800L;

    private static volatile Context baglam;
    private static Handler isci;
    /** Yeni başlayan sistem uygulamalarına verilecek değer; iki değer de stok kod yoludur. */
    static volatile boolean canliBulanik;
    private static boolean arayuzdeki;                                                    // calisan SystemUI'nin degeri, yalniz isci is parcaciginda
    /** Ana ekrana verilecek animasyon turu; null ise floating_feature.xml'deki deger surer. */
    static volatile String anaEkranAnim;
    private static String anaEkrandaki;                                                   // calisan ana ekranin degeri, yalniz isci is parcaciginda
    private Sistem() {}

    static void basla(Context c) {
        if (c == null || baglam != null) return;
        baglam = c;
        HandlerThread t = new HandlerThread("on9", Process.THREAD_PRIORITY_BACKGROUND);
        t.start();
        isci = new Handler(t.getLooper());
        isci.post(new Runnable() { @Override public void run() { ilk(); } });
    }

    private static void ilk() {
        canliBulanik = arayuzdeki = acik(Anahtar.CANLI_BULANIK);
        anaEkranAnim = anaEkrandaki = animasyon();
        yukle();
        try {
            ContentResolver r = baglam.getContentResolver();
            final Runnable y = new Runnable() { @Override public void run() { arayuzuYenile(); } };
            r.registerContentObserver(Uri.withAppendedPath(Settings.Global.CONTENT_URI, Anahtar.CANLI_BULANIK), false, new ContentObserver(isci) {
                @Override public void onChange(boolean kendi) { canliBulanik = acik(Anahtar.CANLI_BULANIK); isci.removeCallbacks(y); isci.postDelayed(y, YENILE_MS); }
            });
            final Runnable z = new Runnable() { @Override public void run() { anaEkraniYenile(); } };
            r.registerContentObserver(Uri.withAppendedPath(Settings.Global.CONTENT_URI, Anahtar.ANA_EKRAN_ANIM), false, new ContentObserver(isci) {
                @Override public void onChange(boolean kendi) { anaEkranAnim = animasyon(); isci.removeCallbacks(z); isci.postDelayed(z, YENILE_MS); }
            });
            ContentObserver g = new ContentObserver(isci) { @Override public void onChange(boolean kendi) { yukle(); } };
            for (String a : Anahtar.SISTEM) r.registerContentObserver(Uri.withAppendedPath(Settings.Global.CONTENT_URI, a), false, g);
        } catch (Throwable t) { Log.e(Kanca.ETIKET, "gozlemci", t); }
        try {
            IntentFilter f = new IntentFilter();
            f.addAction(Intent.ACTION_PACKAGE_ADDED); f.addAction(Intent.ACTION_PACKAGE_REMOVED); f.addDataScheme("package");
            baglam.registerReceiver(new BroadcastReceiver() {
                @Override public void onReceive(Context c, Intent i) {                    // yeniden kurulan uygulamanin kimligi degisir
                    if (acik(Anahtar.GIZLEME) || telefon() != null) yukle();
                }
            }, f, null, isci, Context.RECEIVER_NOT_EXPORTED);
        } catch (Throwable t) { Log.e(Kanca.ETIKET, "alici", t); }
    }

    private static boolean acik(String ad) {
        try { return Settings.Global.getInt(baglam.getContentResolver(), ad, 0) == 1; } catch (Throwable t) { return false; }
    }

    /** secili animasyon turu; hic secilmediyse ya da deger taninmiyorsa null */
    private static String animasyon() {
        try { int n = Settings.Global.getInt(baglam.getContentResolver(), Anahtar.ANA_EKRAN_ANIM, -1); return n >= 0 && n < Kanca.ANIM.length ? Kanca.ANIM[n] : null; }
        catch (Throwable t) { return null; }
    }

    /** secili telefonun kimligi; kapaliysa ya da deger taninmiyorsa null */
    private static String[] telefon() {
        try { int n = Settings.Global.getInt(baglam.getContentResolver(), Anahtar.OYUN_KIMLIGI, 0); return n > 0 && n <= Durum.TELEFON.length ? Durum.TELEFON[n - 1] : null; }
        catch (Throwable t) { return null; }
    }

    private static void yukle() {
        try {
            Durum eski = Durum.simdi, yeni = oku();
            Durum.simdi = yeni;
            if (!yeni.ayni(eski)) paketCevaplariniDusur();
            if (yeni.guvenliEkran != eski.guvenliEkran) pencereleriYenile();
        } catch (Throwable t) { Durum.simdi = Durum.KAPALI; Log.e(Kanca.ETIKET, "yukle", t); }
    }

    private static Durum oku() {
        boolean ge = acik(Anahtar.GUVENLI_EKRAN), gs = acik(Anahtar.GORUNTU_SESSIZ), sd = acik(Anahtar.SURUM_DUSURME), es = acik(Anahtar.ESKI_SDK),
                as = acik(Anahtar.ASKS), gl = acik(Anahtar.GELISTIRICI_GIZLE), gz = acik(Anahtar.GIZLEME);
        String[] tel = telefon();
        if (!(ge || gs || sd || es || as || gl || gz || tel != null)) return Durum.KAPALI;         // hicbiri acik degilse yazma da yok, stok gibi

        PackageManager pm = baglam.getPackageManager();
        int arayuz = kimlik(pm, ARAYUZ);
        if (arayuz < 0) ge = false;                                                       // PIN ekraninin sahibi bilinmeden koruma kaldirilmaz
        int[] gorebilen = new int[0]; Map<String, Integer> gizlenen = new HashMap<>();
        if (gz) {
            gorebilen = gorebilenler(pm);
            for (String p : liste(Anahtar.GIZLENEN)) gizlenen.put(p, kimlik(pm, p));
        }
        return new Durum(ge, gs, sd, es, as, gl, gz && Kanca.dolu(gizlenen), arayuz, gorebilen, gizlenen,
                tel == null ? new int[0] : kimlikler(pm, Anahtar.OYUNLAR), tel);
    }

    /** Gizlenenleri her zaman gorebilenler: ana ekran, ON9 Ayarlari ve dosya/indirme icin iki sistem parcasi. */
    private static final String[] GOREBILEN = {Kanca.ANA_EKRAN, "com.on9.ayarlar",
            "com.google.android.providers.media.module", "com.android.providers.downloads"};

    private static int[] gorebilenler(PackageManager pm) {
        Set<String> p = new HashSet<>(Arrays.asList(GOREBILEN));
        for (ResolveInfo r : pm.queryIntentActivities(new Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_HOME),
                PackageManager.MATCH_DIRECT_BOOT_AWARE | PackageManager.MATCH_DIRECT_BOOT_UNAWARE)) p.add(r.activityInfo.packageName);
        int n = 0; int[] l = new int[p.size()];
        for (String x : p) { int k = kimlik(pm, x); if (k >= Durum.ILK_UYGULAMA) l[n++] = k; }
        l = Arrays.copyOf(l, n); Arrays.sort(l); return l;
    }

    /** Listedeki paketlerden kullanicinin kurduklari, sirali appId olarak; sistem uygulamalari atlanir. */
    private static int[] kimlikler(PackageManager pm, String ad) {
        String[] g = liste(ad); int n = 0; int[] l = new int[g.length];
        for (String p : g) { int k = kimlik(pm, p); if (k >= Durum.ILK_UYGULAMA && !sistemPaketi(pm, p)) l[n++] = k; }
        l = Arrays.copyOf(l, n); Arrays.sort(l); return l;
    }

    private static String[] liste(String ad) {
        String s = Settings.Global.getString(baglam.getContentResolver(), ad);
        return s == null || s.isEmpty() ? new String[0] : s.split(",");
    }

    private static int kimlik(PackageManager pm, String paket) {
        try { return Durum.appId(pm.getPackageUid(paket, 0)); } catch (PackageManager.NameNotFoundException e) { return -1; }
    }

    private static boolean sistemPaketi(PackageManager pm, String paket) {
        try { return (pm.getApplicationInfo(paket, 0).flags & ApplicationInfo.FLAG_SYSTEM) != 0; } catch (PackageManager.NameNotFoundException e) { return false; }
    }

    /** Uygulama sureclerindeki eski getPackageInfo cevaplari gecersiz olur (gizli API, framework icinden yansimayla). */
    private static void paketCevaplariniDusur() {
        try { PackageManager.class.getMethod("invalidatePackageInfoCache").invoke(null); } catch (Throwable t) { Log.e(Kanca.ETIKET, "onbellek", t); }
    }

    /** Acik pencerelerin koruma isaretini yeniden hesaplatir; pencere hizmeti daha kurulmadiysa gerek yok. */
    private static void pencereleriYenile() {
        try {
            IBinder b = ServiceManager.getService("window");
            if (b != null) IWindowManager.Stub.asInterface(b).refreshScreenCaptureDisabled();
        } catch (Throwable t) { Log.e(Kanca.ETIKET, "pencere", t); }
    }

    /** SystemUI bulaniklik anahtarini yalniz acilirken okur. Stok yontem: surec kendini kapatir, surekli surec oldugu icin sistem hemen yeniden baslatir. */
    private static void arayuzuYenile() {
        if (arayuzdeki == canliBulanik) return;
        try {
            IActivityManager am = IActivityManager.Stub.asInterface(ServiceManager.getService("activity"));
            am.killApplicationProcess(ARAYUZ, baglam.getPackageManager().getPackageUid(ARAYUZ, 0));
            arayuzdeki = canliBulanik;
        } catch (Throwable t) { Log.e(Kanca.ETIKET, "arayuz", t); }
    }

    /** Ana ekran animasyon turunu yalniz acilirken okur; sureci kapanir, sistem yeniden baslatir. */
    private static void anaEkraniYenile() {
        String yeni = anaEkranAnim;
        if (yeni == null ? anaEkrandaki == null : yeni.equals(anaEkrandaki)) return;
        try {
            IActivityManager am = IActivityManager.Stub.asInterface(ServiceManager.getService("activity"));
            am.killApplicationProcess(Kanca.ANA_EKRAN, baglam.getPackageManager().getPackageUid(Kanca.ANA_EKRAN, 0));
            anaEkrandaki = yeni;
        } catch (Throwable t) { Log.e(Kanca.ETIKET, "anaEkran", t); }
    }

    static boolean bildirimOnceligi() {
        Context c = Process.myUid() == Process.SYSTEM_UID ? baglam : ActivityThread.currentApplication();   // sistemde saglayici kurulmadan sorulursa stok
        return c != null && Settings.Global.getInt(c.getContentResolver(), Anahtar.BILDIRIM_ONCELIK, 0) == 1;
    }

    static boolean yazabilir(int uid) {
        Context c = baglam;
        if (c == null) return false;
        try { return c.checkPermission("android.permission.WRITE_SECURE_SETTINGS", Binder.getCallingPid(), uid) == PackageManager.PERMISSION_GRANTED; }
        catch (Throwable t) { return false; }
    }

    /** Gelistirici durumu yalniz kullanicinin kurdugu uygulamalardan saklanir. Bilinmiyorsa true: stok deger verilir. */
    static boolean sistemUygulamasi(int uid) {
        Context c = baglam;
        if (c == null) return true;
        long k = Binder.clearCallingIdentity();
        try {
            PackageManager pm = c.getPackageManager(); String[] p = pm.getPackagesForUid(uid);
            if (p == null || p.length == 0) return true;
            for (String x : p) if (sistemPaketi(pm, x)) return true;
            return false;
        } catch (Throwable t) { return true; }
        finally { Binder.restoreCallingIdentity(k); }
    }
}
