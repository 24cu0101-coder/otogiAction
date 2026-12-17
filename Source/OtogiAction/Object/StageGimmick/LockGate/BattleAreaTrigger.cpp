//担当：飯島
//戦闘エリアの侵入検知・門の管理

#include "BattleAreaTrigger.h"
#include "LockGateGimmick.h"
#include "Components/BoxComponent.h"
#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"

//コンストラクタ
ABattleAreaTrigger::ABattleAreaTrigger()
{
    PrimaryActorTick.bCanEverTick = false;

    // 侵入検知範囲
    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));

    SetRootComponent(TriggerBox);

    TriggerBox->SetBoxExtent(FVector(200.0f, 300.0f, 200.0f));

    // コリジョン設定
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);

    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn,ECR_Overlap);

    TriggerBox->SetGenerateOverlapEvents(true);
}

void ABattleAreaTrigger::StartBattle()
{
    if (CurrentState != EBattleAreaState::Waiting)return;

    // 閉鎖待ち状態へ変更
    CurrentState = EBattleAreaState::ClosingGates;

    // トリガーの再発動を防止
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // プレイヤー侵入通知
    OnBattleAreaEntered.Broadcast();

    // 入口の門を閉める
    for (ALockGateGimmick* Gate : EntranceGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->CloseGate();
    }

    // 出口の門も閉鎖状態にする
    for (ALockGateGimmick* Gate : ExitGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->CloseGate();
    }

    // 既に全て閉まっている場合も考慮
    CheckBattleStart();
}

void ABattleAreaTrigger::FinishBattle()
{
    // 戦闘中でなければ処理しない
    if (CurrentState != EBattleAreaState::InBattle)
        return;

    // クリア状態へ変更
    CurrentState = EBattleAreaState::Cleared;

    // 出口側の門を開ける
    for (ALockGateGimmick* Gate : ExitGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->OpenGate();
    }
}

void ABattleAreaTrigger::ResetBattleArea()
{
    // 門の通知による戦闘開始を防止
    CurrentState = EBattleAreaState::Waiting;

    // 一時的に侵入検知を無効化
    TriggerBox->SetCollisionEnabled(
        ECollisionEnabled::NoCollision);

    // 入口の門を初期状態に戻す
    for (ALockGateGimmick* Gate : EntranceGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->ResetGimmick();
    }

    // 出口の門を初期状態に戻す
    for (ALockGateGimmick* Gate : ExitGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->ResetGimmick();
    }

    // 侵入検知を再有効化
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

// Called when the game starts or when spawned
void ABattleAreaTrigger::BeginPlay()
{
    Super::BeginPlay();

    // 侵入検知デリゲート登録
    TriggerBox->OnComponentBeginOverlap.AddUniqueDynamic(this,&ABattleAreaTrigger::OnTriggerBeginOverlap);

    // 門のデリゲート登録
    BindGateDelegates();
	
}

void ABattleAreaTrigger::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // 侵入待ち状態でなければ処理しない
    if (CurrentState != EBattleAreaState::Waiting)return;

    // プレイヤー以外は除外
    if (!IsValid(OtherActor)) return;

    if (!OtherActor->IsA<APlayerCharacter>())
        return;

    // 戦闘開始処理
    StartBattle();
}

void ABattleAreaTrigger::OnGateClosed()
{
    CheckBattleStart();
}

bool ABattleAreaTrigger::AreAllGatesClosed() const
{
    // 入口側の確認
    for (ALockGateGimmick* Gate : EntranceGates)
    {
        if (!IsValid(Gate)) return false;

        if (!Gate->IsGateClosed())
            return false;
    }

    // 出口側の確認
    for (ALockGateGimmick* Gate : ExitGates)
    {
        if (!IsValid(Gate)) return false;

        if (!Gate->IsGateClosed())
            return false;
    }

    return true;
}

void ABattleAreaTrigger::CheckBattleStart()
{
    // 閉鎖待ち状態でなければ処理しない
    if (CurrentState != EBattleAreaState::ClosingGates)
        return;

    // 全ての門が閉まるまで待機
    if (!AreAllGatesClosed())
        return;

    // 戦闘中へ変更
    CurrentState = EBattleAreaState::InBattle;

    // 戦闘開始通知
    OnBattleAreaStarted.Broadcast();

    UE_LOG(LogTemp, Log,TEXT("BattleArea : Battle Start"));
}

// 門のデリゲート登録
void ABattleAreaTrigger::BindGateDelegates()
{
    // 入口側の門
    for (ALockGateGimmick* Gate : EntranceGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->OnGateClosed.AddUniqueDynamic(this,&ABattleAreaTrigger::OnGateClosed);
    }

    // 出口側の門
    for (ALockGateGimmick* Gate : ExitGates)
    {
        if (!IsValid(Gate)) continue;

        Gate->OnGateClosed.AddUniqueDynamic(this,&ABattleAreaTrigger::OnGateClosed);
    }
}
