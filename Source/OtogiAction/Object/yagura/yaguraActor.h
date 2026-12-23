#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "yaguraActor.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class OTOGIACTION_API AyaguraActor : public AActor
{
    GENERATED_BODY()

public:
    AyaguraActor();

protected:
    virtual void BeginPlay() override;

public:

    // 矢倉のメッシュ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> TowerMesh;

    // ダメージ判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UBoxComponent> DamageCollision;

    // 最大耐久値
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
    float MaxHP = 300.0f;

    // 現在の耐久値
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tower")
    float CurrentHP = 300.0f;

    // 5秒後に矢倉を削除
    UPROPERTY(EditAnywhere, Category = "Tower")
    float DestroyDelay = 5.0f;

    // 破壊済みか
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tower")
    bool bIsDestroyed = false;

    // ダメージ処理
    UFUNCTION(BlueprintCallable, Category = "Tower")
    void TakeTowerDamage(float Damage);

    // 破壊処理
    UFUNCTION(BlueprintCallable, Category = "Tower")
    void DestroyTower();
};