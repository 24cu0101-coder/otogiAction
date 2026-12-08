// Fill out your copyright notice in the Description page of Project Settings.

#include "BossCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Actor.h"
#include "BossAIController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "OtogiAction/Orb/OrbActor.h"
#include "BrainComponent.h"
#include "OtogiAction/UI/BossHPWidget.h"
#include "GameFramework/PlayerController.h"

// Sets default values
ABossCharacter::ABossCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    //使用する AIController のクラスを指定
    AIControllerClass = ABossAIController::StaticClass();

    //自動的にPossessされるタイミングを設定
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    //コンポーネントのアタッチ
    ChaseComponent = CreateDefaultSubobject<UBossChaseComponent>(TEXT("ChaseComponent"));
    StrafeComponent = CreateDefaultSubobject<UBossStrafeComponent>(TEXT("StrafeComponent"));
    OrbSpawnComponent = CreateDefaultSubobject<UOrbSpawnComponent>(TEXT("OrbSpawnComponent"));
}


// Called when the game starts or when spawned
void ABossCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (!BossTag.IsNone())
    {
        Tags.AddUnique(BossTag);
    }

    // Boss HP Widget生成
    if (BossHPWidgetClass)
    {
        APlayerController* PC =UGameplayStatics::GetPlayerController(GetWorld(), 0);

        if (PC)
        {
            BossHPWidget = CreateWidget<UBossHPWidget>(
                PC,
                BossHPWidgetClass
            );

            if (BossHPWidget)
            {
                BossHPWidget->AddToViewport(10);

                BossHPWidget->SetBoss(this);
            }
        }
    }
}


//被弾時の処理
float ABossCharacter::TakeDamage(
    float DamageAmount,
    FDamageEvent const& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser)
{
    // 親クラスの処理を実行
    const float ActualDamage = Super::TakeDamage(
        DamageAmount,
        DamageEvent,
        EventInstigator,
        DamageCauser
    );

    if (ActualDamage > 0.0f)
    {
        // HP減算
        CurrentHP = FMath::Clamp(
            CurrentHP - ActualDamage,
            0.0f,
            MaxHP
        );
    }

    if (GEngine)
    {
        FString DebugMsg = FString::Printf(
            TEXT("HP: %.1f"),
            CurrentHP
        );

        GEngine->AddOnScreenDebugMessage(
            -1,
            1.0f,
            FColor::Green,
            DebugMsg
        );
    }

    // Orb生成
    if (OrbSpawnComponent)
    {
        if (!bKintaroOnlyEnemy || bCanSpawnOrb)
        {
            OrbSpawnComponent->SpawnOrbs(
                this,
                MaxHP - CurrentHP
            );
        }
    }

    // HPが0になったら死亡処理
    if (CurrentHP <= 0.0f)
    {
        Die();
    }

    return ActualDamage;
}


//死亡時の処理
void ABossCharacter::Die()
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;

    // AIコントローラーの思考と移動を停止
    if (ABossAIController* BossAI = Cast<ABossAIController>(GetController()))
    {
        if (BossAI->GetBrainComponent())
        {
            BossAI->GetBrainComponent()->StopLogic(TEXT("Boss Died"));
        }

        BossAI->StopMovement();
    }

    // 独自の移動コンポーネントとCharacterMovementを停止
    if (ChaseComponent)
    {
        ChaseComponent->SetComponentTickEnabled(false);
    }

    if (StrafeComponent)
    {
        StrafeComponent->SetComponentTickEnabled(false);
    }

    if (GetCharacterMovement())
    {
        GetCharacterMovement()->DisableMovement();
    }

    // カプセルの当たり判定を無効化
    if (GetCapsuleComponent())
    {
        GetCapsuleComponent()->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );
    }

    // 死亡モンタージュの再生
    UAnimInstance* AnimInstance =
        GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;

    if (AnimInstance && DeathMontage)
    {
        const float Duration = AnimInstance->Montage_Play(
            DeathMontage,
            1.0f
        );

        if (Duration > 0.0f)
        {
            FOnMontageEnded EndDelegate;

            EndDelegate.BindUObject(
                this,
                &ABossCharacter::OnDeathMontageEnded
            );

            AnimInstance->Montage_SetEndDelegate(
                EndDelegate,
                DeathMontage
            );

            return;
        }
    }

    Destroy();
}


// モンタージュ再生終了時のコールバック
void ABossCharacter::OnDeathMontageEnded(
    UAnimMontage* Montage,
    bool bInterrupted)
{
    SetLifeSpan(3.0f);
}


//Orb生成
void ABossCharacter::SetCanSpawnOrb(bool bEnable)
{
    bCanSpawnOrb = bEnable;
}


// Called every frame
void ABossCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    //プレイヤーとボスの距離
    if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
    {
        float Distance = GetDistanceTo(PlayerPawn);

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                1,
                5.f,
                FColor::Green,
                FString::Printf(TEXT("Distance:%f"), Distance)
            );
        }
    }
    if (!BossHPWidget)
    {
        return;
    }

    // 死亡していたらHPバーを非表示
    if (bIsDead || IsActorBeingDestroyed())
    {
        BossHPWidget->SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    // Player取得
    APawn* PlayerPawn =
        UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    if (!PlayerPawn)
    {
        BossHPWidget->SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    // BossとPlayerの距離を取得
    const float DistanceSquared = FVector::DistSquared(
        GetActorLocation(),
        PlayerPawn->GetActorLocation()
    );

    // 表示距離
    const float VisibleDistanceSquared =
        FMath::Square(BossHPWidget->VisibleDistance);

    // 表示判定
    const bool bShouldShow =
        DistanceSquared <= VisibleDistanceSquared;

    BossHPWidget->SetVisibility(
        bShouldShow
        ? ESlateVisibility::Visible
        : ESlateVisibility::Collapsed
    );
}


// Called to bind functionality to input
void ABossCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}