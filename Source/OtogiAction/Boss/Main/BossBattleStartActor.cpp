// Fill out your copyright notice in the Description page of Project Settings.


#include "BossBattleStartActor.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequence.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "../Main/BossCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABossBattleStartActor::ABossBattleStartActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
}

// Called when the game starts or when spawned
void ABossBattleStartActor::BeginPlay()
{
	Super::BeginPlay();
	
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ABossBattleStartActor::OnOverlapBegin);

	// まだ設定されていなければ、レベル上のABossCharacterを自動取得
	if (!TargetBoss)
	{
		TargetBoss = Cast<ABossCharacter>(
			UGameplayStatics::GetActorOfClass(GetWorld(), ABossCharacter::StaticClass())
		);
	}
}

// Called every frame
void ABossBattleStartActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABossBattleStartActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasTriggered || !OtherActor)
	{
		return;
	}

	APawn* OverlappedPawn = Cast<APawn>(OtherActor);
	if (OverlappedPawn && OverlappedPawn->IsPlayerControlled())
	{
		bHasTriggered = true;
		CachedPlayerPawn = OverlappedPawn;

		// プレイヤーの操作をロック
		if (APlayerController* PC = Cast<APlayerController>(CachedPlayerPawn->GetController()))
		{
			CachedPlayerPawn->DisableInput(PC);
		}

		// レベルシーケンス再生
		if (BossIntroSequence)
		{
			FMovieSceneSequencePlaybackSettings PlaybackSettings;
			ALevelSequenceActor* OutActor = nullptr;

			SequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
				GetWorld(),
				BossIntroSequence,
				PlaybackSettings,
				OutActor
			);

			if (SequencePlayer)
			{
				SequencePlayer->OnFinished.AddDynamic(this, &ABossBattleStartActor::OnSequenceFinished);
				SequencePlayer->Play();
				return;
			}
		}

		// シーケンス未設定時はそのまま戦闘開始
		OnSequenceFinished();
	}
}

void ABossBattleStartActor::OnSequenceFinished()
{
	// プレイヤーの操作ロック解除
	if (CachedPlayerPawn)
	{
		if (APlayerController* PC = Cast<APlayerController>(CachedPlayerPawn->GetController()))
		{
			CachedPlayerPawn->EnableInput(PC);
		}
	}

	// ボスのAIとHPゲージを起動
	if (TargetBoss)
	{
		TargetBoss->StartBossBattle();
	}
}


