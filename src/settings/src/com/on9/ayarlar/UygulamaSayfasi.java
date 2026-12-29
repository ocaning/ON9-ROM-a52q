package com.on9.ayarlar;

import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.provider.Settings;
import android.widget.Toast;

import io.on9.Anahtar;

public final class UygulamaSayfasi extends Sayfa {
    @Override void kur() {
        bolum(R.string.nowbrief);
        // Samsung'un kendi sayfası; S23 Ayarlar'ında girişi yok, kapalıyken Now Brief boş kalır
        baglanti(getString(R.string.nowbrief_ayar), getString(R.string.nowbrief_soz), () -> {
            try { startActivity(new Intent("com.samsung.android.smartsuggestions.LAUNCH_SETTINGS").setPackage("com.samsung.android.smartsuggestions")); }
            catch (ActivityNotFoundException | SecurityException e) { Toast.makeText(this, R.string.nowbrief_yok, Toast.LENGTH_LONG).show(); }
        });
        bolum(R.string.ekran_goruntusu);
        on9(R.string.guvenli, R.string.guvenli_soz, Anahtar.GUVENLI_EKRAN);
        on9(R.string.sessiz, R.string.sessiz_soz, Anahtar.GORUNTU_SESSIZ);
        bolum(R.string.kurma);
        on9(R.string.dusurme, R.string.dusurme_soz, Anahtar.SURUM_DUSURME);
        on9(R.string.eskisdk, R.string.eskisdk_soz, Anahtar.ESKI_SDK);
        on9(R.string.asks, R.string.asks_soz, Anahtar.ASKS);
        bolum(R.string.oyun);
        // sıra io.on9.Durum.TELEFON ile aynı
        CharSequence[] t = {getString(R.string.kapali), "Galaxy S23 Ultra", "Galaxy S24 Ultra", "Galaxy S25 Ultra"};
        int n = Settings.Global.getInt(getContentResolver(), Anahtar.OYUN_KIMLIGI, 0);
        secim(R.string.oyun_kimligi, R.string.oyun_kimligi_soz, t, n >= 0 && n < t.length ? n : 0, i -> Ayar.dene(this, c -> Settings.Global.putInt(c, Anahtar.OYUN_KIMLIGI, i)));
        liste(R.string.oyunlar, Anahtar.OYUNLAR);
        if (!Ayar.kancaVar()) not(R.string.kanca_yok);
    }
}
