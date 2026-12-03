// Fill out your copyright notice in the Description page of Project Settings.


#include "BossChaseComponent.h"
#include "../../Main/BossAIController.h"
#include "../../Main/BossCharacter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UBossChaseComponent::UBossChaseComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UBossChaseComponent::BeginPlay()
{
	Super::BeginPlay();

    //所有者（ボス）のAIControllerを取得
    AActor* Owner = GetOwner();
    if (Owner)
    {
        //Owner自身がAPawnか確認し、そのControllerを取得
        APawn* OwnerPawn = Cast<APawn>(Owner);
        if (OwnerPawn)
        {
            CachedAIController = Cast<ABossAIController>(OwnerPawn->GetController());
        }
    }

    //ターゲット（プレイヤー）の検索・保持
    SetTargetPlayer();
}

// Called every frame
void UBossChaseComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    //AIControllerが未取得なら再取得を試みる
    if (!CachedAIController)
    {
        if (APawn* OwnerPawn = Cast<APawn>(GetOwner()))
        {
            CachedAIController = Cast<ABossAIController>(OwnerPawn->GetController());
        }
    }

    //プレイヤーが未取得なら再検索する
    if (!TargetActor)
    {
        SetTargetPlayer();
    }

    // 追跡が無効になっている間は何もしない（追加）
    if (!bIsTrackingEnable)
    {
        return;
    }

    // Tickごとの実行を避け、一定間隔で移動命令を更新する
    TimerAccumulator += DeltaTime;
    if (TimerAccumulator >= UpdateInterval)
    {
        TimerAccumulator = 0.0f;
        TrackingPlayer();
    }
}

// 追跡機能の有効化 / 無効化切り替え用
void UBossChaseComponent::SetTrackingEnabled(bool bEnable)
{
    bIsTrackingEnable = bEnable;

    // 無効化された時は追跡移動を停止させる
    if (!bIsTrackingEnable && CachedAIController)
    {
        CachedAIController->StopMovement();
    }
}

//追跡しているかのフラグを返す関数
bool UBossChaseComponent::GetChaseFlg()const
{
    return bIsTrackingEnable;
}

//発見したプレイヤーをセットする
void UBossChaseComponent::SetTargetPlayer()
{
    // 0番目のプレイヤーキャラを取得してターゲットに設定
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (PlayerPawn)
    {
        TargetActor = Cast<APlayerCharacter>(PlayerPawn);
    }
}

//追跡処理の実行
void UBossChaseComponent::TrackingPlayer()
{
    if (!CachedAIController || !TargetActor)
    {
        return;
    }

    //すでに指定距離以内にいる場合は移動を止めて追跡しない
    if (IsWithinAcceptanceRadius(AcceptanceRadius))
    {
        CachedAIController->StopMovement();
        return;
    }

    //一定距離離れていたらプレイヤーを追尾
    if (CachedAIController && TargetActor)
    {
        // AIControllerのMoveToActorを呼び出し、ナビメッシュ経由でプレイヤーを追尾
        CachedAIController->MoveToActor(
            TargetActor,
            50,
            true,   // bStopOnOverlap: ターゲットと重なった時に止まるか
            true,   // bUsePathfinding: ナビメッシュを使用した経路探索を行うか
            true,   // bCanStrafe: 移動中の旋回を許可するか
            nullptr,// FilterClass
            true    // bAllowPartialPath: 目的地への完全なパスがない場合も可能な限り近づくか
        );
    }
}

bool UBossChaseComponent::IsWithinAcceptanceRadius(float Radius) const
{
    AActor* Owner = GetOwner();
    if (!Owner || !TargetActor)
    {
        return false;
    }

    // 2点間の距離（2D平面で判定したい場合は FVector::Dist2D を使用）
    const float Distance = FVector::Dist(Owner->GetActorLocation(), TargetActor->GetActorLocation());
    return Distance <= Radius;
}

