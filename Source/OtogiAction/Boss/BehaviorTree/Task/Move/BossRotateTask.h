// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BossRotateTask.generated.h"

/**
 * 
 */
UCLASS()
class OTOGIACTION_API UBossRotateTask : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBossRotateTask();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	// 旋回完了とみなす許容角度（度）
	UPROPERTY(EditAnywhere, Category = "Rotation", meta = (ClampMin = "0.1", ClampMax = "180.0"))
	float AcceptableAngle = 5.0f;
};
