package io.on9;

import android.app.ActivityThread;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.database.ContentObserver;
import android.net.Uri;
import android.os.BatteryManager;
import android.os.Handler;
import android.os.HandlerThread;
import android.os.Looper;
import android.os.PowerManager;
import android.os.Process;
import android.os.SystemClock;
import android.provider.Settings;
import android.util.Log;

import java.lang.ref.WeakReference;
import java.util.Locale;

/**
 * SystemUI tarafı: kilit ekranındaki şarj yazısının sonuna pile giren gücü ekler. Seçenek kapalıyken pil dinlenmez.
 * Ölçüm arka planda yapılır; ekranı çizen iş parçacığı yalnız hazır yazıyı alır.
 */
final class Sarj {
    private static final String YENILE = "-$$Nest$mupdateDefaultIndications";
    private static final long ARALIK_MS = 4000L;

    private static volatile String ek = "";
    private static volatile WeakReference<Object> yazan = new WeakReference<Object>(null);
    private static boolean basladi;                                                       // yalnız ana iş parçacığı
    private static Context baglam;
    private static Handler isci, ana;
    private static BroadcastReceiver alici;                                               // bundan sonrakiler yalnız isci
    private static int kip;
    private static long son;
    private Sarj() {}

    static String yazi(Object cagiran, String stok) {
        if (yazan.get() != cagiran) yazan = new WeakReference<Object>(cagiran);
        if (!basladi) { basladi = true; basla(); }
        String e = ek;
        return e.isEmpty() || stok == null || stok.isEmpty() ? stok : stok + " · " + e;
    }

    private static void basla() {
        baglam = ActivityThread.currentApplication();
        if (baglam == null) return;
        HandlerThread t = new HandlerThread("on9-sarj", Process.THREAD_PRIORITY_BACKGROUND);
        t.start();
        isci = new Handler(t.getLooper()); ana = new Handler(Looper.getMainLooper());
        isci.post(new Runnable() {
            @Override public void run() {
                try {
                    baglam.getContentResolver().registerContentObserver(Uri.withAppendedPath(Settings.Global.CONTENT_URI, Anahtar.SARJ), false,
                            new ContentObserver(isci) { @Override public void onChange(boolean kendi) { kur(); } });
                } catch (Throwable h) { Log.e(Kanca.ETIKET, "sarj gozlemci", h); }
                kur();
            }
        });
    }

    private static void kur() {
        try {
            kip = Settings.Global.getInt(baglam.getContentResolver(), Anahtar.SARJ, 0);
            if (kip > 0 && alici == null) {
                BroadcastReceiver a = new BroadcastReceiver() { @Override public void onReceive(Context c, Intent i) { olc(i); } };
                baglam.registerReceiver(a, new IntentFilter(Intent.ACTION_BATTERY_CHANGED), null, isci, Context.RECEIVER_NOT_EXPORTED);
                alici = a;                                                                // yapışkan yayın: ilk değer hemen gelir
            } else if (kip <= 0 && alici != null) {
                baglam.unregisterReceiver(alici); alici = null; yayinla("");
            }
            son = 0;
        } catch (Throwable t) { ek = ""; Log.e(Kanca.ETIKET, "sarj", t); }
    }

    private static void olc(Intent i) {
        try {
            if (kip <= 0) return;
            if (i.getIntExtra(BatteryManager.EXTRA_PLUGGED, 0) == 0) { ek = ""; son = 0; return; }   // yazıyı fiş çekilince SystemUI kendisi kaldırır
            long simdi = SystemClock.elapsedRealtime();
            if (son != 0 && simdi - son < ARALIK_MS) return;
            son = simdi;
            BatteryManager b = baglam.getSystemService(BatteryManager.class);
            yayinla(metin(kip, b.getIntProperty(BatteryManager.BATTERY_PROPERTY_CURRENT_NOW), i.getIntExtra(BatteryManager.EXTRA_VOLTAGE, 0),
                    i.getIntExtra(BatteryManager.EXTRA_TEMPERATURE, 0), Locale.getDefault()));
        } catch (Throwable t) { ek = ""; Log.e(Kanca.ETIKET, "sarj olcum", t); }
    }

    /** Akım Samsung çekirdeğinde mA, Android tanımında µA gelir; 20.000 üstü µA sayılır (A52'de en çok ~6.000 mA). Pile akım girmiyorsa boş. */
    static String metin(int kip, int akim, int gerilim, int isi, Locale dil) {
        double mA = akim > 20000 ? akim / 1000.0 : akim, mV = gerilim > 100000 ? gerilim / 1000.0 : gerilim, w = mA * mV / 1e6;
        if (akim <= 0 || gerilim <= 0 || w < 0.05 || w > 100) return "";
        String s = String.format(dil, "%.1f W", w);
        return kip >= 2 && isi > 0 ? s + String.format(dil, " · %.0f °C", isi / 10.0) : s;
    }

    private static void yayinla(String yeni) {
        if (yeni.equals(ek)) return;
        ek = yeni;
        final Object y = yazan.get(); PowerManager p = baglam.getSystemService(PowerManager.class);
        if (y == null || p == null || !p.isInteractive()) return;                         // ekran kapalıyken yeniden çizdirme
        ana.post(new Runnable() {
            @Override public void run() {
                try { y.getClass().getMethod(YENILE, y.getClass()).invoke(null, y); } catch (Throwable t) { Log.e(Kanca.ETIKET, "sarj yenile", t); }
            }
        });
    }
}
