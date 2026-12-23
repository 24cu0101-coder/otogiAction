// Fill out your copyright notice in the Description page of Project Settings.


#include "SphereCollisionComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/OverlapResult.h"
#include "../../PlayerCharacter/PlayerCharacter.h"
#include "../../HitStopComponent.h"
#include "../UHitReactionBaseComponent.h"
#include "../../Component/Audio/BGMManager.h"
#include "Sound/SoundBase.h"
#include "OtogiAction/PlayerCharacter/PlayerComponent/StrongAttack/IaiAttackComponent.h"
#include "OtogiAction/Object/yagura/yaguraActor.h"


// Sets default values for this component's properties
USphereCollisionComponent::USphereCollisionComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}



// Called when the game starts
void USphereCollisionComponent::BeginPlay()
{
	Super::BeginPlay();
	m_iaiAttackFlag = false;


	// ...

	//親クラス取得
}


// Called every frame
void USphereCollisionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


void USphereCollisionComponent::ExcuteAreaAttack(float Radius, FName TargetTag, float Damage, float StunPoint, float HitStopDuration, float HitStopTimeScale, float ForwardOffset, float SideOffset, USoundBase* HitSound, bool IsVisible)
{
	//コンポーネントの親クラスを取得
	AActor* Owner = GetOwner();
	if (!Owner) return;

	m_iaiAttack = Owner->FindComponentByClass<UIaiAttackComponent>();

	if (m_iaiAttack)
	{
		Damage *= m_iaiAttack->GetChargeDamage();
	}

	// 自身の現在位置
	FVector Center = Owner->GetActorLocation();
	//判定を前後左右に動かす
	Center += Owner->GetActorForwardVector() * ForwardOffset;
	Center += Owner->GetActorRightVector() * SideOffset;

	//球の大きさを指定
	HitCollisionShape = FCollisionShape::MakeSphere(Radius);

	// 検索対象のオブジェクトタイプ（PawnとWorldDynamic）
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectQueryParams.AddObjectTypesToQuery(ECC_WorldDynamic);

	// クエリ設定（攻撃の実行者自身は無視する）
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);

	//当たったオブジェクトを入れる配列
	TArray<FOverlapResult> OverlapResults;

	// 範囲内のオブジェクトをスキャン
	bool bHasOverlap = GetWorld()->OverlapMultiByObjectType(
		OverlapResults,     //当たったオブジェクト
		Center,             //コリジョンの中心
		FQuat::Identity,    //回転
		ObjectQueryParams,  //検索対象のオブジェクト
		HitCollisionShape,    //判定をとる形
		QueryParams         //無視するオブジェクト
	);

	if (bHasOverlap)
	{
		// 重複して同じアクターにダメージを与えないよう、すでにダメージを与えたアクターを記憶する配列
		TArray<AActor*> DamagedActors;

		for (const FOverlapResult& Result : OverlapResults)
		{
			AActor* OverlappedActor = Result.GetActor();

			// アクターが存在し、指定のタグを持っており、まだダメージを与えていない場合
			// 攻撃対象が存在するか
			if (!OverlappedActor)
			{
				continue;
			}

			// 矢倉への攻撃判定（プレイヤーのみ）
			if (Owner->IsA(APlayerCharacter::StaticClass()))
			{
				if (AyaguraActor* Tower = Cast<AyaguraActor>(OverlappedActor))
				{
					if (!DamagedActors.Contains(OverlappedActor))
					{
						Tower->TakeTowerDamage(Damage);
						DamagedActors.Add(OverlappedActor);
					}

					continue;
				}
			}

			// 敵が攻撃している場合は、プレイヤー以外を無視
			if (Owner->IsA(AMinionsCharacter::StaticClass()))
			{
				if (!OverlappedActor->IsA(APlayerCharacter::StaticClass()))
				{
					continue;
				}
			}

			// 指定タグを持ち、まだダメージを受けていない場合
			if (OverlappedActor->ActorHasTag(TargetTag)
				&& !DamagedActors.Contains(OverlappedActor))
			{
				UGameplayStatics::ApplyDamage(
					OverlappedActor,
					Damage,
					Owner->GetInstigatorController(),
					Owner,
					UDamageType::StaticClass()
				);


				//ヒットリアクションとスタン値の加算
				if (UUHitReactionBaseComponent* HitReaction = OverlappedActor->FindComponentByClass<UUHitReactionBaseComponent>())
				{
					//スタン値の加算
					HitReaction->AddStunPoint(StunPoint);
				}

				//ヒットストップ
				if (APlayerCharacter* Player = Cast<APlayerCharacter>(Owner))
				{
					if (UHitStopComponent* HitStop = Player->GetHitStopComponent())
					{
						HitStop->TriggerHitStop(Player, OverlappedActor, HitStopDuration, HitStopTimeScale);
					}

				}

				//ヒットサウンド再生
				if (HitSound)
				{
					if (USoundManagerComponent* SoundManager = GetOwner()->FindComponentByClass<USoundManagerComponent>())
					{
						SoundManager->PlaySound(HitSound);
					}
				}

				if (IsVisible)
				{
					//デバッグ用の表示
					DrawDebugSphere(
						GetWorld(),
						Center,
						Radius,
						16,							//球の滑らかさ
						FColor::Red,                // 赤色で描画
						false,                      // ずっと残さない
						1.0f,                       // 2秒間表示
						0,
						.5f                        // 線の太さ
					);
				}
				// 二重ヒット防止リストに追加
				DamagedActors.Add(OverlappedActor);
			}
		}
	}
	else
	{
		if (IsVisible)
		{
			//デバッグ用の表示
			DrawDebugSphere(
				GetWorld(),
				Center,
				Radius,
				16,							//球の滑らかさ
				FColor::Green,              //緑色で描画
				false,                      // ずっと残さない
				1.0f,                       // 2秒間表示
				0,
				.5f                        // 線の太さ
			);
		}
	}
}
