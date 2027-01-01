package io.on9;

/** ON9'un Settings.Global anahtarları. Yazmak WRITE_SECURE_SETTINGS ister; okumayı da {@link Kanca#ayarIzni} aynı izne bağlar. */
public final class Anahtar {
    private Anahtar() {}
    public static final String ON_EK = "on9_";

    public static final String GUVENLI_EKRAN = "on9_guvenli_ekran_goruntusu";
    public static final String GORUNTU_SESSIZ = "on9_goruntu_bildirme";
    public static final String SURUM_DUSURME = "on9_surum_dusurme";
    public static final String ESKI_SDK = "on9_eski_sdk";
    public static final String ASKS = "on9_asks_kapali";
    public static final String GELISTIRICI_GIZLE = "on9_gelistirici_gizle";
    public static final String BILDIRIM_ONCELIK = "on9_bildirim_oncelik";

    /** kilit ekranındaki şarj yazısı: 0 = stok, 1 = watt, 2 = watt ve pil sıcaklığı */
    public static final String SARJ = "on9_sarj_gostergesi";

    /** 1 = hızlı panel ve pencereler canlı bulanıklık kullanır (stok S23); 0 = tek görüntü alınıp o bulanıklaştırılır */
    public static final String CANLI_BULANIK = "on9_canli_bulanik";

    /** ana ekranın açma ve kapama animasyonu: {@link Kanca#ANIM} sırası; hiç yazılmadıysa floating_feature.xml'deki değer (LowEnd) sürer */
    public static final String ANA_EKRAN_ANIM = "on9_ana_ekran_anim";

    public static final String GIZLEME = "on9_gizleme";
    /** açıkken çekirdekteki on9_cloak /data/adb ağacını root olmayan uygulama süreçlerine göstermez; yeniden başlatmada uygulanır */
    public static final String KOK_GIZLE = "on9_kok_gizle";
    /** virgülle ayrılmış paket adları */
    public static final String GIZLENEN = "on9_gizlenen";

    /** seçili oyunlara verilecek telefon modeli: 0 = kapalı, 1.. = {@link Durum#TELEFON} sırası */
    public static final String OYUN_KIMLIGI = "on9_oyun_kimligi";
    public static final String OYUNLAR = "on9_oyunlar";

    static final String[] SISTEM = {GUVENLI_EKRAN, GORUNTU_SESSIZ, SURUM_DUSURME, ESKI_SDK, ASKS, GELISTIRICI_GIZLE, GIZLEME, GIZLENEN, OYUN_KIMLIGI, OYUNLAR};
}
