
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

    // 現在の行動状態
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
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

    // 背後から受けるダメージ倍率
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tackle")
    float BackDamageMultiplier = 3.0f;

    // 突進開始時のPlayer座標
    FVector TargetLocation;

    // 突進開始位置
    FVector StartLocation;

    // タイマー
    float StateTimer = 0.0f;

};
