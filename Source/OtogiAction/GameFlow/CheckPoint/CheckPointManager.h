//担当：飯島
//チェックポイントの管理クラス

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckPointManager.generated.h"


UCLASS()
class OTOGIACTION_API ACheckPointManager : public AActor
{
	GENERATED_BODY()
	
public:	
	//コンストラクタ
	ACheckPointManager();

	//チェックポイントの更新
	void SetCheckPoint(FName CheckPointID, const FTransform& RespawnTransform);

	//チェックポイントが設定されているか
	bool HasCheckPoint()const
	{
		return bHasCheckPoint;
	}

	//現在のチェックポイントIDの取得
	FName GetCurrentCheckPointID() const
	{
		return CurrentCheckPointID;
	}

	//リスポーン座標の取得
	FTransform GetRespawnTransform() const
	{
		return CurrentRespawnTransform;
	}

private:
	//現在のチェックポイントID
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	FName CurrentCheckPointID = NAME_None;

	//現在のリスポーン座標
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	FTransform CurrentRespawnTransform = FTransform::Identity;

	//チェックポイントが設定されているか？
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	bool bHasCheckPoint = false;
};
