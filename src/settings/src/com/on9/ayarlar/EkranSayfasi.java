package com.on9.ayarlar;

import android.content.ContentResolver;
import android.provider.Settings;

import io.on9.Anahtar;

public final class EkranSayfasi extends Sayfa {
    private static final float[] HIZ = {0f, 0.5f, 1f, 1.5f};

    @Override void kur() {
        ContentResolver r = getContentResolver();
        secim(R.string.animasyon, R.string.animasyon_soz, new CharSequence[]{getString(R.string.an_kapali), getString(R.string.an_hizli), getString(R.string.an_olagan), getString(R.string.an_yavas)},
                hiz(r), i -> Ayar.dene(this, c -> { boolean t = true; for (String a : Ayar.ANIMASYON) t &= Settings.Global.putFloat(c, a, HIZ[i]); return t; }));
        anahtar(R.string.bulanik, R.string.bulanik_soz, Settings.Global.getInt(r, Ayar.BULANIK_KAPALI, 0) == 0 && Settings.Global.getInt(r, Ayar.SAYDAM_AZALT, 0) == 0, true,
                a -> Ayar.dene(this, c -> Settings.Global.putInt(c, Ayar.BULANIK_KAPALI, a ? 0 : 1) && Settings.Global.putInt(c, Ayar.SAYDAM_AZALT, a ? 0 : 1)));
        on9(R.string.canli, R.string.canli_soz, Anahtar.CANLI_BULANIK);                   // System UI'yi io.on9.Sistem yeniden başlatır
        if (Ayar.kancaVar()) secim(R.string.ana_anim, R.string.ana_anim_soz, new CharSequence[]{getString(R.string.aa_yuksek), getString(R.string.aa_orta), getString(R.string.aa_dusuk), getString(R.string.aa_endusuk)},
                Math.min(3, Math.max(0, Settings.Global.getInt(r, Anahtar.ANA_EKRAN_ANIM, 2))), i -> Ayar.dene(this, c -> Settings.Global.putInt(c, Anahtar.ANA_EKRAN_ANIM, i)));
        if (Ayar.kancaVar()) secim(R.string.sarj, R.string.sarj_soz, new CharSequence[]{getString(R.string.kapali), getString(R.string.sarj_watt), getString(R.string.sarj_isi)},
                Math.min(2, Math.max(0, Settings.Global.getInt(r, Anahtar.SARJ, 0))), i -> Ayar.dene(this, c -> Settings.Global.putInt(c, Anahtar.SARJ, i)));
    }

    /** Üç ölçek aynı ve listede ise sırası, değilse -1 (özel). */
    private static int hiz(ContentResolver r) {
        float h = Settings.Global.getFloat(r, Ayar.ANIMASYON[0], 1f);
        for (String a : Ayar.ANIMASYON) if (Settings.Global.getFloat(r, a, 1f) != h) return -1;
        for (int i = 0; i < HIZ.length; i++) if (HIZ[i] == h) return i;
        return -1;
    }
}
