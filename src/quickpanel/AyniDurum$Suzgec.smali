.class public final Lio/on9/panel/AyniDurum$Suzgec;
.super Ljava/lang/Object;
.source "AyniDurum"
.implements Lkotlinx/coroutines/flow/FlowCollector;

.field public final sahip:Lio/on9/panel/AyniDurum;
.field public final hedef:Lkotlinx/coroutines/flow/FlowCollector;

.method public constructor <init>(Lio/on9/panel/AyniDurum;Lkotlinx/coroutines/flow/FlowCollector;)V
    .locals 0
    invoke-direct {p0}, Ljava/lang/Object;-><init>()V
    iput-object p1, p0, Lio/on9/panel/AyniDurum$Suzgec;->sahip:Lio/on9/panel/AyniDurum;
    iput-object p2, p0, Lio/on9/panel/AyniDurum$Suzgec;->hedef:Lkotlinx/coroutines/flow/FlowCollector;
    return-void
.end method

.method public final emit(Ljava/lang/Object;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    .locals 5
    move-object v0, p1
    check-cast v0, Lcom/android/systemui/plugins/qs/QSTile$State;
    iget-object v1, p0, Lio/on9/panel/AyniDurum$Suzgec;->sahip:Lio/on9/panel/AyniDurum;
    iget-object v1, v1, Lio/on9/panel/AyniDurum;->son:Lcom/android/systemui/plugins/qs/QSTile$State;
    invoke-virtual {v0}, Ljava/lang/Object;->getClass()Ljava/lang/Class;
    move-result-object v2
    invoke-virtual {v1}, Ljava/lang/Object;->getClass()Ljava/lang/Class;
    move-result-object v3
    if-ne v2, v3, :baska
    # copyTo'nun karsilastirmadigi uc alan
    const/4 v2, 0x0
    iget-object v3, v0, Lcom/android/systemui/plugins/qs/QSTile$State;->nextIcon:Lcom/android/systemui/plugins/qs/QSTile$Icon;
    iget-object v4, v1, Lcom/android/systemui/plugins/qs/QSTile$State;->nextIcon:Lcom/android/systemui/plugins/qs/QSTile$Icon;
    invoke-static {v3, v4}, Ljava/util/Objects;->equals(Ljava/lang/Object;Ljava/lang/Object;)Z
    move-result v3
    if-eqz v3, :yaz
    iget-object v3, v0, Lcom/android/systemui/plugins/qs/QSTile$State;->tileClassName:Ljava/lang/String;
    iget-object v4, v1, Lcom/android/systemui/plugins/qs/QSTile$State;->tileClassName:Ljava/lang/String;
    invoke-static {v3, v4}, Ljava/util/Objects;->equals(Ljava/lang/Object;Ljava/lang/Object;)Z
    move-result v3
    if-eqz v3, :yaz
    iget-boolean v3, v0, Lcom/android/systemui/plugins/qs/QSTile$State;->isCustomTile:Z
    iget-boolean v4, v1, Lcom/android/systemui/plugins/qs/QSTile$State;->isCustomTile:Z
    if-ne v3, v4, :yaz
    const/4 v2, 0x1
    :yaz
    invoke-virtual {v0, v1}, Lcom/android/systemui/plugins/qs/QSTile$State;->copyTo(Lcom/android/systemui/plugins/qs/QSTile$State;)Z
    move-result v3
    if-nez v3, :gonder
    if-eqz v2, :gonder
    sget-object p0, Lkotlin/Unit;->INSTANCE:Lkotlin/Unit;
    return-object p0
    :baska
    invoke-virtual {v0}, Lcom/android/systemui/plugins/qs/QSTile$State;->copy()Lcom/android/systemui/plugins/qs/QSTile$State;
    move-result-object v1
    iget-object v2, p0, Lio/on9/panel/AyniDurum$Suzgec;->sahip:Lio/on9/panel/AyniDurum;
    iput-object v1, v2, Lio/on9/panel/AyniDurum;->son:Lcom/android/systemui/plugins/qs/QSTile$State;
    :gonder
    iget-object p0, p0, Lio/on9/panel/AyniDurum$Suzgec;->hedef:Lkotlinx/coroutines/flow/FlowCollector;
    invoke-interface {p0, p1, p2}, Lkotlinx/coroutines/flow/FlowCollector;->emit(Ljava/lang/Object;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    move-result-object p0
    return-object p0
.end method
