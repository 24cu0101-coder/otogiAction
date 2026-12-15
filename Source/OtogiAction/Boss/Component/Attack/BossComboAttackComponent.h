// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OtogiAction/Boss/Main/BossCharacter.h"
#include "../Base/BossBaseAttackComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BossComboAttackComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UBossComboAttackComponent : public UBossBaseAttackComponent
{
	GENERATED_BODY()

	UBossComboAttackComponent();


public:

	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void StartAttack_Implementation() override;
	virtual void EndAttack_Implementation() override;

	UFUNCTION(BlueprintCallable, Category = "BossAttack")
	void BossDirection() ;

	UFUNCTION(BlueprintCallable, Category = "BossAttack")
	void BeginBossDirection();

	UFUNCTION(BlueprintCallable, Category = "BossAttack")
	void EndBossDirection();



	// --- NotifyStateから呼ばれる関数 ---
/** ジャンプ移動の開始 */
	UFUNCTION(BlueprintCallable, Category = "Attack|Jump")
	void BeginJumpMovement(AActor* TargetActor, float Duration, float ArcHeight = 350.0f);

	/** ジャンプ移動の終了（着地） */
	UFUNCTION(BlueprintCallable, Category = "Attack|Jump")
	void EndJumpMovement();

protected:
	/** ターゲットと重ならないよう手前に着地させる距離（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Jump")
	float LandingOffsetDistance = 150.0f;

	/** モンタージュ再生速度 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Animation")
	float MontagePlayRate = 1.0f;

private:

	// 毎フレーム処理する回転むてんまる
	void UpdateBossDirection();

	bool m_rotation = false;

	bool bIsJumping = false;
	float ElapsedTime = 0.0f;
	float JumpDuration = 1.0f;
	float JumpArcHeight = 350.0f;

	FVector StartLocation = FVector::ZeroVector;
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY()
	TObjectPtr<ACharacter> CachedOwnerCharacter;

	UPROPERTY()
	UBlackboardComponent* m_blackboardComp;

	ABossCharacter* m_bossCharacter;

};
