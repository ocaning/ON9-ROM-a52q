package com.on9.ayarlar;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.graphics.drawable.Drawable;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.BaseAdapter;
import android.widget.CheckBox;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.TextView;

import io.on9.Anahtar;

import java.text.Collator;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;

/** Kullanıcının kendi listesi. Hazır liste yoktur; seçim anında kaydedilir. */
public final class SecimEkrani extends Activity {
    static final String AD = "ad";
    private static final class Oge { String paket, ad; Drawable simge; boolean oyun; }

    private final List<Oge> hepsi = new ArrayList<>(), gorunen = new ArrayList<>();
    private Set<String> secili;
    private String anahtar;
    private TextView durum;

    private final BaseAdapter liste = new BaseAdapter() {
        @Override public int getCount() { return gorunen.size(); }
        @Override public Object getItem(int i) { return gorunen.get(i); }
        @Override public long getItemId(int i) { return i; }
        @Override public View getView(int i, View v, ViewGroup k) {
            LinearLayout s = v != null ? (LinearLayout) v : satir(); Oge o = gorunen.get(i);
            ((ImageView) s.getChildAt(0)).setImageDrawable(o.simge);
            LinearLayout m = (LinearLayout) s.getChildAt(1); ((TextView) m.getChildAt(0)).setText(o.ad); ((TextView) m.getChildAt(1)).setText(o.paket);
            ((CheckBox) s.getChildAt(2)).setChecked(secili.contains(o.paket)); return s;
        }
    };

    @Override protected void onCreate(Bundle b) {
        super.onCreate(b);
        String ad = getIntent().getStringExtra(AD);                                          // yalnız üç bilinen anahtar yazılabilir
        boolean oyunlar = Anahtar.OYUNLAR.equals(ad), kurulan = oyunlar || Anahtar.GOREMEYEN.equals(ad);
        anahtar = oyunlar ? Anahtar.OYUNLAR : kurulan ? Anahtar.GOREMEYEN : Anahtar.GIZLENEN; setTitle(oyunlar ? R.string.oyunlar : kurulan ? R.string.goremeyen : R.string.gizlenen); secili = Ayar.liste(this, anahtar);
        LinearLayout k = new LinearLayout(this); k.setOrientation(LinearLayout.VERTICAL); k.addView(Sayfa.baslikSatiri(this, getTitle(), true));
        EditText ara = new EditText(this); ara.setHint(R.string.ara); ara.setSingleLine(true); ara.setTextColor(getColor(R.color.yazi)); ara.setHintTextColor(getColor(R.color.yazi2)); ara.setBackgroundResource(R.drawable.kart);
        int p = Sayfa.dp(this, 18); ara.setPadding(p, p * 2 / 3, p, p * 2 / 3); LinearLayout.LayoutParams ap = new LinearLayout.LayoutParams(-1, -2); ap.bottomMargin = p * 2 / 3; k.addView(ara, ap);
        durum = Sayfa.yazi(this, getString(R.string.yukleniyor), 15, R.color.yazi2); durum.setPadding(p, p, p, p); k.addView(durum);
        ListView l = new ListView(this); l.setDivider(null); l.setBackgroundResource(R.drawable.kart); l.setClipToOutline(true); l.setAdapter(liste); k.addView(l, new LinearLayout.LayoutParams(-1, 0, 1));
        l.setOnItemClickListener((a, v, i, id) -> {
            String paket = gorunen.get(i).paket; Set<String> yeni = new java.util.LinkedHashSet<>(secili);
            if (!yeni.remove(paket)) yeni.add(paket);
            if (Ayar.yaz(this, anahtar, yeni)) { secili = yeni; liste.notifyDataSetChanged(); }
        });
        ara.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int a, int c, int d) {}
            @Override public void onTextChanged(CharSequence s, int a, int c, int d) {}
            @Override public void afterTextChanged(Editable e) { suz(e.toString()); }
        });
        setContentView(k); Sayfa.kenar(k);
        new Thread(() -> { List<Oge> y = yukle(kurulan, oyunlar); runOnUiThread(() -> { if (isDestroyed()) return; hepsi.addAll(y); durum.setVisibility(View.GONE); suz(ara.getText().toString()); }); }, "liste").start();
    }

    /** Göremeyen ve oyun listelerinde yalnız kullanıcının kurdukları vardır: sistem uygulamasını kör etmek telefonu bozabilir (kanca da ayrıca reddeder). */
    private List<Oge> yukle(boolean kurulan, boolean oyunlar) {
        PackageManager pm = getPackageManager(); Set<String> acilan = new HashSet<>(); List<Oge> l = new ArrayList<>();
        for (ResolveInfo r : pm.queryIntentActivities(new Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_LAUNCHER), 0)) acilan.add(r.activityInfo.packageName);
        for (ApplicationInfo a : pm.getInstalledApplications(0)) {
            boolean sistem = (a.flags & ApplicationInfo.FLAG_SYSTEM) != 0;
            if (kurulan ? sistem : sistem && !acilan.contains(a.packageName) && !a.packageName.startsWith("com.on9.")) continue;
            Oge o = new Oge(); o.paket = a.packageName; o.ad = String.valueOf(a.loadLabel(pm)); o.simge = a.loadIcon(pm); o.oyun = oyunlar && a.category == ApplicationInfo.CATEGORY_GAME; l.add(o);
        }
        Collator c = Collator.getInstance(); Set<String> once = secili;
        l.sort((x, y) -> { boolean a = once.contains(x.paket), b = once.contains(y.paket); return a != b ? (a ? -1 : 1) : x.oyun != y.oyun ? (x.oyun ? -1 : 1) : c.compare(x.ad, y.ad); });
        return l;
    }

    private void suz(String s) {
        String a = s.trim().toLowerCase(Locale.getDefault()); gorunen.clear();
        for (Oge o : hepsi) if (a.isEmpty() || o.ad.toLowerCase(Locale.getDefault()).contains(a) || o.paket.contains(a)) gorunen.add(o);
        liste.notifyDataSetChanged();
    }

    private LinearLayout satir() {
        int p = Sayfa.dp(this, 16); LinearLayout s = new LinearLayout(this); s.setGravity(Gravity.CENTER_VERTICAL); s.setPadding(p, p * 2 / 3, p, p * 2 / 3);
        s.addView(new ImageView(this), Sayfa.dp(this, 40), Sayfa.dp(this, 40));
        LinearLayout m = new LinearLayout(this); m.setOrientation(LinearLayout.VERTICAL); m.setPadding(p, 0, p, 0); m.addView(Sayfa.yazi(this, "", 16, R.color.yazi)); m.addView(Sayfa.yazi(this, "", 13, R.color.yazi2)); s.addView(m, new LinearLayout.LayoutParams(0, -2, 1));
        CheckBox c = new CheckBox(this); c.setClickable(false); c.setFocusable(false); s.addView(c); return s;
    }
}
