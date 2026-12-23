// Fill out your copyright notice in the Description page of Project Settings.


#include "BossRotateTask.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "../../../Component/Move/BossRotateComponent.h"

UBossRotateTask::UBossRotateTask()
{
	NodeName = TEXT("Rotate To Target");
	// これを true にしないと TickTask が呼ばれない
	bNotifyTick = true;

	// エディタ上で Actor 型の Blackboard Key のみ選べるようにフィルタ
	BlackboardKey.AddObjectFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBossRotateTask, BlackboardKey),
		AActor::StaticClass()
	);
}

EBTNodeResult::Type UBossRotateTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	APawn* ControlledPawn = AIController ? AIController->GetPawn() : nullptr;
	UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();

	if (!IsValid(ControlledPawn) || !IsValid(BBComp))
	{
		return EBTNodeResult::Failed;
	}

	UBossRotateComponent* FaceComp = ControlledPawn->FindComponentByClass<UBossRotateComponent>();
	AActor* Target = Cast<AActor>(BBComp->GetValueAsObject(BlackboardKey.SelectedKeyName));

	if (!IsValid(FaceComp) || !IsValid(Target))
	{
		return EBTNodeResult::Failed;
	}

	// すでにターゲット方向を向いている場合は待たずに即成功で終了
	if (FaceComp->IsFacingTarget(Target, AcceptableAngle))
	{
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::InProgress;
}

void UBossRotateTask::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
}
