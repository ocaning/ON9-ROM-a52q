.class public final Lio/on9/panel/AnahtarliEtki;
.super Ljava/lang/Object;
.source "AnahtarliEtki"
.implements Lkotlin/jvm/functions/Function0;

.field public blok:Lkotlin/jvm/functions/Function2;
.field public final bir:Landroidx/compose/runtime/State;
.field public final iki:Landroidx/compose/runtime/State;

.method public constructor <init>(Landroidx/compose/runtime/State;Landroidx/compose/runtime/State;)V
    .locals 0
    invoke-direct {p0}, Ljava/lang/Object;-><init>()V
    iput-object p1, p0, Lio/on9/panel/AnahtarliEtki;->bir:Landroidx/compose/runtime/State;
    iput-object p2, p0, Lio/on9/panel/AnahtarliEtki;->iki:Landroidx/compose/runtime/State;
    return-void
.end method

.method public static final launch(Landroidx/compose/runtime/Composer;Landroidx/compose/runtime/State;Lkotlin/jvm/functions/Function2;)V
    .locals 1
    const/4 v0, 0x0
    invoke-static {p1, v0, p2, p0}, Lio/on9/panel/AnahtarliEtki;->launch(Landroidx/compose/runtime/State;Landroidx/compose/runtime/State;Lkotlin/jvm/functions/Function2;Landroidx/compose/runtime/Composer;)V
    return-void
.end method

.method public static final launch(Landroidx/compose/runtime/State;Landroidx/compose/runtime/State;Lkotlin/jvm/functions/Function2;Landroidx/compose/runtime/Composer;)V
    .locals 3
    invoke-interface {p3}, Landroidx/compose/runtime/Composer;->rememberedValue()Ljava/lang/Object;
    move-result-object v0
    instance-of v1, v0, Lio/on9/panel/AnahtarliEtki;
    if-eqz v1, :yeni
    check-cast v0, Lio/on9/panel/AnahtarliEtki;
    iget-object v1, v0, Lio/on9/panel/AnahtarliEtki;->bir:Landroidx/compose/runtime/State;
    if-ne v1, p0, :yeni
    iget-object v1, v0, Lio/on9/panel/AnahtarliEtki;->iki:Landroidx/compose/runtime/State;
    if-eq v1, p1, :hazir
    :yeni
    new-instance v0, Lio/on9/panel/AnahtarliEtki;
    invoke-direct {v0, p0, p1}, Lio/on9/panel/AnahtarliEtki;-><init>(Landroidx/compose/runtime/State;Landroidx/compose/runtime/State;)V
    invoke-interface {p3, v0}, Landroidx/compose/runtime/Composer;->updateRememberedValue(Ljava/lang/Object;)V
    :hazir
    iput-object p2, v0, Lio/on9/panel/AnahtarliEtki;->blok:Lkotlin/jvm/functions/Function2;
    new-instance v2, Lio/on9/panel/AnahtarliEtki$Baslat;
    invoke-direct {v2, v0}, Lio/on9/panel/AnahtarliEtki$Baslat;-><init>(Lio/on9/panel/AnahtarliEtki;)V
    invoke-static {p3, v0, v2}, Landroidx/compose/runtime/EffectsKt;->LaunchedEffect(Landroidx/compose/runtime/Composer;Ljava/lang/Object;Lkotlin/jvm/functions/Function2;)V
    return-void
.end method

.method public final invoke()Ljava/lang/Object;
    .locals 2
    iget-object v0, p0, Lio/on9/panel/AnahtarliEtki;->bir:Landroidx/compose/runtime/State;
    invoke-interface {v0}, Landroidx/compose/runtime/State;->getValue()Ljava/lang/Object;
    move-result-object v0
    iget-object p0, p0, Lio/on9/panel/AnahtarliEtki;->iki:Landroidx/compose/runtime/State;
    if-eqz p0, :tek
    invoke-interface {p0}, Landroidx/compose/runtime/State;->getValue()Ljava/lang/Object;
    move-result-object p0
    new-instance v1, Lkotlin/Pair;
    invoke-direct {v1, v0, p0}, Lkotlin/Pair;-><init>(Ljava/lang/Object;Ljava/lang/Object;)V
    return-object v1
    :tek
    return-object v0
.end method

.method public final izle(Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    .locals 2
    invoke-static {p0}, Landroidx/compose/runtime/SnapshotStateKt;->snapshotFlow(Lkotlin/jvm/functions/Function0;)Lkotlinx/coroutines/flow/SafeFlow;
    move-result-object v0
    new-instance v1, Lio/on9/panel/AnahtarliEtki$Kos;
    invoke-direct {v1, p0}, Lio/on9/panel/AnahtarliEtki$Kos;-><init>(Lio/on9/panel/AnahtarliEtki;)V
    invoke-static {v0, v1, p1}, Lkotlinx/coroutines/flow/FlowKt;->collectLatest(Lkotlinx/coroutines/flow/Flow;Lkotlin/jvm/functions/Function2;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    move-result-object p0
    return-object p0
.end method
