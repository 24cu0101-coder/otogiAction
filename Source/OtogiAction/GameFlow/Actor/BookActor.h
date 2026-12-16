// 担当：飯島

//タイトル画面で使用するBookActor
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeometryCacheComponent.h"
#include "TimerManager.h"
#include "BookActor.generated.h"

// 本のアニメーション再生終了を外部に知らせるイベント
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBookOpenedDelegate);

UCLASS()
class OTOGIACTION_API ABookActor : public AActor
{
	GENERATED_BODY()

public:
	//コンストラクタ
	ABookActor();

protected:
	//スポーンしたときに処理される
	virtual void BeginPlay() override;

public:
	// 毎フレーム処理される
	virtual void Tick(float DeltaTime) override;

	// ルート
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootComp;

	// アニメーションの再生速度（1.0が通常、2.0で2倍速、0.5で半分の速さ）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Book", meta = (ClampMin = "0.01"))
	float PlayRate = 1.0f;

	// 本のアニメーション用ジオメトリキャッシュ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UGeometryCacheComponent* BookGeometryCache;

	// 本が開ききったときに呼ばれるイベント
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBookOpenedDelegate OnBookOpened;

	// 本を開く関数
	UFUNCTION(BlueprintCallable, Category = "Book")
	void OpenBook();

private:
	// アニメーション完了時に呼ばれる関数
	void HandleGeometryCacheFinished();

	FTimerHandle PlaybackTimerHandle;
};