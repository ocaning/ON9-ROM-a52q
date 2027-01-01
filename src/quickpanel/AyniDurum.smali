.class public final Lio/on9/panel/AyniDurum;
.super Ljava/lang/Object;
.source "AyniDurum"
.implements Lkotlinx/coroutines/flow/Flow;

# Hizli panel dugmesinin durum akisini sarar; son'daki ozel kopya ekrana verilmez
.field public final akis:Lkotlinx/coroutines/flow/Flow;
.field public son:Lcom/android/systemui/plugins/qs/QSTile$State;

.method public constructor <init>(Lkotlinx/coroutines/flow/Flow;Lcom/android/systemui/plugins/qs/QSTile$State;)V
    .locals 0
    invoke-direct {p0}, Ljava/lang/Object;-><init>()V
    iput-object p1, p0, Lio/on9/panel/AyniDurum;->akis:Lkotlinx/coroutines/flow/Flow;
    invoke-virtual {p2}, Lcom/android/systemui/plugins/qs/QSTile$State;->copy()Lcom/android/systemui/plugins/qs/QSTile$State;
    move-result-object p1
    iput-object p1, p0, Lio/on9/panel/AyniDurum;->son:Lcom/android/systemui/plugins/qs/QSTile$State;
    return-void
.end method

.method public final collect(Lkotlinx/coroutines/flow/FlowCollector;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    .locals 1
    new-instance v0, Lio/on9/panel/AyniDurum$Suzgec;
    invoke-direct {v0, p0, p1}, Lio/on9/panel/AyniDurum$Suzgec;-><init>(Lio/on9/panel/AyniDurum;Lkotlinx/coroutines/flow/FlowCollector;)V
    iget-object p0, p0, Lio/on9/panel/AyniDurum;->akis:Lkotlinx/coroutines/flow/Flow;
    invoke-interface {p0, v0, p2}, Lkotlinx/coroutines/flow/Flow;->collect(Lkotlinx/coroutines/flow/FlowCollector;Lkotlin/coroutines/Continuation;)Ljava/lang/Object;
    move-result-object p0
    return-object p0
.end method
