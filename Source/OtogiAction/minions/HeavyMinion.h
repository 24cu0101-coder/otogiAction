#pragma once

#include "CoreMinimal.h"
#include "MinionsCharacter.h"
#include "HeavyMinion.generated.h"

class AHeavyRockActor;
class UStaticMeshComponent;

UCLASS()
class OTOGIACTION_API AHeavyMinion : public AMinionsCharacter
{
    GENERATED_BODY()

public:
    AHeavyMinion();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // ハンマーメッシュ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HeavyMinion")
    UStaticMeshComponent* HammerMesh;

    // 移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion")
    float HeavyMoveSpeed = 250.0f;

    // Normal攻撃の判定半径
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion")
    float NormalAttackRadius = 250.0f;

    // Strong攻撃の岩の数
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Strong")
    int32 StrongRockCount = 5;

    // 岩の出現間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Strong")
    float StrongRockInterval = 0.25f;

    // 岩のBlueprintクラス
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Strong")
    TSubclassOf<AHeavyRockActor> HeavyRockClass;

    // 岩を生成する関数
    UFUNCTION(BlueprintCallable, Category = "HeavyMinion|Strong")
    void SpawnHeavyRocks();

    // 強攻撃でプレイヤーに命中したか
    bool TryRegisterStrongAttackHit();

private:
    bool bStrongAttackHitPlayer = false;
};