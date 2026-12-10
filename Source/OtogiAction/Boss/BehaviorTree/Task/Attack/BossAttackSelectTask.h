// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "../../../Status/StateClass.h"
#include "Engine/DataTable.h"

#include "BossAttackSelectTask.generated.h"

// 重みを含めた抽選候補のデータ構造
USTRUCT(BlueprintType)
struct FBossAttackCandidate : public FTableRowBase
{
	GENERATED_BODY()

	// 選出する行動（State）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	EEnemyState State = EEnemyState::NormalAttack;

	// 選出の重み（大きいほど選ばれやすい）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI", meta = (ClampMin = "0.0"))
	float Weight = 1.0f;

	// 選出パターンに含めるかどうか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	bool bIsEnabled = true;
};

UCLASS()
class OTOGIACTION_API UBossAttackSelectTask : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBossAttackSelectTask();

protected:
	// タスク実行時に一回だけ呼ばれる処理
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;

	// 現在のStateキー
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector AIStateKey;

	// 直前と同じStateを連続で選ばないようにするかどうか
	UPROPERTY(EditAnywhere, Category = "AI")
	bool bAvoidSameState = true;

	// 候補リスト
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UDataTable> CandidateDataTable;

	// 有効な候補が一つもなかった場合のフォールバック
	UPROPERTY(EditAnywhere, Category = "AI")
	EEnemyState FallbackState = EEnemyState::None;

private:
	// 前回このタスクで選出したStateを記憶する
	EEnemyState LastSelectedState = EEnemyState::None;
};