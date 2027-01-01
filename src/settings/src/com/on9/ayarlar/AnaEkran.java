package com.on9.ayarlar;

public final class AnaEkran extends Sayfa {
    @Override void kur() {
        logo();
        baglanti(R.string.ekran, R.string.ekran_ozet, EkranSayfasi.class);
        baglanti(R.string.bildirim, R.string.bildirim_ozet, BildirimSayfasi.class);
        baglanti(R.string.uygulama, R.string.uygulama_ozet, UygulamaSayfasi.class);
        baglanti(R.string.gizlilik, R.string.gizlilik_ozet, GizlilikSayfasi.class);
        kartBitir();
        baglanti(R.string.hakkinda, R.string.hakkinda_ozet, HakkindaSayfasi.class);
    }
}
