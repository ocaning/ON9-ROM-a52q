package com.on9.ayarlar;

import android.provider.Settings;
import android.widget.Toast;

import io.on9.Anahtar;

public final class AnaEkran extends Sayfa {
    @Override void kur() {
        logo();
        if (Ayar.korumada(this)) uyari(R.string.koruma, R.string.koruma_soz, () -> {
            if (Ayar.dene(this, r -> Settings.Global.putInt(r, Anahtar.SAYAC_SISTEM, 0) && Settings.Global.putInt(r, Anahtar.SAYAC_ARAYUZ, 0))) { Toast.makeText(this, R.string.koruma_tamam, Toast.LENGTH_LONG).show(); yenile(); }
        });
        baglanti(R.string.ekran, R.string.ekran_ozet, EkranSayfasi.class);
        baglanti(R.string.bildirim, R.string.bildirim_ozet, BildirimSayfasi.class);
        baglanti(R.string.uygulama, R.string.uygulama_ozet, UygulamaSayfasi.class);
        baglanti(R.string.gizlilik, R.string.gizlilik_ozet, GizlilikSayfasi.class);
        kartBitir();
        baglanti(R.string.hakkinda, R.string.hakkinda_ozet, HakkindaSayfasi.class);
    }
}
