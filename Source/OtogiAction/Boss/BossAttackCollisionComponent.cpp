//
// 髙山
//

#include "BossAttackCollisionComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"

UBossAttackCollisionComponent::UBossAttackCollisionComponent()
{

	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UBossAttackCollisionComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* OwnerActor = GetOwner();

	if (!OwnerActor) return;

	// オーナーのカプセルコリジョンを配列で取得
	TArray<UCapsuleComponent*> Capsules;
	OwnerActor->GetComponents<UCapsuleComponent>(Capsules);

	// カプセルコリジョンの配列から攻撃の判定のコリジョンを探す
	for (UCapsuleComponent* Cap : Capsules)
	{
		if (Cap && Cap->GetFName() == WeaponCollisionName)
		{
			WeaponCapsuleCollision = Cap;
			break;
		}
	}

	// 武器のカプセルコリジョンがあったら
	if (WeaponCapsuleCollision)
	{
		// 攻撃判定はOFF
		WeaponCapsuleCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		// 接触イベントをバインド
		WeaponCapsuleCollision->OnComponentBeginOverlap.AddDynamic(this, &UBossAttackCollisionComponent::OnWeaponOverlapBegin);	
	}

	// ...
	
}

void UBossAttackCollisionComponent::SetWeaponCollisionVisible(bool visible)
{


	if (!WeaponCapsuleCollision)
	{
		return;
	}


	// 判定を発生させる
	if (visible)
	{
		// 配列リセット
		HitActors.Empty();
		// 判定を発生させる
		WeaponCapsuleCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		UE_LOG(LogTemp, Warning, TEXT("【UBossAttackCollisionComponent.cpp】:sssss"));

	}

	else
	{
		WeaponCapsuleCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		UE_LOG(LogTemp, Warning, TEXT("【UBossAttackCollisionComponent.cpp】:ttttt"));

	}

}

//
void UBossAttackCollisionComponent::OnWeaponOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 
	if (!OtherActor || OtherActor == GetOwner()) return;

	// 攻撃ですでにダメージを与えているなら無視
	if (HitActors.Contains(OtherActor)) return;


	if (OtherActor->IsA(APlayerCharacter::StaticClass()))
	{
		HitActors.Add(OtherActor);

		AController* InstigatorController = nullptr;
		if (APawn* OwnerPawn = Cast<APawn>(GetOwner()))
		{
			InstigatorController = OwnerPawn->GetController();
		}

		UGameplayStatics::ApplyDamage(
			OtherActor, 20, InstigatorController,
			GetOwner(), UDamageType::StaticClass()
		);
	}
}

// Called every frame
void UBossAttackCollisionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

