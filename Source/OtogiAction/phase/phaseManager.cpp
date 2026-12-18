//担当：飯島
//戦闘エリア・フェーズ進行管理

#include "phaseManager.h"

#include "OtogiAction/minions/MinionsCharacter.h"
#include "OtogiAction/minions/LongRangeMinion.h"
#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"

#include "OtogiAction/Object/StageGimmick/Gate/Base/StageGateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"


// =====================================
// 敵の死亡判定
// =====================================

static bool IsManagedEnemyDead(ACharacter* Character)
{
	if (!IsValid(Character))
		return true;

	// 通常Minion・盾持ちMinion
	if (AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(Character))
	{
		return Minion->IsDead();
	}

	// 遠距離Minion
	if (ALongRangeMinion* LongRangeMinion =
		Cast<ALongRangeMinion>(Character))
	{
		return LongRangeMinion->IsDead();
	}

	// その他のキャラクター
	return Character->IsActorBeingDestroyed();
}

// =====================================
// コンストラクタ
// =====================================

AphaseManager::AphaseManager()
{
	PrimaryActorTick.bCanEverTick = true;

	// 戦闘範囲Box
	AreaBox = CreateDefaultSubobject<UBoxComponent>(
		TEXT("AreaBox"));

	SetRootComponent(AreaBox);

	AreaBox->SetBoxExtent(
		FVector(1000.0f, 1000.0f, 500.0f));

	AreaBox->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly);

	AreaBox->SetCollisionObjectType(ECC_WorldDynamic);

	AreaBox->SetCollisionResponseToAllChannels(
		ECR_Ignore);

	AreaBox->SetCollisionResponseToChannel(
		ECC_Pawn, ECR_Overlap);

	AreaBox->SetGenerateOverlapEvents(true);

	// プレイヤー侵入検知Box
	EntranceTrigger =
		CreateDefaultSubobject<UBoxComponent>(
			TEXT("EntranceTrigger"));

	EntranceTrigger->SetupAttachment(AreaBox);

	EntranceTrigger->SetBoxExtent(
		FVector(200.0f, 300.0f, 200.0f));

	EntranceTrigger->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly);

	EntranceTrigger->SetCollisionObjectType(
		ECC_WorldDynamic);

	EntranceTrigger->SetCollisionResponseToAllChannels(
		ECR_Ignore);

	EntranceTrigger->SetCollisionResponseToChannel(
		ECC_Pawn, ECR_Overlap);

	EntranceTrigger->SetGenerateOverlapEvents(true);
}


// =====================================
// BeginPlay
// =====================================

void AphaseManager::BeginPlay()
{
	Super::BeginPlay();

	CurrentPhase = EBossPhase::Phase1;

	CurrentBattleState =
		EPhaseBattleState::Waiting;

	// 従来のフェーズマネージャーとして使用
	if (!bUseEntranceTrigger)
	{
		EntranceTrigger->SetCollisionEnabled(
			ECollisionEnabled::NoCollision);

		BeginPhaseBattle();

		return;
	}

	// ゲート設定確認
	if (!ValidateGates())
	{
		UE_LOG(LogTemp, Error,
			TEXT("%s : Gate Setting Error"),
			*GetName());

		EntranceTrigger->SetCollisionEnabled(
			ECollisionEnabled::NoCollision);

		return;
	}

	// ゲートのデリゲート登録
	BindGateDelegates();

	// 侵入検知デリゲート登録
	EntranceTrigger->OnComponentBeginOverlap.AddUniqueDynamic(
		this,
		&AphaseManager::OnEntranceOverlap);

	// 開始時点でプレイヤーが侵入している場合
	TArray<AActor*> OverlappingActors;

	EntranceTrigger->GetOverlappingActors(
		OverlappingActors,
		APlayerCharacter::StaticClass());

	if (!OverlappingActors.IsEmpty())
	{
		StartBattle();
	}
}

// =====================================
// Tick
// =====================================

void AphaseManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 戦闘中以外は処理しない
	if (!IsInBattle())
		return;

	// リスポーン中は進行しない
	if (bIsRespawning)
		return;

	switch (CurrentPhase)
	{
	case EBossPhase::Phase1:

		CheckPhase1Clear();

		break;

	case EBossPhase::Phase2:

		CheckPhase2Clear();

		break;

	case EBossPhase::Phase3:

		CheckPhase3Clear();

		break;

	case EBossPhase::BossPhase1:

		CheckBossPhase1Clear();

		break;

	default:

		break;
	}
}

// =====================================
// ゲートの設定確認
// =====================================

bool AphaseManager::ValidateGates() const
{
	// 入口・出口が設定されているか
	if (EntranceGates.IsEmpty() ||
		ExitGates.IsEmpty())
	{
		return false;
	}

	// 対応している最終フェーズか
	if (FinalBattlePhase == EBossPhase::BossPhase2 ||
		FinalBattlePhase == EBossPhase::Clear)
	{
		return false;
	}

	// 重複登録確認用
	TSet<AStageGateBase*> RegisteredGates;

	// 入口
	for (AStageGateBase* Gate : EntranceGates)
	{
		if (!IsValid(Gate))
			return false;

		if (RegisteredGates.Contains(Gate))
			return false;

		RegisteredGates.Add(Gate);
	}

	// 出口
	for (AStageGateBase* Gate : ExitGates)
	{
		if (!IsValid(Gate))
			return false;

		if (RegisteredGates.Contains(Gate))
			return false;

		RegisteredGates.Add(Gate);
	}

	return true;
}

// =====================================
// ゲートのデリゲート登録
// =====================================

void AphaseManager::BindGateDelegates()
{
	// 入口
	for (AStageGateBase* Gate : EntranceGates)
	{
		if (!IsValid(Gate))
			continue;

		Gate->OnGateClosed.AddUniqueDynamic(
			this,
			&AphaseManager::OnGateClosed);
	}

	// 出口
	for (AStageGateBase* Gate : ExitGates)
	{
		if (!IsValid(Gate))
			continue;

		Gate->OnGateClosed.AddUniqueDynamic(
			this,
			&AphaseManager::OnGateClosed);
	}
}

// =====================================
// プレイヤー侵入検知
// =====================================

void AphaseManager::OnEntranceOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	// 侵入待ち状態以外は無視
	if (CurrentBattleState !=
		EPhaseBattleState::Waiting)
	{
		return;
	}

	// プレイヤー以外は無視
	if (!IsValid(OtherActor))
		return;

	if (!OtherActor->IsA<APlayerCharacter>())
		return;

	StartBattle();
}

// =====================================
// 戦闘開始
// =====================================

void AphaseManager::StartBattle()
{
	if (CurrentBattleState !=
		EPhaseBattleState::Waiting)
	{
		return;
	}

	// 従来方式
	if (!bUseEntranceTrigger)
	{
		BeginPhaseBattle();

		return;
	}

	if (!ValidateGates())
		return;

	// ゲート閉鎖待ち
	CurrentBattleState =
		EPhaseBattleState::ClosingGates;

	// 二重発動防止
	EntranceTrigger->SetCollisionEnabled(
		ECollisionEnabled::NoCollision);

	// 入口ゲートを閉める
	for (AStageGateBase* Gate : EntranceGates)
	{
		if (!IsValid(Gate))
			continue;

		Gate->CloseGate();
	}

	// 出口ゲートを閉める
	for (AStageGateBase* Gate : ExitGates)
	{
		if (!IsValid(Gate))
			continue;

		Gate->CloseGate();
	}

	// 既に閉鎖している場合も考慮
	CheckBattleStart();
}

// =====================================
// 全ゲート閉鎖確認
// =====================================

bool AphaseManager::AreAllGatesClosed() const
{
	// 入口
	for (AStageGateBase* Gate : EntranceGates)
	{
		if (!IsValid(Gate))
			return false;

		if (!Gate->IsGateClosed())
			return false;
	}

	// 出口
	for (AStageGateBase* Gate : ExitGates)
	{
		if (!IsValid(Gate))
			return false;

		if (!Gate->IsGateClosed())
			return false;
	}

	return true;
}

// =====================================
// ゲート閉鎖完了通知
// =====================================

void AphaseManager::OnGateClosed()
{
	CheckBattleStart();
}

// =====================================
// 戦闘開始条件の確認
// =====================================

void AphaseManager::CheckBattleStart()
{
	if (CurrentBattleState !=
		EPhaseBattleState::ClosingGates)
	{
		return;
	}

	// 全て閉鎖するまで待機
	if (!AreAllGatesClosed())
		return;

	BeginPhaseBattle();
}

// =====================================
// 実際の戦闘開始処理
// =====================================

void AphaseManager::BeginPhaseBattle()
{
	if (CurrentBattleState != EPhaseBattleState::Waiting &&
		CurrentBattleState != EPhaseBattleState::ClosingGates)
	{
		return;
	}

	// 戦闘中へ変更
	CurrentBattleState =
		EPhaseBattleState::InBattle;

	CurrentPhase = EBossPhase::Phase1;

	// BGM再生
	PlayPhaseBGM(NormalPhaseBGM);

	// Phase1の敵を取得
	FindPhase1Minions();

	// 戦闘開始通知
	OnPhaseBattleStarted.Broadcast();

	UE_LOG(LogTemp, Log,
		TEXT("%s : Battle Start"),
		*GetName());
}

// =====================================
// 最終フェーズ判定
// =====================================

bool AphaseManager::TryFinishBattle(
	EBossPhase ClearedPhase)
{
	if (!IsInBattle())
		return false;

	// 従来方式では従来通りフェーズを進める
	if (!bUseEntranceTrigger)
		return false;

	// 最終フェーズでなければ継続
	if (ClearedPhase != FinalBattlePhase)
		return false;

	FinishBattle();

	return true;
}

// =====================================
// 戦闘終了
// =====================================

void AphaseManager::FinishBattle()
{
	if (!IsInBattle())
		return;

	// 戦闘終了状態へ変更
	CurrentBattleState =
		EPhaseBattleState::Cleared;

	CurrentPhase = EBossPhase::Clear;

	// 出口のゲートを開放
	for (AStageGateBase* Gate : ExitGates)
	{
		if (!IsValid(Gate))
			continue;

		Gate->OpenGate();
	}

	// 必要に応じて入口も開放
	if (bOpenEntranceOnClear)
	{
		for (AStageGateBase* Gate : EntranceGates)
		{
			if (!IsValid(Gate))
				continue;

			Gate->OpenGate();
		}
	}

	// 戦闘終了通知
	OnPhaseBattleCleared.Broadcast();

	UE_LOG(LogTemp, Log,
		TEXT("%s : Battle Clear"),
		*GetName());
}

// =====================================
// Phase1の敵取得
// =====================================

void AphaseManager::FindPhase1Minions()
{
	Phase1Minions.Empty();

	bHasPhase1Minions = false;

	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		ACharacter::StaticClass(),
		FoundActors);

	for (AActor* Actor : FoundActors)
	{
		ACharacter* Character =
			Cast<ACharacter>(Actor);

		if (!IsValid(Character))
			continue;

		// プレイヤー除外
		if (Character ==
			UGameplayStatics::GetPlayerCharacter(
				GetWorld(), 0))
		{
			continue;
		}

		// 対応する敵か確認
		const bool bIsSupportedEnemy =
			Character->IsA(
				AMinionsCharacter::StaticClass()) ||
			Character->IsA(
				ALongRangeMinion::StaticClass());

		if (!bIsSupportedEnemy)
			continue;

		// Boxのローカル座標に変換
		const FVector LocalLocation =
			AreaBox->GetComponentTransform()
			.InverseTransformPosition(
				Character->GetActorLocation());

		const FVector BoxExtent =
			AreaBox->GetUnscaledBoxExtent();

		// 戦闘範囲内か確認
		const bool bInsideArea =
			FMath::Abs(LocalLocation.X) <= BoxExtent.X &&
			FMath::Abs(LocalLocation.Y) <= BoxExtent.Y &&
			FMath::Abs(LocalLocation.Z) <= BoxExtent.Z;

		if (!bInsideArea)
			continue;

		// 敵を登録
		Phase1Minions.AddUnique(Character);

		// 金太郎スキル状態を反映
		ApplyKintaroSkillToMinion(Character);
	}

	bHasPhase1Minions =
		!Phase1Minions.IsEmpty();

	UE_LOG(LogTemp, Log,
		TEXT("%s : Phase1 Enemy Count = %d"),
		*GetName(),
		Phase1Minions.Num());
}

// =====================================
// 雑魚敵の共通スポーン処理
// =====================================

void AphaseManager::SpawnMinionGroups(
	const TArray<FPhaseMinionSpawnData>& Groups,
	TArray<ACharacter*>& OutMinions)
{
	OutMinions.Empty();

	if (!GetWorld())
		return;

	// 敵グループごとに生成
	for (const FPhaseMinionSpawnData& Group : Groups)
	{
		if (!Group.MinionClass)
			continue;

		for (int32 i = 0; i < Group.SpawnCount; i++)
		{
			// スポーン位置確認
			if (!Group.SpawnTransforms.IsValidIndex(i))
			{
				UE_LOG(LogTemp, Warning,
					TEXT("SpawnTransform is missing : %d"),
					i);

				continue;
			}

			// Manager基準のローカル座標を
			// ワールド座標へ変換
			const FTransform SpawnTransform =
				Group.SpawnTransforms[i] *
				GetActorTransform();

			FActorSpawnParameters SpawnParams;

			SpawnParams.SpawnCollisionHandlingOverride =
				ESpawnActorCollisionHandlingMethod::
				AdjustIfPossibleButAlwaysSpawn;

			// 敵を生成
			ACharacter* Minion =
				GetWorld()->SpawnActor<ACharacter>(
					Group.MinionClass,
					SpawnTransform,
					SpawnParams);

			if (!IsValid(Minion))
				continue;

			// 生成した敵を登録
			OutMinions.Add(Minion);

			// 金太郎スキルを反映
			ApplyKintaroSkillToMinion(Minion);
		}
	}
}

// =====================================
// Phase2の敵生成
// =====================================

void AphaseManager::SpawnPhase2Minions()
{
	bHasPhase2Minions = false;

	SpawnMinionGroups(
		Phase2MinionGroups,
		Phase2Minions);

	bHasPhase2Minions =
		!Phase2Minions.IsEmpty();
}

// =====================================
// Phase3の敵生成
// =====================================

void AphaseManager::SpawnPhase3Minions()
{
	bHasPhase3Minions = false;

	SpawnMinionGroups(
		Phase3MinionGroups,
		Phase3Minions);

	bHasPhase3Minions =
		!Phase3Minions.IsEmpty();
}

// =====================================
// ボス生成
// =====================================

void AphaseManager::SpawnBossPhase1()
{
	bBossSpawnSucceeded = false;

	if (!BossClass || !GetWorld())
		return;

	// ワールド座標に変換
	const FTransform SpawnTransform =
		BossSpawnTransform *
		GetActorTransform();

	FActorSpawnParameters SpawnParams;

	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::
		AdjustIfPossibleButAlwaysSpawn;

	// ボスを生成
	BossActor = GetWorld()->SpawnActor<AActor>(
		BossClass,
		SpawnTransform,
		SpawnParams);

	if (!IsValid(BossActor))
		return;

	bBossSpawnSucceeded = true;
}

// =====================================
// 敵の全滅判定
// =====================================

bool AphaseManager::AreAllMinionsDead(
	const TArray<ACharacter*>& Minions) const
{
	// 敵が登録されていなければ進めない
	if (Minions.IsEmpty())
		return false;

	for (ACharacter* Minion : Minions)
	{
		// 生存している敵がいる
		if (!IsManagedEnemyDead(Minion))
			return false;
	}

	return true;
}

// =====================================
// Phase1クリア判定
// =====================================

void AphaseManager::CheckPhase1Clear()
{
	if (bIsRespawning)
		return;

	if (!bHasPhase1Minions)
		return;

	if (!AreAllMinionsDead(Phase1Minions))
		return;

	// 最終フェーズなら戦闘終了
	if (TryFinishBattle(EBossPhase::Phase1))
		return;

	// 次のフェーズへ
	StartPhase2();
}

// =====================================
// Phase2クリア判定
// =====================================

void AphaseManager::CheckPhase2Clear()
{
	if (bIsRespawning)
		return;

	if (!bHasPhase2Minions)
		return;

	if (!AreAllMinionsDead(Phase2Minions))
		return;

	// 最終フェーズなら戦闘終了
	if (TryFinishBattle(EBossPhase::Phase2))
		return;

	StartPhase3();
}

// =====================================
// Phase3クリア判定
// =====================================

void AphaseManager::CheckPhase3Clear()
{
	if (bIsRespawning)
		return;

	if (!bHasPhase3Minions)
		return;

	if (!AreAllMinionsDead(Phase3Minions))
		return;

	// 最終フェーズなら戦闘終了
	if (TryFinishBattle(EBossPhase::Phase3))
		return;

	StartBossPhase1();
}

// =====================================
// ボスクリア判定
// =====================================

void AphaseManager::CheckBossPhase1Clear()
{
	if (bIsRespawning)
		return;

	// スポーン失敗時は進めない
	if (!bBossSpawnSucceeded)
		return;

	// ボスが存在している場合
	if (IsValid(BossActor))
		return;

	bBossSpawnSucceeded = false;

	// ボス撃破SE
	if (BossDefeatSE)
	{
		UGameplayStatics::PlaySound2D(
			this, BossDefeatSE);
	}

	// 最終フェーズなら戦闘終了
	if (TryFinishBattle(EBossPhase::BossPhase1))
		return;

	// 従来のボスフェーズ移行
	CurrentPhase = EBossPhase::BossPhase2;
}

// =====================================
// Phase1 → Phase2
// =====================================

void AphaseManager::StartPhase2()
{
	if (!IsInBattle())
		return;

	if (CurrentPhase != EBossPhase::Phase1)
		return;

	CurrentPhase = EBossPhase::Phase2;

	SpawnPhase2Minions();
}

// =====================================
// Phase2 → Phase3
// =====================================

void AphaseManager::StartPhase3()
{
	if (!IsInBattle())
		return;

	if (CurrentPhase != EBossPhase::Phase2)
		return;

	CurrentPhase = EBossPhase::Phase3;

	SpawnPhase3Minions();
}

// =====================================
// Phase3 → BossPhase1
// =====================================

void AphaseManager::StartBossPhase1()
{
	if (!IsInBattle())
		return;

	if (CurrentPhase != EBossPhase::Phase3)
		return;

	CurrentPhase = EBossPhase::BossPhase1;

	SpawnBossPhase1();

	if (bBossSpawnSucceeded)
	{
		PlayPhaseBGM(BossPhase1BGM);
	}
}

// =====================================
// 現在のフェーズの敵をリスポーン
// =====================================

void AphaseManager::RespawnCurrentPhaseMinions()
{
	if (!IsInBattle())
		return;

	// Phase1
	if (CurrentPhase == EBossPhase::Phase1)
	{
		for (ACharacter* Minion : Phase1Minions)
		{
			if (IsValid(Minion))
			{
				Minion->Destroy();
			}
		}

		Phase1Minions.Empty();

		FindPhase1Minions();

		return;
	}

	// Phase2
	if (CurrentPhase == EBossPhase::Phase2)
	{
		for (ACharacter* Minion : Phase2Minions)
		{
			if (IsValid(Minion))
			{
				Minion->Destroy();
			}
		}

		Phase2Minions.Empty();

		SpawnPhase2Minions();

		return;
	}

	// Phase3
	if (CurrentPhase == EBossPhase::Phase3)
	{
		for (ACharacter* Minion : Phase3Minions)
		{
			if (IsValid(Minion))
			{
				Minion->Destroy();
			}
		}

		Phase3Minions.Empty();

		SpawnPhase3Minions();

		return;
	}

	// ボス
	if (CurrentPhase == EBossPhase::BossPhase1)
	{
		if (IsValid(BossActor))
		{
			BossActor->Destroy();
		}

		BossActor = nullptr;

		bBossSpawnSucceeded = false;

		SpawnBossPhase1();
	}
}

// =====================================
// リスポーン位置取得
// =====================================

FTransform AphaseManager::GetRespawnTransform() const
{
	switch (CurrentPhase)
	{
	case EBossPhase::Phase1:

		return Phase1RespawnTransform;

	case EBossPhase::Phase2:

		return Phase2RespawnTransform;

	case EBossPhase::Phase3:

		return Phase3RespawnTransform;

	case EBossPhase::BossPhase1:

		return BossPhase1RespawnTransform;

	default:

		return Phase1RespawnTransform;
	}
}

// =====================================
// リスポーン中フラグ設定
// =====================================

void AphaseManager::SetRespawning(bool bRespawning)
{
	bIsRespawning = bRespawning;
}

// =====================================
// BGM再生
// =====================================

void AphaseManager::PlayPhaseBGM(USoundBase* Sound)
{
	if (!Sound)
		return;

	UGameplayStatics::PlaySound2D(
		this, Sound);
}

// =====================================
// 金太郎スキル状態の設定
// =====================================

void AphaseManager::SetKintaroSkillActive(bool bActive)
{
	bKintaroSkillActive = bActive;

	// プレイヤーのタグを設定
	if (APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(
			GetWorld(), 0))
	{
		if (bActive)
		{
			PlayerPawn->Tags.AddUnique(
				FName("KintaroActive"));
		}
		else
		{
			PlayerPawn->Tags.Remove(
				FName("KintaroActive"));
		}
	}

	// 現在存在する通常Minionを取得
	TArray<AActor*> MinionActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		AMinionsCharacter::StaticClass(),
		MinionActors);

	for (AActor* Actor : MinionActors)
	{
		if (AMinionsCharacter* Minion =
			Cast<AMinionsCharacter>(Actor))
		{
			ApplyKintaroSkillToMinion(Minion);
		}
	}

	// 既存タイマー解除
	GetWorldTimerManager().ClearTimer(
		KintaroSkillTimerHandle);

	// 有効化した場合
	if (bActive)
	{
		GetWorldTimerManager().SetTimer(
			KintaroSkillTimerHandle,
			this,
			&AphaseManager::EndKintaroSkill,
			15.0f,
			false);
	}
}

// =====================================
// 金太郎スキル終了
// =====================================

void AphaseManager::EndKintaroSkill()
{
	SetKintaroSkillActive(false);
}

// =====================================
// 敵に金太郎スキルを反映
// =====================================

void AphaseManager::ApplyKintaroSkillToMinion(
	ACharacter* Character)
{
	if (!IsValid(Character))
		return;

	AMinionsCharacter* Minion =
		Cast<AMinionsCharacter>(Character);

	if (!IsValid(Minion))
		return;

	Minion->SetKintaroSkillActive(
		bKintaroSkillActive);

	// 金太郎専用敵
	if (Minion->bKintaroOnlyEnemy)
	{
		Minion->SetCanTakeDamage(
			bKintaroSkillActive);

		Minion->SetCanSpawnOrb(
			bKintaroSkillActive);
	}
}
