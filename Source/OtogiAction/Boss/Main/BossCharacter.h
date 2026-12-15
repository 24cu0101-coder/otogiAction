// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "../Component/Move/BossChaseComponent.h"
#include "../Component/Move/BossStrafeComponent.h"
#include "OtogiAction/Orb/OrbSpawnComponent.h"

#include "BossCharacter.generated.h"

class UBossHPWidget;

UCLASS()
class OTOGIACTION_API ABossCharacter : public ACharacter
{
    GENERATED_BODY()

public:

    // Sets default values for this character's properties
    ABossCharacter();

    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // Called to bind functionality to input
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // HP取得
    float GetCurrentHP() const { return CurrentHP; }
    float GetMaxHP() const { return MaxHP; }

    //トリガーから呼び出して、ボス戦を開始する
    UFUNCTION(BlueprintCallable, Category = "Boss|AI")
    void StartBossBattle();

protected:

    // Called when the game starts or when spawned
    virtual void BeginPlay() override;


    // TakeDamage をオーバーライド
    virtual float TakeDamage(
        float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        class AController* EventInstigator,
        AActor* DamageCauser
    ) override;

    //死亡時の処理
    void Die();

    // モンタージュ再生終了時のコールバック
    UFUNCTION()
    void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);

    //オーブ生成関数
    void SetCanSpawnOrb(bool bEnable);

protected:
    //追跡処理のコンポーネント
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBossChaseComponent> ChaseComponent;

    //見合う処理のコンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    TObjectPtr<UBossStrafeComponent> StrafeComponent;

    //最大HP
    UPROPERTY(EditAnywhere, Category = "Boss|Status")
    float MaxHP;

    //現在HP
    UPROPERTY(EditAnywhere, Category = "Boss|Status")
    float CurrentHP;

    //Tag
    UPROPERTY(EditAnywhere, Category = "Boss|Status")
    FName BossTag = "Enemy";

    //死亡時モンタージュ
    UPROPERTY(EditAnywhere, Category = "Boss|Status")
    TObjectPtr<UAnimMontage> DeathMontage;

    //Orb関連
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UOrbSpawnComponent* OrbSpawnComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orb")
    bool bCanSpawnOrb = false;

    //SpecialAbility
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    bool bKintaroOnlyEnemy = false;

    // Boss HP Widget
    UPROPERTY(EditDefaultsOnly, Category = "Boss UI")
    TSubclassOf<UBossHPWidget> BossHPWidgetClass;

    UPROPERTY()
    TObjectPtr<UBossHPWidget> BossHPWidget;

    //ボスAIが起動される距離
    UPROPERTY(EditAnywhere, Category = "Boss|AI")
    float ActivationAIDistance = 1500.0f;

private:
    //しんでいるかどうか
    bool bIsDead = false;

    //AI起動済みフラグ
    bool bIsAIActivated = false;

    //デバッグログ用の経過時間カウンター
    float DebugLogTimer = 0.0f;
};