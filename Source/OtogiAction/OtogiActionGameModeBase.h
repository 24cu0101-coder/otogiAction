#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OtogiAction/minions/MinionsCharacter.h"
#include "OtogiActionGameModeBase.generated.h"

//前方宣言
class ACheckPointManager;

UCLASS()
class OTOGIACTION_API AOtogiActionGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:

	// コンストラクタ
	AOtogiActionGameModeBase();

	// チェックポイントの更新
	UFUNCTION(BlueprintCallable, Category = "GameMode")
	void SetCheckPoint(FTransform NewTransform);

	// チェックポイントの更新
	void ActivateCheckpoint(FName CheckpointId,const FTransform& RespawnTransform);

	// プレイヤーの復活処理
	UFUNCTION(BlueprintCallable, Category = "GameMode")
	void RespawmPlayer(AController* TargetController);

	// シーン遷移
	UFUNCTION(BlueprintCallable, Category = "GameMode")
	void ChangeLevel(FName LevelName);

	// CheckpointManagerの取得
	UFUNCTION(BlueprintPure, Category = "Checkpoint")
	ACheckPointManager* GetCheckPointManager() const
	{
		return CheckPointManager.Get();
	}

protected:

	virtual void BeginPlay() override;


private:

	// CheckpointManagerの取得・生成
	ACheckPointManager* GetOrCreateCheckpointManager();

	// チェックポイント管理クラス
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	TObjectPtr<ACheckPointManager> CheckPointManager;

	// リスポーン時に使用するプレイヤー
	UPROPERTY(EditAnywhere, Category = "Player")
	TSubclassOf<APawn> RespawnPlayerClass;
};