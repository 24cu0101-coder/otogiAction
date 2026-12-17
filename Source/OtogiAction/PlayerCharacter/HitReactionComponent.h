// ヒットしたダメージに対してのplayerリアクションステータス

#pragma once

#include "CoreMinimal.h"
#include "../Component/UHitReactionBaseComponent.h"
#include "TimerManager.h"
#include "HitReactionComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API UHitReactionComponent : public UUHitReactionBaseComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHitReactionComponent();

	//被弾したときに呼ばれる関数
	virtual void PlayHitReaction(float DamageAmount)override;

	void  RequestGetUp();

	//盾に攻撃を弾かれたとき
	void PlayGuardStun(AActor* ShieldActor);

	//盾による短時間スタン中か
	bool IsGuardStunned() const
	{
		return bIsGuardStunned;
	}

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//スタン値が最大になったときに呼ばれる
	virtual void OnStunMax() override;

	//ヒットリアクションモンタージュ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anims")
	UAnimMontage* LightHitReactMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anims")
	UAnimMontage* HeavyHitReactMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anims")
	UAnimMontage* GetupMontage;

	//通常のけぞりのノックバック力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	float LightKnockbackForce = 400.0f;

	//吹っ飛びダウン時のノックバック力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	float HeavyKnockbackForce = 1200.0f;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool bIsDowned = false;

	// 起き上がりアニメーションが終了した時のコールバック
	UFUNCTION()
	void OnGetUpFinished(UAnimMontage* Montage, bool bInterrupted);


	//盾による短時間スタン
	bool bIsGuardStunned = false;

	//盾スタン解除タイマー
	FTimerHandle GuardStunTimerHandle;

	//盾に弾かれたときのモンタージュ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardStun",
		meta = (AllowPrivateAccess = "true"))
	UAnimMontage* GuardStunMontage = nullptr;

	//スタン時間
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardStun",
		meta = (AllowPrivateAccess = "true"))
	float GuardStunDuration = 0.3f;

	//ノックバック力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardStun",
		meta = (AllowPrivateAccess = "true"))
	float GuardStunKnockback = 250.0f;

	//スタン解除
	void EndGuardStun();
};
