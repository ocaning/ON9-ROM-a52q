package com.on9.ayarlar;

import io.on9.Anahtar;

public final class GizlilikSayfasi extends Sayfa {
    @Override void kur() {
        bolum(R.string.gizle_baslik);
        on9(R.string.gizle, R.string.gizle_soz, Anahtar.GIZLEME);
        liste(R.string.gizlenen, Anahtar.GIZLENEN);
        liste(R.string.goremeyen, Anahtar.GOREMEYEN);
        kartBitir();
        on9(R.string.gelistirici, R.string.gelistirici_soz, Anahtar.GELISTIRICI_GIZLE);
        if (!Ayar.kancaVar()) not(R.string.kanca_yok);
    }
}
