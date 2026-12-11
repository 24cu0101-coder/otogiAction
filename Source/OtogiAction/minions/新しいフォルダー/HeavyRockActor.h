#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "HeavyRockActor.generated.h"

class UStaticMeshComponent;
class USphereCollisionComponent;

UCLASS()
class OTOGIACTION_API AHeavyRockActor : public AActor
{
    GENERATED_BODY()

public:
    AHeavyRockActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // 岩のメッシュ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rock")
    UStaticMeshComponent* RockMesh;

    // 岩が出現するときの土煙エフェクト
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock|Effect")
    UNiagaraSystem* DustEffect;

    // 攻撃判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rock")
    USphereCollisionComponent* SphereCollision;

    // ダメージ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float Damage = 30.0f;

    // 攻撃範囲
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float AttackRadius = 150.0f;

    // スタン値
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float StunPoint = 10.0f;

    // 地面から出てくる高さ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float RiseHeight = 120.0f;

    // 飛び出す時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float RiseDuration = 0.3f;

    // 出現後に残る時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rock")
    float LifeTime = 2.5f;

private:
    FVector TargetLocation;

    float ElapsedTime = 0.0f;

    bool bHasAttacked = false;

    void ExecuteRockAttack();
};