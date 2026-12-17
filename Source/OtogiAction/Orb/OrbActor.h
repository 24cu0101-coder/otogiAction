#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "OrbActor.generated.h"

class UStaticMeshComponent;
class UOrbSpawnComponent;

UCLASS()
class OTOGIACTION_API AOrbActor : public AActor
{
    GENERATED_BODY()

public:
    AOrbActor();

    void SetOwnerEnemy(AActor* Enemy);

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    void StartAbsorb(AActor* Target);

    void SetSpawnComponent(UOrbSpawnComponent* InComponent);

    void SetEmergenceTarget(FVector TargetLocation);

private:
    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MeshComponent;

    UPROPERTY()
    AActor* OwnerEnemy = nullptr;

    UPROPERTY()
    UOrbSpawnComponent* SpawnComponent;


    UPROPERTY(VisibleAnywhere, Category = "Effect")
    TObjectPtr<UNiagaraComponent> OrbEffect;

    UPROPERTY(EditAnywhere, Category = "Effect")
    TObjectPtr<UNiagaraSystem> OrbEffectAsset;
private:
    FVector StartLocation;
    float FloatTime = 0.f;

    UPROPERTY(EditAnywhere, Category = "Orb")
    float FloatHeight = 30.f;

    UPROPERTY(EditAnywhere, Category = "Orb")
    float FloatSpeed = 2.f;

    // 自動九州の距離
    UPROPERTY(EditAnywhere, Category = "Orb")
    float AbsorbRange = 300.f;

    // 吸われているか
    bool bIsAbsorbing = false;

    // 向かう相手
    UPROPERTY()
    AActor* TargetActor = nullptr;

    UPROPERTY()
    float OrbDamage = 0.f;

    //飛び出し中かどうか
    bool bIsEmerging = false;

    //飛び出し先の座標
    FVector EmergenceTarget;

    //飛び出す速度
    UPROPERTY(EditAnywhere, Category = "Orb")
    float EmergenceSpeed = 800.f;

public:

    void SetOrbDamage(float InDamage);

    // Orb取得時のSkillGauge上昇量
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orb")
    float SkillGaugeAmount = 20.f;

};