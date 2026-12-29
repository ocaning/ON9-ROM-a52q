package com.on9.ayarlar;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Intent;
import android.graphics.Insets;
import android.graphics.Typeface;
import android.os.Bundle;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowInsets;
import android.view.accessibility.AccessibilityNodeInfo;
import android.widget.ImageButton;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.Switch;
import android.widget.TextView;

/** Bütün sayfaların ortak görünümü: büyük başlık, yuvarlak köşeli kartlar, satırlar. */
abstract class Sayfa extends Activity {
    private LinearLayout govde, kart;

    /** Satırları kurar; sayfa her öne geldiğinde yeniden çağrılır, değerler hep günceldir. */
    abstract void kur();

    @Override protected void onCreate(Bundle b) {
        super.onCreate(b);
        ScrollView k = new ScrollView(this); k.setClipToPadding(false); k.setFillViewport(true);
        govde = dikey(); k.addView(govde, new ViewGroup.LayoutParams(-1, -2)); setContentView(k); kenar(k);
    }

    @Override protected void onResume() {
        super.onResume();
        yenile();
    }

    /** Ekran kenarları (durum/gezinme çubuğu, çentik); geniş ekranda içerik ortada kalır. */
    static void kenar(View v) {
        final int yan = dp(v, 14), enCok = dp(v, 640);
        v.setOnApplyWindowInsetsListener((w, i) -> {
            Insets s = i.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout() | WindowInsets.Type.ime());
            int fazla = Math.max(0, (w.getResources().getDisplayMetrics().widthPixels - s.left - s.right - enCok) / 2);
            w.setPadding(s.left + yan + fazla, s.top, s.right + yan + fazla, s.bottom + yan); return i;
        });
    }

    static View baslikSatiri(Activity a, CharSequence m, boolean geri) {
        LinearLayout s = new LinearLayout(a); s.setGravity(Gravity.CENTER_VERTICAL); s.setPadding(0, dp(a, 26), 0, dp(a, 14));
        if (geri) {
            ImageButton g = new ImageButton(a); g.setImageResource(R.drawable.geri); g.setBackgroundResource(R.drawable.satir); g.setContentDescription(a.getString(R.string.geri));
            g.setOnClickListener(v -> a.finish()); s.addView(g, dp(a, 48), dp(a, 48));
        }
        TextView t = yazi(a, m, 28, R.color.yazi); t.setTypeface(Typeface.create("sec-600", Typeface.BOLD)); t.setAccessibilityHeading(true); t.setPadding(dp(a, geri ? 4 : 12), 0, 0, 0);
        s.addView(t, new LinearLayout.LayoutParams(0, -2, 1)); return s;
    }

    /** Logo kartı: zemini iki temada da koyu, logo renkleri değişmez. */
    void logo() {
        ImageView r = new ImageView(this); r.setImageResource(R.drawable.logo); r.setBackgroundResource(R.drawable.logo_zemin); r.setContentDescription("ON9");
        r.setPadding(dp(28), dp(30), dp(28), dp(30)); LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(-1, dp(150)); p.bottomMargin = dp(12); govde.addView(r, p); kart = null;
    }

    void bolum(int baslik) {
        kart = null; TextView t = yazi(this, getString(baslik), 14, R.color.yazi2); t.setTypeface(Typeface.DEFAULT_BOLD); t.setAccessibilityHeading(true);
        t.setPadding(dp(14), dp(16), dp(14), dp(6)); govde.addView(t);
    }
    void not(int metin) { kart = null; TextView t = yazi(this, getString(metin), 14, R.color.yazi2); t.setPadding(dp(14), dp(12), dp(14), dp(4)); govde.addView(t); }

    private void yeniKart(int zemin) {
        kart = dikey(); kart.setBackgroundResource(zemin); kart.setClipToOutline(true);
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(-1, -2); p.bottomMargin = dp(12); govde.addView(kart, p);
    }
    void kartBitir() { kart = null; }

    /** Satır: başlık, altında açıklama (boş olabilir), sağda isteğe bağlı parça. */
    LinearLayout satir(CharSequence baslik, CharSequence aciklama, View sag) {
        if (kart == null) yeniKart(R.drawable.kart);
        else { View c = new View(this); c.setBackgroundResource(R.color.cizgi); LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(-1, Math.max(1, dp(1) / 2)); p.setMarginStart(dp(22)); p.setMarginEnd(dp(22)); kart.addView(c, p); }
        LinearLayout s = new LinearLayout(this); s.setGravity(Gravity.CENTER_VERTICAL); s.setMinimumHeight(dp(64)); s.setPadding(dp(22), dp(13), dp(22), dp(13));
        LinearLayout m = dikey(); m.addView(yazi(this, baslik, 17, R.color.yazi));
        if (aciklama != null && aciklama.length() > 0) { TextView t = yazi(this, aciklama, 14, R.color.yazi2); t.setPadding(0, dp(3), 0, 0); m.addView(t); }
        s.addView(m, new LinearLayout.LayoutParams(0, -2, 1));
        if (sag != null) { LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(-2, -2); p.setMarginStart(dp(16)); s.addView(sag, p); }
        kart.addView(s); return s;
    }

    void baglanti(CharSequence baslik, CharSequence aciklama, Runnable is) { LinearLayout s = satir(baslik, aciklama, null); s.setBackgroundResource(R.drawable.satir); s.setOnClickListener(v -> is.run()); }
    void baglanti(int baslik, int aciklama, Class<? extends Activity> hedef) { baglanti(getString(baslik), getString(aciklama), () -> startActivity(new Intent(this, hedef))); }
    void uyari(int baslik, int aciklama, Runnable is) { yeniKart(R.drawable.kart_uyari); baglanti(getString(baslik), getString(aciklama), is); kart = null; }

    interface Yazici { boolean yaz(boolean acik); }
    /** Anahtarlı satır. Yazma başarısızsa anahtar eski yerine döner. */
    void anahtar(int baslik, int aciklama, boolean acik, boolean etkin, Yazici y) {
        Switch a = new Switch(this); a.setChecked(acik); a.setClickable(false); a.setFocusable(false); a.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
        LinearLayout s = satir(getString(baslik), getString(aciklama), a);
        s.setEnabled(etkin); a.setEnabled(etkin); if (!etkin) { s.setAlpha(0.45f); }
        s.setBackgroundResource(R.drawable.satir); s.setOnClickListener(v -> { boolean yeni = !a.isChecked(); if (y.yaz(yeni)) a.setChecked(yeni); });
        s.setAccessibilityDelegate(new View.AccessibilityDelegate() {
            @Override public void onInitializeAccessibilityNodeInfo(View v, AccessibilityNodeInfo i) { super.onInitializeAccessibilityNodeInfo(v, i); i.setClassName(Switch.class.getName()); i.setCheckable(true); i.setChecked(a.isChecked()); }
        });
    }
    /** io.on9 kancasına bağlı anahtar. */
    void on9(int baslik, int aciklama, String ad) { anahtar(baslik, aciklama, Ayar.acik(this, ad), Ayar.kancaVar(), a -> Ayar.yaz(this, ad, a)); }

    interface Secici { boolean sec(int sira); }
    void secim(int baslik, int aciklama, CharSequence[] secenek, int secili, Secici s) {
        String simdi = getString(baslik); CharSequence deger = secili < 0 ? getString(R.string.ozel) : secenek[secili];
        TextView d = yazi(this, deger, 15, R.color.vurgu); d.setGravity(Gravity.END); d.setMaxWidth(dp(130));
        LinearLayout r = satir(simdi, getString(aciklama), d); r.setBackgroundResource(R.drawable.satir);
        r.setOnClickListener(v -> new AlertDialog.Builder(this).setTitle(baslik).setSingleChoiceItems(secenek, secili, (p, i) -> { p.dismiss(); if (s.sec(i)) yenile(); }).show());
    }
    /** Uygulama listesine giden satır; altında kaç uygulama seçildiği yazar. */
    void liste(int baslik, String ad) {
        int n = Ayar.liste(this, ad).size();
        baglanti(getString(baslik), n == 0 ? getString(R.string.yok) : getResources().getQuantityString(R.plurals.secildi, n, n),
                () -> startActivity(new Intent(this, SecimEkrani.class).putExtra(SecimEkrani.AD, ad)));
    }
    void yenile() { govde.removeAllViews(); kart = null; govde.addView(baslikSatiri(this, getTitle(), !(this instanceof AnaEkran))); kur(); }

    private LinearLayout dikey() { LinearLayout l = new LinearLayout(this); l.setOrientation(LinearLayout.VERTICAL); return l; }
    static TextView yazi(Activity a, CharSequence m, int sp, int renk) { TextView t = new TextView(a); t.setText(m); t.setTextSize(sp); t.setTextColor(a.getColor(renk)); return t; }
    int dp(int d) { return dp(this, d); }
    static int dp(Activity a, int d) { return Math.round(TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, d, a.getResources().getDisplayMetrics())); }
    static int dp(View v, int d) { return Math.round(TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_DIP, d, v.getResources().getDisplayMetrics())); }
}
