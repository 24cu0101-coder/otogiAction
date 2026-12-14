//担当：飯島
//ステージギミック野処理の共通処理の基底クラス

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StageGimmickBase.generated.h"

UCLASS()
class OTOGIACTION_API AStageGimmickBase : public AActor
{
	GENERATED_BODY()
	
public:	
	//コンストラクタ
	AStageGimmickBase();

	//ギミック発動
	UFUNCTION(BlueprintCallable, Category = "StageGimmick")
	void ActivateGimmick();

	//ギミック停止
	UFUNCTION(BlueprintCallable, Category = "StageGimmick")
	void DeactivateGimmick();


	//ギミックリセット
	UFUNCTION(BlueprintCallable, Category = "StageGimmick")
	void ResetGimmick();


	//ギミック発動中か？
	UFUNCTION(BlueprintPure, Category = "StageGimmick")
	bool IsGimmickActive() const
	{
		return bIsActive;
	}


protected:
	//生成されたら呼ばれる処理
	virtual void BeginPlay() override;

	//各ギミック固有の発動処理
	virtual void OnActivate();

	//各ギミック固有の停止処理
	virtual void OnDeactivate();

	//各ギミック固有のリセット処理
	virtual void OnReset();

	// ゲーム開始時に自動で発動するか
	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "StageGimmick|Setting")
	bool bAutoActivate = false;

private:

	// 現在発動中か
	UPROPERTY(VisibleInstanceOnly, Category = "StageGimmick|State")
	bool bIsActive = false;

};
