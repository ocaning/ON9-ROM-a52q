package com.on9.ayarlar;

import io.on9.Anahtar;

public final class GizlilikSayfasi extends Sayfa {
    @Override void kur() {
        bolum(R.string.gizle_baslik);
        on9(R.string.gizle, R.string.gizle_soz, Anahtar.GIZLEME);
        liste(R.string.gizlenen, Anahtar.GIZLENEN);
        kartBitir();
        on9(R.string.gelistirici, R.string.gelistirici_soz, Anahtar.GELISTIRICI_GIZLE);
        on9(R.string.kok_gizle, R.string.kok_gizle_soz, Anahtar.KOK_GIZLE);
        if (!Ayar.kancaVar()) not(R.string.kanca_yok);
    }
}
