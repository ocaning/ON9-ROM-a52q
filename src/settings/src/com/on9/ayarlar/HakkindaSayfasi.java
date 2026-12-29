package com.on9.ayarlar;

import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.widget.Toast;

public final class HakkindaSayfasi extends Sayfa {
    private static final String KAYNAK = "github.com/ocaning/ON9-Kernel-a52q";

    @Override void kur() {
        String s = ozellik("ro.on9.surum"), t = ozellik("ro.on9.tarih");
        satir(getString(R.string.surum), s.isEmpty() ? "?" : t.isEmpty() ? s : s + " (" + t + ")", null);
        baglanti(getString(R.string.guncelle), getString(R.string.guncelle_soz), () -> {
            try { startActivity(new Intent("com.on9.guncelleme.AC").setPackage("com.on9.guncelleme")); }
            catch (ActivityNotFoundException | SecurityException e) { Toast.makeText(this, R.string.guncelle_yok, Toast.LENGTH_LONG).show(); }
        });
        kartBitir();
        satir(getString(R.string.android), Build.VERSION.RELEASE, null);
        satir(getString(R.string.yama), Build.VERSION.SECURITY_PATCH, null);
        satir(getString(R.string.yapim), Build.DISPLAY, null);
        satir(getString(R.string.cekirdek), System.getProperty("os.version", "?"), null);
        baglanti(getString(R.string.kaynak), getString(R.string.kaynak_soz), () -> {
            try { startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://" + KAYNAK))); }
            catch (ActivityNotFoundException e) { Toast.makeText(this, KAYNAK, Toast.LENGTH_LONG).show(); }
        });
        kartBitir();
        satir(getString(R.string.tesekkur), getString(R.string.tesekkur_soz), null);
    }

    private static String ozellik(String ad) { try { return (String) Class.forName("android.os.SystemProperties").getMethod("get", String.class, String.class).invoke(null, ad, ""); } catch (ReflectiveOperationException e) { return ""; } }
}
