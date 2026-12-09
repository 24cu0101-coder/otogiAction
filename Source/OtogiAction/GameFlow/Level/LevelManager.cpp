// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelManager.h"

// Sets default values
ALevelManager::ALevelManager()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	//コンポーネントの生成
	SequenceManagerComp = CreateDefaultSubobject<USequenceManagerComponent>(TEXT("SequenceManagerComponent"));

}

// Called when the game starts or when spawned
void ALevelManager::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(LogTemp, Log, TEXT("LevelManager Start"));
}

