package com.on9.ayarlar;

import android.content.ContentResolver;
import android.content.Context;
import android.provider.Settings;
import android.widget.Toast;

import io.on9.Anahtar;

import java.util.LinkedHashSet;
import java.util.Set;

/** Ayar okuma/yazma. on9_* anahtarları Global'dedir; ötekiler stok Samsung anahtarlarıdır (Samsung'un kendi ekranı da aynısını yazar). */
final class Ayar {
    static final int ESIK = 3;
    static final String AG_HIZI = "quickstar_indicator_show_netspeed", ONCELIK_STOK = "noti_intelligence_priority_content",
            BULANIK_KAPALI = "disable_window_blurs", SAYDAM_AZALT = "accessibility_reduce_transparency";
    static final String[] ANIMASYON = {"window_animation_scale", "transition_animation_scale", "animator_duration_scale"};
    private Ayar() {}

    /** Sistem kancaları (io.on9) bu yapımda var mı? Yoksa onlara bağlı seçenekler soluk gösterilir. */
    static boolean kancaVar() {
        try { return (int) Class.forName("io.on9.Kanca").getMethod("surum").invoke(null) >= 1; } catch (Throwable t) { return false; }
    }

    static boolean acik(Context c, String ad) { return Settings.Global.getInt(c.getContentResolver(), ad, 0) == 1; }
    static boolean yaz(Context c, String ad, boolean a) { return dene(c, r -> Settings.Global.putInt(r, ad, a ? 1 : 0)); }

    static Set<String> liste(Context c, String ad) {
        Set<String> l = new LinkedHashSet<>(); String s = Settings.Global.getString(c.getContentResolver(), ad);
        if (s != null) for (String p : s.split(",")) if (!p.isEmpty()) l.add(p);
        return l;
    }
    static boolean yaz(Context c, String ad, Set<String> l) { return dene(c, r -> Settings.Global.putString(r, ad, String.join(",", l))); }

    static boolean korumada(Context c) {
        ContentResolver r = c.getContentResolver();
        return Settings.Global.getInt(r, Anahtar.SAYAC_SISTEM, 0) >= ESIK || Settings.Global.getInt(r, Anahtar.SAYAC_ARAYUZ, 0) >= ESIK;
    }

    interface Is { boolean yap(ContentResolver r); }
    static boolean dene(Context c, Is i) {
        boolean t; try { t = i.yap(c.getContentResolver()); } catch (RuntimeException e) { t = false; }
        if (!t) Toast.makeText(c, R.string.yazilamadi, Toast.LENGTH_LONG).show();
        return t;
    }
}
