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
	void BeginBossDirection(float Duration);

	UFUNCTION(BlueprintCallable, Category = "BossAttack")
	void EndBossDirection();



	// --- NotifyStateから呼ばれる関数 ---
/** ジャンプ移動の開始 */
	UFUNCTION(BlueprintCallable, Category = "Attack|Jump")
	void BeginJumpMovement(AActor* TargetActor, float Duration, float ArcHeight = 350.0f);

	/** ジャンプ移動の終了（着地） */
	UFUNCTION(BlueprintCallable, Category = "Attack|Jump")
	void EndJumpMovement();




	// サイドステップの開始
	UFUNCTION(BlueprintCallable, Category = "Attack|SideStep")
	void BeginSideStep();

	// サイドステップの終了
	UFUNCTION(BlueprintCallable, Category = "Attack|SideStep")
	void EndSideStep();




	// 突進の開始
	UFUNCTION(BlueprintCallable, Category = "Attack|Charge")
	void BeginCharge();

	// 突進の終了
	UFUNCTION(BlueprintCallable, Category = "Attack|Charge")
	void EndCharge();




	// サイドステップの速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|SideStep")
	float SideStepSpeed = 600.f;

	// サイドステップの速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Charge")
	float ChargeSpeed = 1000.f;


protected:
	/** ターゲットと重ならないよう手前に着地させる距離（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Jump")
	float LandingOffsetDistance = 150.0f;

	/** モンタージュ再生速度 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack|Animation")
	float MontagePlayRate = 1.0f;

private:

	// 毎フレーム処理する回転むてんまる
	void UpdateBossDirection(float DeltaTime );

	// サイドステップの処理
	void UpdateSideStep(float DeltaTime);

	// 突進の処理
	void UpdateCharge(float DeltaTime);



	// 回転のフラグ
	bool m_rotation = false;

	bool bIsJumping = false;
	float ElapsedTime = 0.0f;
	float JumpDuration = 1.0f;
	float JumpArcHeight = 350.0f;

	// サイドステップ開始のフラグ
	bool m_sideStep = false;

	// 突進のフラグ
	bool m_Charge = false;


	// ノーティファイの長さ
	float RotateDuration = 0.0f;

	// ノーティファイの経過時間
	float RotateElapsedTime = 0.0f;



	// 回転の開始角度
	FRotator StartRotation = FRotator::ZeroRotator;
	// 目標角度
	FRotator TargetRotation = FRotator::ZeroRotator;



	FVector StartLocation = FVector::ZeroVector;
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY()
	TObjectPtr<ACharacter> CachedOwnerCharacter;

	UPROPERTY()
	UBlackboardComponent* m_blackboardComp;

	ABossCharacter* m_bossCharacter;

};
