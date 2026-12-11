
#pragma once

#include "CoreMinimal.h"
#include "MinionsCharacter.h"
#include "tackleMinion.generated.h"

UENUM(BlueprintType)
enum class ETackleState : uint8
{
    Idle,
    Charging,
    Tackling,
    Resting
};

UCLASS()
class OTOGIACTION_API AtackleMinion : public AMinionsCharacter
{
    GENERATED_BODY()

public:

    AtackleMinion();

protected:

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

    // 現在の状態
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tackle", meta = (AllowPrivateAccess = "true"))
    ETackleState TackleState = ETackleState::Idle;

    // チャージ時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
    float ChargeDuration = 2.0f;

    // 突進速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
    float TackleSpeed = 1500.0f;

    // 突進距離
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
    float TackleDistance = 1200.0f;

    // 休憩時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
    float RestDuration = 3.0f;

    // チャージモーション
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle|Animation")
    UAnimMontage* ChargeMontage;

    // 突進モーション
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle|Animation")
    UAnimMontage* TackleMontage;

    // 休憩モーション
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle|Animation")
    UAnimMontage* RestMontage;

    // Playerの位置
    FVector TargetLocation;

    // 突進開始位置
    FVector StartLocation;

    // 状態経過時間
    float StateTimer = 0.0f;

    // 各状態の処理
    void StartCharging();
    void StartTackle();
    void StartResting();

    //旋回方向を戻す
    bool bPreviousUseControllerRotationYaw = false;
    bool bPreviousOrientRotationToMovement = false;
    bool bPreviousUseControllerDesiredRotation = false;

    // 今回の突進ですでに攻撃が当たったか
    bool bHasHitPlayerDuringTackle = false;

    virtual float ModifyIncomingDamage(float Damage) const override;

};
