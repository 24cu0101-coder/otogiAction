//担当：飯島
//レベル上に配置するチェックポイント

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckPointActor.generated.h"

//前方宣言
class UBoxComponent;
class UArrowComponent;

UCLASS()
class OTOGIACTION_API ACheckPointActor : public AActor
{
	GENERATED_BODY()
	
public:	
	//コンストラクタ
	ACheckPointActor();

protected:
	//ゲーム開始時に生成
	virtual void BeginPlay() override;

private:
	//プレイヤーとの接触判定
	UFUNCTION()
	void OnTriggerBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// チェックポイントの判定範囲
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	TObjectPtr<UBoxComponent> TriggerBox;

	// リスポーン地点
	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	TObjectPtr<UArrowComponent> RespawnPoint;

	// チェックポイントの識別ID
	UPROPERTY(EditInstanceOnly, Category = "Checkpoint")
	FName CheckpointId = NAME_None;
};
