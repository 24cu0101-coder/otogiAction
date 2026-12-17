// Fill out your copyright notice in the Description page of Project Settings.

#include "BossAttackSelectTask.h"
#include "BehaviorTree/BlackboardComponent.h"

UBossAttackSelectTask::UBossAttackSelectTask()
{
	NodeName = TEXT("Select Next Action");

	bCreateNodeInstance = true;

	//キーのフィルタリング設定
	AIStateKey.AddEnumFilter(this, GET_MEMBER_NAME_CHECKED(UBossAttackSelectTask, AIStateKey), StaticEnum<EEnemyState>());
}

EBTNodeResult::Type UBossAttackSelectTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp || !CandidateDataTable)
	{
		return EBTNodeResult::Failed;
	}

	//DataTableから全行のポインタを取得
	static const FString ContextString(TEXT("BossAttackSelectContext"));
	TArray<FBossAttackCandidate*> AllCandidates;
	CandidateDataTable->GetAllRows<FBossAttackCandidate>(ContextString, AllCandidates);

	//有効な候補のフィルタリング
	TArray<FBossAttackCandidate> ValidCandidates;
	for (const FBossAttackCandidate* Candidate : AllCandidates)
	{
		if (!Candidate)
		{
			continue;
		}
		if (!Candidate->bIsEnabled || Candidate->State == EEnemyState::None || Candidate->Weight <= 0.0f)
		{
			continue;
		}

		ValidCandidates.Add(*Candidate);
	}

	//前回と同じStateを避ける処理（他に候補がある場合のみ除外）
	if (bAvoidSameState && LastSelectedState != EEnemyState::None)
	{
		const bool bHasOtherState = ValidCandidates.ContainsByPredicate([this](const FBossAttackCandidate& Candidate)
			{
				return Candidate.State != LastSelectedState;
			}
		);

		if (bHasOtherState)
		{
			ValidCandidates.RemoveAll([this](const FBossAttackCandidate& Candidate)
				{
					return Candidate.State == LastSelectedState;
				}
			);
		}
	}

	//有効な候補が一つもない場合のフォールバック処理
	if (ValidCandidates.IsEmpty())
	{
		if (FallbackState != EEnemyState::None)
		{
			BlackboardComp->SetValueAsEnum(AIStateKey.SelectedKeyName, static_cast<uint8>(FallbackState));
			LastSelectedState = FallbackState;
			return EBTNodeResult::Succeeded;
		}
		return EBTNodeResult::Failed;
	}

	//重みの合計値を算出
	float TotalWeight = 0.0f;
	for (const FBossAttackCandidate& Candidate : ValidCandidates)
	{
		TotalWeight += Candidate.Weight;
	}

	//0.0 ～ TotalWeight の間で乱数を生成し、重み付き抽選を行う
	const float RandomValue = FMath::FRandRange(0.0f, TotalWeight);
	float CurrentWeightSum = 0.0f;
	EEnemyState SelectedState = ValidCandidates.Last().State; //浮動小数点誤差用の安全策

	//各攻撃の重みと重みの合計値からランダムに取った値を比較して
	//攻撃の重みがランダム値を超えたら、そのStateを選出
	for (const FBossAttackCandidate& Candidate : ValidCandidates)
	{
		CurrentWeightSum += Candidate.Weight;
		if (RandomValue <= CurrentWeightSum)
		{
			SelectedState = Candidate.State;
			break;
		}
	}

	//Blackboardに選定結果を書き込む
	BlackboardComp->SetValueAsEnum(AIStateKey.SelectedKeyName, static_cast<uint8>(SelectedState));

	//今回選んだStateを記憶する
	LastSelectedState = SelectedState;

	return EBTNodeResult::Succeeded;
}

void UBossAttackSelectTask::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);
	if (UBlackboardData* BBAsset = GetBlackboardAsset()) 
	{
		AIStateKey.ResolveSelectedKey(*BBAsset);
	}
}