// Fill out your copyright notice in the Description page of Project Settings.


#include "BossRotateComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UBossRotateComponent::UBossRotateComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UBossRotateComponent::SetTrackingEnabled(bool bEnabled)
{
	bIsTracking = bEnabled;
	SetComponentTickEnabled(bEnabled);
}

void UBossRotateComponent::SetTargetActor(AActor* NewTarget)
{
	TargetActor = NewTarget;
}

bool UBossRotateComponent::StepRotateTowards(AActor* Target, float DeltaTime, float AcceptableAngleDeg)
{
	AActor* Owner = GetOwner();
	if (!IsValid(Owner) || !IsValid(Target))
	{
		return false;
	}

	FVector Direction = Target->GetActorLocation() - Owner->GetActorLocation();
	Direction.Z = 0.0f;
	if (Direction.IsNearlyZero())
	{
		return true;
	}

	const FRotator CurrentRot = Owner->GetActorRotation();
	const float TargetYaw = Direction.Rotation().Yaw;
	const FRotator TargetRot(CurrentRot.Pitch, TargetYaw, CurrentRot.Roll);

	const FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, DeltaTime, RotationSpeed);
	Owner->SetActorRotation(NewRot);

	// 更新後の角度差を -180〜180 度に正規化して判定
	const float AngleDiff = FMath::Abs(FMath::FindDeltaAngleDegrees(NewRot.Yaw, TargetYaw));
	return AngleDiff <= AcceptableAngleDeg;
}

bool UBossRotateComponent::IsFacingTarget(AActor* Target, float AcceptableAngleDeg) const
{
	AActor* Owner = GetOwner();
	if (!IsValid(Owner) || !IsValid(Target))
	{
		return false;
	}

	FVector Direction = Target->GetActorLocation() - Owner->GetActorLocation();
	Direction.Z = 0.0f;
	if (Direction.IsNearlyZero())
	{
		return true;
	}

	const float AngleDiff = FMath::Abs(
		FMath::FindDeltaAngleDegrees(Owner->GetActorRotation().Yaw, Direction.Rotation().Yaw)
	);
	return AngleDiff <= AcceptableAngleDeg;
}


// Called when the game starts
void UBossRotateComponent::BeginPlay()
{
	Super::BeginPlay();

	// ターゲットが未指定ならプレイヤーのPawnを取得
	if (!IsValid(TargetActor))
	{
		TargetActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	}

	SetComponentTickEnabled(bIsTracking);
}


// Called every frame
void UBossRotateComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* Owner = GetOwner();
	if (!IsValid(Owner) || !IsValid(TargetActor))
	{
		return;
	}

	// 水平方向（XY平面）のベクトルのみを計算し、高低差による傾き（Pitch/Roll）を防ぐ
	FVector Direction = TargetActor->GetActorLocation() - Owner->GetActorLocation();
	Direction.Z = 0.0f;

	if (Direction.IsNearlyZero())
	{
		return;
	}

	const FRotator CurrentRot = Owner->GetActorRotation();
	const FRotator TargetRot(CurrentRot.Pitch, Direction.Rotation().Yaw, CurrentRot.Roll);

	// 現在の向きから目標の向きへ滑らかに補間
	const FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, DeltaTime, RotationSpeed);
	Owner->SetActorRotation(NewRot);
}

