// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BossRotateComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OTOGIACTION_API UBossRotateComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBossRotateComponent();

	// 旋回のオン・オフを切り替え（Tick自体も止めて負荷を削減）
	UFUNCTION(BlueprintCallable, Category = "Boss|Rotation")
	void SetTrackingEnabled(bool bEnabled);

	// ターゲットを動的に変更したい場合に使用（マルチプレイやヘイト管理向け）
	UFUNCTION(BlueprintCallable, Category = "Boss|Rotation")
	void SetTargetActor(AActor* NewTarget);

	// 1フレーム分の旋回を行い、許容角度（度）以内に収まったら true を返す
	UFUNCTION(BlueprintCallable, Category = "Boss|Rotation")
	bool StepRotateTowards(AActor* Target, float DeltaTime, float AcceptableAngleDeg = 5.0f);

	// すでにターゲットの方向を許容角度以内で向いているか判定
	UFUNCTION(BlueprintPure, Category = "Boss|Rotation")
	bool IsFacingTarget(AActor* Target, float AcceptableAngleDeg = 5.0f) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// 旋回スピード（大きいほど素早く振り向く）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Rotation")
	float RotationSpeed = 5.0f;

	// 初期状態で旋回を有効にするか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Rotation")
	bool bIsTracking = true;

	// 向く対象（未設定ならBeginPlayでPlayer0を自動取得）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Rotation")
	TObjectPtr<AActor> TargetActor;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
