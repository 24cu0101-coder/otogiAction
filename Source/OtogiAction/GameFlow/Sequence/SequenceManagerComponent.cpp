// Fill out your copyright notice in the Description page of Project Settings.


#include "SequenceManagerComponent.h"

// Sets default values for this component's properties
USequenceManagerComponent::USequenceManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void USequenceManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("SequenceManager Start"));
}


