
#pragma once

#include "OtogiAction/Component/UHitReactionBaseComponent.h"
#include "CoreMinimal.h"
#include "MinionsHitReactionComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class OTOGIACTION_API UMinionsHitReactionComponent : public UUHitReactionBaseComponent
{
	GENERATED_BODY()

public:

	UMinionsHitReactionComponent();

	// 姿勢崩壊時の大きい怯み
	virtual void PlayHitReaction(float DamageAmount) override;

	// Stance
	void AddStance(float Value);
	bool IsStanceBreak() const;
	void ResetStance();

	// Hit方向
	void SetHitDirection(AActor* Attacker);

	// Stance状態
	void SetStanceBroken(bool Value);
	bool IsStanceBroken() const;

	// 死亡時にスタン復帰処理をキャンセル
	void CancelStunRecovery();

	// =========================================
	// 盾ガード
	// =========================================

	// 盾を構えるMontage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	TObjectPtr<UAnimMontage> ShieldGuardMontage;

	// 盾ガード状態
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Shield")
	bool bIsShieldGuarding = false;

	// ガード継続時間
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	float ShieldGuardDuration = 2.0f;

	// 最後のフレームを保持する位置（秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	float ShieldGuardHoldPosition = 0.4f;

	UFUNCTION(BlueprintCallable, Category = "Shield")
	bool IsShieldGuarding() const
	{
		return bIsShieldGuarding;
	}

	// ガード解除タイマー
	FTimerHandle ShieldGuardEndTimerHandle;

	// 盾を前に出すタイマー
	FTimerHandle ShieldGuardHoldTimerHandle;

	// ガード開始
	void StartShieldGuard();

	// ガード解除
	void EndShieldGuard();

	// 盾ガード再生
	void PlayShieldGuard();

	// =========================================
	// 居合による盾崩しスタン
	// =========================================

	// 盾崩しスタン開始
	void PlayShieldBreakStun();

	// 盾崩しスタン中か確認
	bool IsShieldBreakStunned() const;

private:

	// Stance
	float CurrentStance = 100.f;

	UPROPERTY(EditAnywhere, Category = "Stance")
	float MaxStance = 100.f;

	bool bStanceBroken = false;

	virtual void OnFearMax();
	virtual void OnStunMax();


	// Hit Direction
	FVector HitDirection;

	// =========================================
	// 通常スタン
	// =========================================

	void StopMovement();
	void StopAI();
	void RestartAI();
	void RecoverFromStun();
	void FinishRecover();

	FTimerHandle StunRecoverTimerHandle;
	FTimerHandle GetUpTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Stun")
	float StunDownDuration = 3.f;

	// =========================================
	// 盾崩しスタン
	// =========================================

	void RecoverFromShieldBreakStun();

	FTimerHandle ShieldBreakStunTimerHandle;

	bool bIsShieldBreakStunned = false;

	// 盾崩し時のスタン時間
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield Break",
		meta = (AllowPrivateAccess = "true"))
	float ShieldBreakStunDuration = 1.0f;

	// 盾崩し専用Montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield Break",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UAnimMontage> ShieldBreakStunMontage = nullptr;

	// =========================================
	// 通常被弾Montage
	// =========================================

	// 大きい正面Hit
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* FrontHitMontage;

	// 大きい背面Hit
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* BackHitMontage;

	// 軽い正面Hit
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* LightFrontHitMontage;

	// 軽い背面Hit
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* LightBackHitMontage;

	// スタン倒れ
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* StunKnockdownMontage;

	// 起き上がりMontage
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* GetUpMontage = nullptr;

	// 軽いHit発生確率
	UPROPERTY(EditAnywhere, Category = "Reaction")
	float LightHitChance = 0.35f;

	// 軽いHit再生
	void TryPlayLightHit();
};
