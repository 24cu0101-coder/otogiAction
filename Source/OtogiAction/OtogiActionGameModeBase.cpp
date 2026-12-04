// Fill out your copyright notice in the Description page of Project Settings.

#include "OtogiActionGameModeBase.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

#include "OtogiAction/Orb/OrbActor.h"
#include "EngineUtils.h"

#include "GameFlow/Checkpoint/CheckpointManager.h"
#include "GameFramework/PlayerController.h"

#include "OtogiAction/phase/phaseManager.h"


// コンストラクタ
AOtogiActionGameModeBase::AOtogiActionGameModeBase()
{
}


// ゲーム開始時
void AOtogiActionGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	//Checkポイントマネージャーの生成
	ACheckPointManager* Manager = GetOrCreateCheckpointManager();

	if (!Manager) return;

	//もうチェックポイントが設定されて入れば初期位置で上書きしない
	if (Manager->HasCheckPoint())return;

	//ゲーム開始直後のプレイヤーの位置を保存
	APlayerController* PC = GetWorld()->GetFirstPlayerController();

	if (PC && PC->GetPawn())
	{
		Manager->SetCheckPoint(NAME_None, PC->GetPawn()->GetActorTransform());
	}

	
}

ACheckPointManager* AOtogiActionGameModeBase::GetOrCreateCheckpointManager()
{
	// 既に生成されている場合
	if (IsValid(CheckPointManager))
	{
		return CheckPointManager.Get();
	}

	// CheckpointManagerの生成
	CheckPointManager = GetWorld()->SpawnActor<ACheckPointManager>();

	return CheckPointManager.Get();
}


// チェックポイント更新
void AOtogiActionGameModeBase::SetCheckPoint(FTransform NewTransform)
{
	ActivateCheckpoint(NAME_None,NewTransform);
}

//チェックポイントの更新
void AOtogiActionGameModeBase::ActivateCheckpoint(FName CheckpointId, const FTransform& RespawnTransform)
{
	ACheckPointManager* Manager = GetOrCreateCheckpointManager();

	if (!Manager) return;

	Manager->SetCheckPoint(CheckpointId, RespawnTransform);
}


// プレイヤー復活
void AOtogiActionGameModeBase::RespawmPlayer(AController* TargetController)
{
	if (!TargetController)
	{
		return;
	}

	// PhaseManager取得

	AphaseManager* PhaseManager =
		Cast<AphaseManager>(
			UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AphaseManager::StaticClass()
			)
		);

	// リスポーン開始

	if (PhaseManager)
	{
		PhaseManager->SetRespawning(true);
	}

	// 現在のプレイヤーを削除

	APawn* OldPawn = TargetController->GetPawn();

	if (OldPawn)
	{
		OldPawn->Destroy();
	}

	// 現在のフェーズの敵を復活

	if (PhaseManager)
	{
		PhaseManager->RespawnCurrentPhaseMinions();
	}

	// レベル内に残っているOrbをすべて削除
	for (TActorIterator<AOrbActor> It(GetWorld()); It; ++It)
	{
		It->Destroy();
	}

	// リスポーン座標
	FTransform RespawnTransform = FTransform::Identity;

	// チェックポイントが設定されている場合
	if (IsValid(CheckPointManager) &&
		CheckPointManager->HasCheckPoint())
	{
		RespawnTransform =
			CheckPointManager->GetRespawnTransform();
	}
	else
	{
		// チェックポイントが存在しない場合はPlayerStart
		AActor* PlayerStart =
			FindPlayerStart(TargetController);

		if (!PlayerStart)
		{
			UE_LOG(
				LogTemp,
				Error,
				TEXT("Respawn Point is NOT found!")
			);

			return;
		}

		RespawnTransform =
			PlayerStart->GetActorTransform();
	}

	// プレイヤー生成

	FActorSpawnParameters SpawnParams;

	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	if (RespawnPlayerClass)
	{
		APawn* NewPawn =
			GetWorld()->SpawnActor<APawn>(
				RespawnPlayerClass,
				RespawnTransform,
				SpawnParams
			);

		if (NewPawn)
		{
			TargetController->Possess(NewPawn);

			UE_LOG(
				LogTemp,
				Warning,
				TEXT("===== NEW PLAYER RESPAWNED =====")
			);
		}
	}
	else
	{
		UE_LOG(
			LogTemp,
			Error,
			TEXT("RespawnPlayerClass is NOT set!")
		);
	}
	// リスポーン終了

	if (PhaseManager)
	{
		PhaseManager->SetRespawning(false);
	}
}


// シーン遷移
void AOtogiActionGameModeBase::ChangeLevel(FName LevelName)
{
	if (!LevelName.IsNone())
	{
		UGameplayStatics::OpenLevel(
			this,
			LevelName
		);
	}
}