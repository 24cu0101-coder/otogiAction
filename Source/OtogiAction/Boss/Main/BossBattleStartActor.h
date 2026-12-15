// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BossBattleStartActor.generated.h"

class UBoxComponent;
class ULevelSequence;
class ULevelSequencePlayer;
class ALevelSequenceActor;
class ABossCharacter;

UCLASS()
class OTOGIACTION_API ABossBattleStartActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABossBattleStartActor();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

protected:
	// 侵入判定用のコリジョンボックス
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> TriggerBox;

	// 再生するレベルシーケンス（エディタの詳細パネルで指定）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Battle")
	TObjectPtr<ULevelSequence> BossIntroSequence;

	// 戦闘を開始させるレベル上のボスアクター（エディタの詳細パネルで指定）
	UPROPERTY(BlueprintReadOnly, Category = "Boss Battle")
	TObjectPtr<ABossCharacter> TargetBoss;

private:
	bool bHasTriggered = false;

	UPROPERTY()
	TObjectPtr<ULevelSequencePlayer> SequencePlayer;

	UPROPERTY()
	TObjectPtr<APawn> CachedPlayerPawn;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnSequenceFinished();
};
