package com.on9.ayarlar;

import android.provider.Settings;

import io.on9.Anahtar;

public final class BildirimSayfasi extends Sayfa {
    @Override void kur() {
        // on9 anahtarı özelliği cihazda var eder (açılışta okunur), stok anahtar kullanıcının aç/kapa tercihidir
        anahtar(R.string.oncelik, R.string.oncelik_soz, Ayar.acik(this, Anahtar.BILDIRIM_ONCELIK), Ayar.kancaVar(),
                a -> Ayar.dene(this, r -> Settings.Global.putInt(r, Anahtar.BILDIRIM_ONCELIK, a ? 1 : 0) && Settings.Secure.putInt(r, Ayar.ONCELIK_STOK, a ? 1 : 0)));
        anahtar(R.string.aghizi, R.string.aghizi_soz, Settings.Secure.getInt(getContentResolver(), Ayar.AG_HIZI, 0) > 0, true,
                a -> Ayar.dene(this, r -> Settings.Secure.putInt(r, Ayar.AG_HIZI, a ? 1 : 0)));
        if (!Ayar.kancaVar()) not(R.string.kanca_yok);
    }
}
