// Fill out your copyright notice in the Description page of Project Settings.


#include "BossBaseAttackComponent.h"
#include "GameFramework/Character.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "AnimNodes/AnimNode_RandomPlayer.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

// Sets default values for this component's properties
UBossBaseAttackComponent::UBossBaseAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UBossBaseAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void UBossBaseAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//攻撃開始関数
void UBossBaseAttackComponent::StartAttack_Implementation()
{
	bIsAttacking = true;
}

//攻撃終了関数
void UBossBaseAttackComponent::EndAttack_Implementation()
{
	bIsAttacking = false;

	//BT Taskなどの待機側に攻撃完了を通知
	OnAttackEnded.Broadcast();
}

//モンタージュ再生関数
bool UBossBaseAttackComponent::PlayAttackMontage(UAnimMontage* MontageToPlay, float PlayRate, FName StartSectionName)
{
	//モンタージュが再生されていなければ実行
	if (!MontageToPlay)
	{
		return false;
	}

	//
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
		{
			const float Duration = AnimInstance->Montage_Play(MontageToPlay, PlayRate);
			if (Duration > 0.f)
			{
				//再生したモンタージュを保存
				CurrentPlayingMontage = MontageToPlay;
				
				if (StartSectionName != NAME_None)
				{
					AnimInstance->Montage_JumpToSection(StartSectionName, MontageToPlay);
				}

				//モンタージュ終了時に OnMontageEndedCallback が呼ばれるようにバインドする
				FOnMontageEnded EndDelegate;
				EndDelegate.BindUObject(this, &UBossBaseAttackComponent::OnMontageEndedCallback);
				AnimInstance->Montage_SetEndDelegate(EndDelegate, MontageToPlay);
				return true;
			}
		}
	}
	return false;
}

//ボーンからエフェクトを発生させる関数
UNiagaraComponent* UBossBaseAttackComponent::SpawnAttackEffectAtBone(UNiagaraSystem* EffectSystem, FName BoneName, bool bAttach, FVector LocationOffset, FRotator RotationOffset)
{
	if (!EffectSystem)
	{
		return nullptr;
	}

	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		if (USkeletalMeshComponent* MeshComp = OwnerCharacter->GetMesh())
		{
			// 指定されたボーン（またはソケット）が存在するかチェック
			if (!MeshComp->DoesSocketExist(BoneName))
			{
				UE_LOG(LogTemp, Warning, TEXT("SpawnAttackEffectAtBone: Bone or Socket '%s' does not exist on %s"),
					*BoneName.ToString(), *OwnerCharacter->GetName());
				return nullptr;
			}

			if (bAttach)
			{
				// ボーンにアタッチして追従させる（チャージエフェクトなど）
				return UNiagaraFunctionLibrary::SpawnSystemAttached(
					EffectSystem,
					MeshComp,
					BoneName,
					LocationOffset,
					RotationOffset,
					EAttachLocation::KeepRelativeOffset,
					true
				);
			}
			else
			{
				// その場のワールド座標に発生させる（発射時のマズルフラッシュや衝撃波など）
				const FTransform SocketTransform = MeshComp->GetSocketTransform(BoneName, RTS_World);
				const FVector SpawnLocation = SocketTransform.TransformPosition(LocationOffset);
				const FRotator SpawnRotation = (SocketTransform.GetRotation() * RotationOffset.Quaternion()).Rotator();

				return UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					GetWorld(),
					EffectSystem,
					SpawnLocation,
					SpawnRotation,
					FVector(1.0f),
					true
				);
			}
		}
	}

	return nullptr;
}

//モンタージュ終了時のコールバック
void UBossBaseAttackComponent::OnMontageEndedCallback(UAnimMontage* Montage, bool bInterrupted)
{	
	//最後に保存されたモンタージュが終わったら EndAttack を呼ぶ
	if (Montage == CurrentPlayingMontage && bIsAttacking)
	{
		CurrentPlayingMontage = nullptr;
		EndAttack();
	}
}

