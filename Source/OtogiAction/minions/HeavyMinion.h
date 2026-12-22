#pragma once

#include "CoreMinimal.h"
#include "MinionsCharacter.h"
#include "HeavyMinion.generated.h"

class AHeavyRockActor;
class UStaticMeshComponent;
class UDecalComponent;
class UMaterialInterface;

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

    // 十字状に岩を生成する通常攻撃
    UFUNCTION(BlueprintCallable, Category = "HeavyMinion|Normal")
    void SpawnCrossHeavyRocks();

    // 十字攻撃の予兆を表示
    UFUNCTION(BlueprintCallable, Category = "HeavyMinion|Normal")
    void ShowCrossHeavyRockWarnings();

    // 十字攻撃の岩の出現間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Normal")
    float CrossRockSpawnInterval = 0.25f;

    // 強攻撃でプレイヤーに命中したか
    bool TryRegisterStrongAttackHit();

    // 岩の出現位置に攻撃予兆を表示
    UFUNCTION(BlueprintCallable, Category = "HeavyMinion|Warning")
    void ShowHeavyRockWarnings();

    // 攻撃予兆をすべて削除
    UFUNCTION(BlueprintCallable, Category = "HeavyMinion|Warning")
    void ClearHeavyRockWarnings();

    // 予兆に使用するマテリアル
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Warning")
    TObjectPtr<UMaterialInterface> HeavyRockWarningMaterial;

    // 予兆の大きさ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Warning")
    FVector HeavyRockWarningDecalSize = FVector(100.0f, 180.0f, 180.0f);

    // 地面からの高さ調整
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeavyMinion|Warning")
    float HeavyRockWarningGroundOffset = 5.0f;

    // 表示中の予兆
    UPROPERTY(Transient)
    TArray<TObjectPtr<UDecalComponent>> HeavyRockWarningDecals;

    // 攻撃予兆を消すためのタイマー
    FTimerHandle HeavyRockWarningTimerHandle;

private:
    bool bStrongAttackHitPlayer = false;
};