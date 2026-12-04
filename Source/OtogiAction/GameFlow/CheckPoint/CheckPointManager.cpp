//担当：飯島
//チェックポイントの管理クラス

#include "CheckPointManager.h"
#include "Components/SceneComponent.h"

//コンストラクタ
ACheckPointManager::ACheckPointManager()
{
    //Tick無効化
 	PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

}

//チェックポイントの更新
void ACheckPointManager::SetCheckPoint(FName CheckPointID, const FTransform& RespawnTransform)
{
    //IDの更新
    CurrentCheckPointID = CheckPointID;

    //座標の更新
    CurrentRespawnTransform = RespawnTransform;

    //CheckPointTrue
    bHasCheckPoint = true;

}





