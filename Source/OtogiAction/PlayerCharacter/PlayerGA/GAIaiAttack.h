
#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "GAIaiAttack.generated.h"

//クラス前方宣言
class APlayerCharacter;
class UPlayerTargetComponent;
class UAbilitySystemComponent;

/**
 *居合攻撃Ability
 */
UCLASS()
class OTOGIACTION_API UGAIaiAttack : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UGAIaiAttack();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData
	) override;

protected:

	//居合攻撃のアニメーションモンタージュ
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Montage")
	UAnimMontage* m_iaiAttackMontage;

	//納刀アニメーションモンタージュ
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Montage")
	UAnimMontage* m_iaiStanceMontage;

	//プレイヤーの情報
	UPROPERTY(Transient)
	APlayerCharacter* m_playerActor;

	//AbilitySystemComponent
	UPROPERTY(BlueprintReadOnly, Category = "GAS")
	UAbilitySystemComponent* m_ASC;

	//納刀
	UFUNCTION()
	void SheathingSword();

	//居合攻撃
	UFUNCTION()
	void IaiSlash(FGameplayEventData Payload);

	//居合攻撃モンタージュの再生
	UFUNCTION()
	void RestartIaiAttackMontage();

	//居合攻撃モンタージュ終了
	UFUNCTION()
	void IaiAttackMontageEnd();

	//Ability終了
	UFUNCTION()
	void IaiAttackAbilityEnd();

	//モンタージュ再生
	UFUNCTION()
	void RestartMontage();

	//ステップ処理
	UFUNCTION()
	void Iaistep();

	//プレイヤーの回転
	UFUNCTION()
	void Rotate(FVector TargetLocation);

	//納刀イベント
	UFUNCTION()
	void Sheathing(FGameplayEventData Payload);

	//居合攻撃専用のワーピング処理
	UFUNCTION()
	void IaiWarping();

	UPROPERTY()
	UPlayerTargetComponent* m_playerTargetComp;

private:

	//居合攻撃用タイマー
	FTimerHandle m_iaiTimer;

	//キャラクターのアクター変数
	ACharacter* m_char;

	//ステップの距離
	UPROPERTY(
		EditAnywhere,
		BlueprintReadOnly,
		Category = "IaiAttackParameter",
		meta = (AllowPrivateAccess = "true")
	)
	float m_iaiDistance;

	//ステップする時間
	UPROPERTY(
		EditAnywhere,
		BlueprintReadOnly,
		Category = "IaiAttackParameter",
		meta = (AllowPrivateAccess = "true")
	)
	float m_iaiTime;

	//ステップのディレイ時間
	UPROPERTY(
		EditAnywhere,
		BlueprintReadOnly,
		Category = "IaiAttackParameter",
		meta = (AllowPrivateAccess = "true")
	)
	float m_iaiDelayTiem;

	UPROPERTY()
	AActor* m_warpTargetActor = nullptr;

	//このコンポーネントの持ち主
	UPROPERTY()
	ACharacter* m_ownerCharacter;

	//プレイヤーの表示切り替え
	UFUNCTION()
	void PlayerVisible(bool Visible);

	UFUNCTION()
	void IaiVisible();

	//モンタージュ停止
	UFUNCTION()
	void StopMontage();

	//モンタージュ開始
	UFUNCTION()
	void StartMontage();

	bool m_SwordStance;

	float m_montageLength;

	//2段目入力用タグ
	FGameplayTag m_secondInputTag;

	//居合攻撃中の盾崩し判定用タグ
	FGameplayTag m_IaiBreakTag;

	//Ability終了処理
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled
	) override;
};
