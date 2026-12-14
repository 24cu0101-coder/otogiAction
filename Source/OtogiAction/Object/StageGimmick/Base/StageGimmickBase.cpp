//担当：飯島
//ステージギミック野処理の共通処理の基底クラス

#include "StageGimmickBase.h"

//コンストラクタ
AStageGimmickBase::AStageGimmickBase()
{
 	PrimaryActorTick.bCanEverTick = false;
}

//ゲーム開始時
void AStageGimmickBase::BeginPlay()
{
	Super::BeginPlay();

    //自動発動
    if (bAutoActivate)
    {
        ActivateGimmick();
    }
	
}

//ギミックの発動
void AStageGimmickBase::ActivateGimmick()
{
    //発動中なら処理しない
    if (bIsActive)
    {
        return;
    }

    bIsActive = true;

    OnActivate();
}

//ギミックの停止
void AStageGimmickBase::DeactivateGimmick()
{
    //停止中なら処理しない
    if (!bIsActive) return;

    bIsActive = false;

    OnDeactivate();
}

//ギミックのリセット
void AStageGimmickBase::ResetGimmick()
{
    //発動中なら停止する
    DeactivateGimmick();

    //初期状態へ戻す
    OnReset();

    //自動発動設定なら再発動する
    if (bAutoActivate)
    {
        ActivateGimmick();
    }
}

//各ギミック固有の発動処理
void AStageGimmickBase::OnActivate()
{
}

//各ギミック固有の停止処理
void AStageGimmickBase::OnDeactivate()
{
}

//各ギミック固有のリセット処理
void AStageGimmickBase::OnReset()
{
}

