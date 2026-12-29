package io.on9;

import java.util.Collections;
import java.util.Map;

/** Anahtarların değişmez anlık görüntüsü. Yenisi arka planda kurulur, tek atamayla yayınlanır; okuyan taraf yarım değer görmez. */
final class Durum {
    static final int ILK_UYGULAMA = 10000, KULLANICI_ARALIGI = 100000;
    static final Durum KAPALI = new Durum(false, false, false, false, false, false, false, -1, new int[0], Collections.<String, Integer>emptyMap(), new int[0], null);
    /** MODEL, DEVICE, PRODUCT; sıra ON9 Ayarları'ndaki seçimle aynı: S23 Ultra, S24 Ultra, S25 Ultra */
    static final String[][] TELEFON = {{"SM-S918B", "dm3q", "dm3qxxx"}, {"SM-S928B", "e3q", "e3qxxx"}, {"SM-S938B", "pa3q", "pa3qxxx"}};
    static volatile Durum simdi = KAPALI;

    final boolean guvenliEkran, goruntuSessiz, surumDusurme, eskiSdk, asksKapali, gelistiriciGizle, gizleme;
    final int arayuzAppId;
    /** sıralı appId dizisi: gizlenenleri göremeyecek uygulamalar */
    final int[] goremeyen;
    /** gizlenen paket -> appId (kurulu değilse -1) */
    final Map<String, Integer> gizlenen;
    /** sıralı appId dizisi: başka telefon modeli görecek oyunlar */
    final int[] oyunlar;
    final String[] telefon;

    Durum(boolean guvenliEkran, boolean goruntuSessiz, boolean surumDusurme, boolean eskiSdk, boolean asksKapali, boolean gelistiriciGizle,
          boolean gizleme, int arayuzAppId, int[] goremeyen, Map<String, Integer> gizlenen, int[] oyunlar, String[] telefon) {
        this.guvenliEkran = guvenliEkran; this.goruntuSessiz = goruntuSessiz; this.surumDusurme = surumDusurme; this.eskiSdk = eskiSdk;
        this.asksKapali = asksKapali; this.gelistiriciGizle = gelistiriciGizle; this.gizleme = gizleme;
        this.arayuzAppId = arayuzAppId; this.goremeyen = goremeyen; this.gizlenen = gizlenen; this.oyunlar = oyunlar; this.telefon = telefon;
    }

    static int appId(int uid) { return uid % KULLANICI_ARALIGI; }

    boolean ayni(Durum o) {
        return gizleme == o.gizleme && java.util.Arrays.equals(goremeyen, o.goremeyen) && gizlenen.equals(o.gizlenen);
    }
}
