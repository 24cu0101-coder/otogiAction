// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BossAttackCollisionComponent.generated.h"

class UCapsuleComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API UBossAttackCollisionComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	// コンストラクタ
	UBossAttackCollisionComponent();

	UFUNCTION(BlueprintCallable,Category = "BossWeaponAttack")
	void SetWeaponCollisionVisible(bool visible);

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "BossWeaponAttack")
	FName WeaponCollisionName = FName("AttackCollisionoComponent");

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	

	UFUNCTION()
	void OnWeaponOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// 武器capsuleコリジョン
	UPROPERTY()
	TObjectPtr<UCapsuleComponent> WeaponCapsuleCollision;

	// 多段ヒット防止
	UPROPERTY()
	TArray<TObjectPtr<AActor>> HitActors;
		
private:

	//ダメージ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parameter.Damage", meta = (AllowPrivateAccess = "true"))
	float WeaponDamage;

	////ダメージ
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parameter.Damage", meta = (AllowPrivateAccess = "true"))
	//float WeaponDamage;
};
