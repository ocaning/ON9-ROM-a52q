.class public final Lio/on9/panel/AnahtarliEtki$Kos;
.super Ljava/lang/Object;
.source "AnahtarliEtki"
.implements Lkotlin/jvm/functions/Function2;

.field public final sahip:Lio/on9/panel/AnahtarliEtki;

.method public constructor <init>(Lio/on9/panel/AnahtarliEtki;)V
    .locals 0
    invoke-direct {p0}, Ljava/lang/Object;-><init>()V
    iput-object p1, p0, Lio/on9/panel/AnahtarliEtki$Kos;->sahip:Lio/on9/panel/AnahtarliEtki;
    return-void
.end method

.method public final invoke(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;
    .locals 0
    check-cast p2, Lkotlin/coroutines/Continuation;
    iget-object p0, p0, Lio/on9/panel/AnahtarliEtki$Kos;->sahip:Lio/on9/panel/AnahtarliEtki;
    iget-object p0, p0, Lio/on9/panel/AnahtarliEtki;->blok:Lkotlin/jvm/functions/Function2;
    invoke-static {p0, p2}, Lkotlinx/coroutines/CoroutineScopeKt;->coroutineScope(Lkotlin/jvm/functions/Function2;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    move-result-object p0
    return-object p0
.end method
