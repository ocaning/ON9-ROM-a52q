# Guneste 255 ustu arka isik: A52'nin isik servisi bunu yalniz Samsung uzantisindan alir. true = uzantiya gonderildi, false = Samsung'un duz yolu surer.
# Isigin turune bakilmaz; 255 ustu her deger uzantiya gider. Uzanti yoksa parlaklik degeri (4096 alti) tam parlaga cekilir: ham deger duz yolda kararma olurdu.
# Uzantinin setLightState'i A52'de uc deger okur: isik no, durum, parlaklik. Android 17'nin hazir cagrisi ucuncuye hep -1 yazar, bu yuzden cagriyi burada kuruyoruz.
.class public final Lio/on9/isik/Gunes;
.super Ljava/lang/Object;
.source "Gunes"

.field private static final uzanti:Lcom/android/server/lights/LightsService$VintfHalCache;

.method static constructor <clinit>()V
    .locals 2
    new-instance v0, Lcom/android/server/lights/LightsService$VintfHalCache;
    const/4 v1, 0x1
    invoke-direct {v0, v1}, Lcom/android/server/lights/LightsService$VintfHalCache;-><init>(I)V
    sput-object v0, Lio/on9/isik/Gunes;->uzanti:Lcom/android/server/lights/LightsService$VintfHalCache;
    return-void
.end method

.method public static gonder(Landroid/hardware/light/HwLight;Landroid/hardware/light/HwLightState;I)Z
    .locals 3
    const/4 v0, 0x0
    shr-int/lit8 v1, p2, 0x8
    if-lez v1, :duz
    sget-object v2, Lio/on9/isik/Gunes;->uzanti:Lcom/android/server/lights/LightsService$VintfHalCache;
    invoke-virtual {v2}, Lcom/android/server/lights/LightsService$VintfHalCache;->get()Ljava/lang/Object;
    move-result-object v2
    instance-of v1, v2, Lvendor/samsung/hardware/light/ISehLights;
    if-nez v1, :var
    shr-int/lit8 v1, p2, 0xc
    if-nez v1, :duz
    not-int v1, v0
    iput v1, p1, Landroid/hardware/light/HwLightState;->color:I
    :duz
    return v0
    :var
    check-cast v2, Landroid/os/IInterface;
    invoke-interface {v2}, Landroid/os/IInterface;->asBinder()Landroid/os/IBinder;
    move-result-object v2
    iget v1, p0, Landroid/hardware/light/HwLight;->id:I
    invoke-static {v2, v1, p1, p2}, Lio/on9/isik/Gunes;->yolla(Landroid/os/IBinder;ILandroid/hardware/light/HwLightState;I)V
    const/4 v0, 0x1
    return v0
.end method

.method private static yolla(Landroid/os/IBinder;ILandroid/hardware/light/HwLightState;I)V
    .locals 4
    const/4 v3, 0x0
    invoke-static {}, Landroid/os/Parcel;->obtain()Landroid/os/Parcel;
    move-result-object v1
    invoke-static {p0}, Landroid/os/Parcel;->obtain(Landroid/os/IBinder;)Landroid/os/Parcel;
    move-result-object v0
    :bas
    sget-object v2, Lvendor/samsung/hardware/light/ISehLights;->DESCRIPTOR:Ljava/lang/String;
    invoke-virtual {v0, v2}, Landroid/os/Parcel;->writeInterfaceToken(Ljava/lang/String;)V
    invoke-virtual {v0, p1}, Landroid/os/Parcel;->writeInt(I)V
    invoke-virtual {v0, p2, v3}, Landroid/os/Parcel;->writeTypedObject(Landroid/os/Parcelable;I)V
    invoke-virtual {v0, p3}, Landroid/os/Parcel;->writeInt(I)V
    const/4 v2, 0x1
    invoke-interface {p0, v2, v0, v1, v3}, Landroid/os/IBinder;->transact(ILandroid/os/Parcel;Landroid/os/Parcel;I)Z
    move-result v2
    if-eqz v2, :yok
    invoke-virtual {v1}, Landroid/os/Parcel;->readException()V
    :son
    .catchall {:bas .. :son} :hata
    invoke-virtual {v0}, Landroid/os/Parcel;->recycle()V
    invoke-virtual {v1}, Landroid/os/Parcel;->recycle()V
    return-void
    :yok
    new-instance v3, Landroid/os/RemoteException;
    const-string v2, "isik uzantisi cagriyi tanimadi"
    invoke-direct {v3, v2}, Landroid/os/RemoteException;-><init>(Ljava/lang/String;)V
    goto :birak
    :hata
    move-exception v3
    :birak
    invoke-virtual {v0}, Landroid/os/Parcel;->recycle()V
    invoke-virtual {v1}, Landroid/os/Parcel;->recycle()V
    throw v3
.end method
