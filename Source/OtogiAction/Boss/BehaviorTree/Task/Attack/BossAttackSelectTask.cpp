// Fill out your copyright notice in the Description page of Project Settings.


#include "BossAttackSelectTask.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"

UBossAttackSelectTask::UBossAttackSelectTask()
{
	NodeName = TEXT("Select Next Action");

	// キーのフィルタリング設定
	TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBossAttackSelectTask, TargetActorKey), AActor::StaticClass());
	AIStateKey.AddEnumFilter(this, GET_MEMBER_NAME_CHECKED(UBossAttackSelectTask, AIStateKey), StaticEnum<EEnemyState>());

}

EBTNodeResult::Type UBossAttackSelectTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!AIController || !BlackboardComp || !CandidateDataTable)
	{
		return EBTNodeResult::Failed;
	}

	// 自分自身(Pawn)とターゲット(プレイヤー)を取得
	APawn* ControlledPawn = AIController->GetPawn();
	AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!ControlledPawn || !TargetActor)
	{
		return EBTNodeResult::Failed;
	}

	//DataTableから全行のポインタを取得
	static const FString ContextString(TEXT("BossAttackSelectContext"));
	TArray<FBossAttackCandidate*> AllCandidates;
	CandidateDataTable->GetAllRows<FBossAttackCandidate>(ContextString, AllCandidates);

	//プレイヤーとの水平距離を計算・現在のStateを取得
	const float DistanceToTarget = FVector::Dist2D(ControlledPawn->GetActorLocation(), TargetActor->GetActorLocation());

	//有効な候補のフィルタリング
	TArray<FBossAttackCandidate> ValidCandidates;
	for (const FBossAttackCandidate* Candidate : AllCandidates)
	{
		if (!Candidate)
		{
			continue;
		}
		if (!Candidate->bIsEnabled || Candidate->State == EEnemyState::None || Candidate->Weight <= 0.f)
		{
			continue;
		}
		if (DistanceToTarget < Candidate->MinDistance || DistanceToTarget > Candidate->MaxDistance)
		{
			continue;
		}

		ValidCandidates.Add(*Candidate);
	}

	//直前と同じ行動を避ける処理
	if (bAvoidSameState && LastSelectedState != EEnemyState::None)
	{
		//前回と異なるStateの候補が少なくとも一つ存在するか確認する
		const bool bHasOtherState = ValidCandidates.ContainsByPredicate([this](const FBossAttackCandidate& Candidate){
			return Candidate.State != LastSelectedState;
		});

		//ほかの選択肢がある場合のみ、前回と同じStateを全て除外する
		if (bHasOtherState)
		{
			ValidCandidates.RemoveAll([this](const FBossAttackCandidate& Candidate) {
				return Candidate.State == LastSelectedState;
				});
		}
	}

	//有効な候補が一つもない場合のフォールバック処理
	if (ValidCandidates.IsEmpty())
	{
		if (FallbackState != EEnemyState::None)
		{
			BlackboardComp->SetValueAsEnum(AIStateKey.SelectedKeyName, static_cast<uint8>(FallbackState));
			return EBTNodeResult::Succeeded;
		}
		return EBTNodeResult::Failed;
	}

	//各候補のスコアを算出して配列に格納
	TArray<FScoredAttackCandidate> ScoredCandidates;
	ScoredCandidates.Reserve(ValidCandidates.Num());

	for (const FBossAttackCandidate& Candidate : ValidCandidates)
	{
		//距離の適正度を算出
		const float MidDistance = (Candidate.MinDistance + Candidate.MaxDistance) * 0.5f;
		const float HalfRange = (Candidate.MaxDistance - Candidate.MinDistance) * 0.5f;

		float DistanceFitness = 1.0f;
		if (HalfRange > KINDA_SMALL_NUMBER)
		{
			const float DiffFromMid = FMath::Abs(DistanceToTarget - MidDistance);
			DistanceFitness = FMath::Clamp(1.0f - (DiffFromMid / HalfRange), 0.0f, 1.0f);
		}

		// スコア計算: (距離の適正度 * 0.5) +（重み * 係数）+ ランダムな数値
		const float DistanceScore = DistanceFitness * DistanceFitnessMultiplier;
		const float WeightScore = Candidate.Weight * WeightMultiplier;
		const float RandomScore = FMath::FRandRange(0.0f, MaxRandomScore);

		const float TotalScore = DistanceScore + WeightScore + RandomScore;
		ScoredCandidates.Add({ Candidate.State, TotalScore });
	}

	//スコアが高い順にソート
	ScoredCandidates.Sort([](const FScoredAttackCandidate& A, const FScoredAttackCandidate& B) {
		return A.Score > B.Score;
	});

	//指定されたインデックスの要素を取得
	const int32 SafeIndex = FMath::Clamp(SelectRankIndex, 0, ScoredCandidates.Num() - 1);
	const EEnemyState SelectedState = ScoredCandidates[SafeIndex].State;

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
		TargetActorKey.ResolveSelectedKey(*BBAsset);
		AIStateKey.ResolveSelectedKey(*BBAsset);
	}
}
