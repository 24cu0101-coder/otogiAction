// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "../../../Status/StateClass.h"
#include "Engine/DataTable.h"

#include "BossAttackSelectTask.generated.h"

/**
 * 
 */

// 距離と重みを含めた抽選候補のデータ構造
USTRUCT(BlueprintType)
struct FBossAttackCandidate : public FTableRowBase
{
	GENERATED_BODY()

	//選出する行動（State）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	EEnemyState State = EEnemyState::NormalAttack;

	//選出の重み
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float Weight = 0.5f;

	//この攻撃が有効になる最小距離
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float MinDistance = 0.0f;

	//この攻撃が有効になる最大距離
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float MaxDistance = 1000.0f;
	
	//選出パターンに含めるかどうか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	bool bIsEnabled = false;
};

//スコア算出用の一時的な構造体
struct FScoredAttackCandidate 
{
	EEnemyState State = EEnemyState::None;
	float Score = 0.0f;
};

UCLASS()
class OTOGIACTION_API UBossAttackSelectTask : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBossAttackSelectTask();

protected:
	//タスク実行時に一回だけ呼ばれる処理
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;

	//ターゲットのBBキー
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;

	//現在のStateキー
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector AIStateKey;

	// 直前と同じStateを連続で選ばないようにするかどうか
	UPROPERTY(EditAnywhere, Category = "AI")
	bool bAvoidSameState = true;

	//候補リスト
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UDataTable> CandidateDataTable;

	//全ての候補が距離外だった場合のフォールバック
	UPROPERTY(EditAnywhere, Category = "AI")
	EEnemyState FallbackState = EEnemyState::None;

	//距離の適正度にかける係数
	UPROPERTY(EditAnywhere, Category = "AI|Score", meta = (ClampMin = "0.0"))
	float DistanceFitnessMultiplier = 0.5f;

	//DataTableのWeightにかける係数
	UPROPERTY(EditAnywhere, Category = "AI|Score", meta = (ClampMin = "0.0"))
	float WeightMultiplier = 0.5f;

	//スコアに加算するランダムな数値の最大値
	UPROPERTY(EditAnywhere, Category = "AI|Score", meta = (ClampMin = "0.0"))
	float MaxRandomScore = 0.5f;

	//スコア順に並んだ配列の何番目を選ぶか
	UPROPERTY(EditAnywhere, Category = "AI|Score", meta = (ClampMin = "0"))
	int32 SelectRankIndex = 0;
	
private:
	//前回このタスクで選出したStateを記憶する
	EEnemyState LastSelectedState = EEnemyState::None;
};
