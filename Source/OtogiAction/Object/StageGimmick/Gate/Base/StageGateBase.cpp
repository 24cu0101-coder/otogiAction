//担当：飯島
//ステージゲート共通基底クラス

#include "StageGateBase.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"

// コンストラクタ
AStageGateBase::AStageGateBase()
{
    PrimaryActorTick.bCanEverTick = false;

    // PhaseManagerから制御するため自動発動しない
    bAutoActivate = false;

    // ルート
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

    SetRootComponent(SceneRoot);

    // 通行制限用Box
    BlockingBox = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockingBox"));

    BlockingBox->SetupAttachment(SceneRoot);

    BlockingBox->SetBoxExtent(FVector(50.0f, 200.0f, 200.0f));

    BlockingBox->SetCollisionObjectType(ECC_WorldDynamic);

    // 基本的にキャラクターだけを遮断する
    BlockingBox->SetCollisionResponseToAllChannels(ECR_Ignore);

    BlockingBox->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);

    BlockingBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    BlockingBox->SetGenerateOverlapEvents(false);

    BlockingBox->SetCanEverAffectNavigation(false);
}

// ゲーム開始時
void AStageGateBase::BeginPlay()
{
    // 基底クラスの自動発動より先に初期化
    ApplyInitialState();

    Super::BeginPlay();
}

// エディター上での設定反映
void AStageGateBase::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    ApplyInitialState();
}

// 初期状態の適用
void AStageGateBase::ApplyInitialState()
{
    // 初期状態を設定
    CurrentState = bStartClosed ? EStageGateState::Closed : EStageGateState::Opened;

    // 継承先の見た目・動作を初期化
    OnGateReset(bStartClosed);

    // 通行制限を反映
    SetGateBlocking(bStartClosed);
}

// ゲートを開ける
void AStageGateBase::OpenGate()
{
    // 既に開いている場合
    if (CurrentState == EStageGateState::Opened || CurrentState == EStageGateState::Opening)
    {
        return;
    }

    // 開放中へ変更
    CurrentState = EStageGateState::Opening;

    // 継承先の開放処理
    OnOpeningStart();
}

// ゲートを閉める
void AStageGateBase::CloseGate()
{
    // 既に閉まっている場合
    if (CurrentState == EStageGateState::Closed || CurrentState == EStageGateState::Closing)
    {
        return;
    }

    // 閉鎖中へ変更
    CurrentState = EStageGateState::Closing;

    // 通行を制限
    SetGateBlocking(true);

    // 継承先の閉鎖処理
    OnClosingStart();
}

// 開放完了
void AStageGateBase::FinishOpening()
{
    if (CurrentState != EStageGateState::Opening)
        return;

    // 開放済みへ変更
    CurrentState = EStageGateState::Opened;

    // 通行制限を解除
    SetGateBlocking(false);

    // 開放完了通知
    OnGateOpened.Broadcast();
}

// 閉鎖完了
void AStageGateBase::FinishClosing()
{
    if (CurrentState != EStageGateState::Closing)
        return;

    // 閉鎖済みへ変更
    CurrentState = EStageGateState::Closed;

    // 通行制限を有効化
    SetGateBlocking(true);

    // 閉鎖完了通知
    OnGateClosed.Broadcast();
}

// 開放開始処理
void AStageGateBase::OnOpeningStart()
{
    FinishOpening();
}

// 閉鎖開始処理
void AStageGateBase::OnClosingStart()
{
    FinishClosing();
}

// ゲート固有の初期状態設定
void AStageGateBase::OnGateReset(bool bClosed)
{
}

// 通行制限の切り替え
void AStageGateBase::SetGateBlocking(bool bBlocked)
{
    if (!IsValid(BlockingBox)) return;

    const bool bEnableCollision = bUseBlockingBox && bBlocked;

    BlockingBox->SetCollisionEnabled(bEnableCollision ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}

// ギミック発動
void AStageGateBase::OnActivate()
{
    Super::OnActivate();

    CloseGate();
}

// ギミック停止
void AStageGateBase::OnDeactivate()
{
    Super::OnDeactivate();

    OpenGate();
}

// ギミックリセット
void AStageGateBase::OnReset()
{
    Super::OnReset();

    ApplyInitialState();
}