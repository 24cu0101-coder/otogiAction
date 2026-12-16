// Fill out your copyright notice in the Description page of Project Settings.

#include "BookActor.h"

//コンストラクタ
ABookActor::ABookActor()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComp);

	// ジオメトリキャッシュの生成とアタッチ
	BookGeometryCache = CreateDefaultSubobject<UGeometryCacheComponent>(TEXT("BookGeometryCache"));
	BookGeometryCache->SetupAttachment(RootComp);

	// 勝手にループしないように設定
	BookGeometryCache->SetLooping(false);
}

// Called when the game starts or when spawned
void ABookActor::BeginPlay()
{
	Super::BeginPlay();

	if (BookGeometryCache)
	{
		// 開始時は0秒目で停止させておく
		BookGeometryCache->Stop();
	}
}

//毎フレーム処理される
void ABookActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABookActor::OpenBook()
{
	if (!BookGeometryCache)
	{
		HandleGeometryCacheFinished();
		return;
	}

	// 先に再生を開始する
	BookGeometryCache->PlayFromStart();

	// 再生開後に再生速度を設定する
	BookGeometryCache->SetPlaybackSpeed(PlayRate);

	// ジオメトリキャッシュの総再生時間 ÷ 再生速度 で実際の待ち時間を計算
	const float SafePlayRate = FMath::Max(PlayRate, 0.01f);
	const float ActualDuration = BookGeometryCache->GetDuration() / SafePlayRate;

	if (ActualDuration > 0.0f)
	{
		GetWorldTimerManager().SetTimer(
			PlaybackTimerHandle,
			this,
			&ABookActor::HandleGeometryCacheFinished,
			ActualDuration,
			false
		);
	}
	else
	{
		HandleGeometryCacheFinished();
	}
}
void ABookActor::HandleGeometryCacheFinished()
{
	// TitleManager側に再生終了を通知
	OnBookOpened.Broadcast();
}