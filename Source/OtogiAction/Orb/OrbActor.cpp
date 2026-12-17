#include "OrbActor.h"
#include "Components/StaticMeshComponent.h"
#include "OtogiAction/Component/Status/StatusComponent.h"
#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"
#include "OtogiAction/PlayerCharacter/PlayerComponent/SkillGaugeComponent.h"
#include "OtogiAction/GameFlow/Actor/tutorialActor.h"
#include "OrbSpawnComponent.h"
#include "Kismet/GameplayStatics.h"

AOrbActor::AOrbActor()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));

    RootComponent = MeshComponent;

    OrbEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("OrbEffect"));
    OrbEffect->SetupAttachment(RootComponent);
    OrbEffect->SetAutoActivate(true);
}

void AOrbActor::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();

    // Orbのエフェクトを設定
    if (OrbEffect && OrbEffectAsset)
    {
        OrbEffect->SetAsset(OrbEffectAsset);
        OrbEffect->Activate(true);
    }
}

//吸われる状態
void AOrbActor::StartAbsorb(AActor* Target)
{
    //飛び出し中は吸収させない
    if (bIsEmerging)
    {
        return;
    }

    bIsAbsorbing = true;
    TargetActor = Target;
}
//OwnerにEnemyを設定
void AOrbActor::SetOwnerEnemy(AActor* Enemy)
{
    OwnerEnemy = Enemy;
}

void AOrbActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    //敵の体内から出現位置まで移動
    if (bIsEmerging)
    {
        FVector NewLocation = FMath::VInterpConstantTo(GetActorLocation(),EmergenceTarget,DeltaTime,EmergenceSpeed);

        SetActorLocation(NewLocation);

        //目標位置に到着したか確認
        if (FVector::Dist(NewLocation, EmergenceTarget) <= 10.f)
        {
            SetActorLocation(EmergenceTarget);

            //飛び出し終了
            bIsEmerging = false;

            //浮遊処理の基準位置を更新
            StartLocation = EmergenceTarget;
            FloatTime = 0.f;
        }

        // 飛び出し中は吸収判定などを実行しない
        return;
    }

    // 自動吸収
    if (!bIsAbsorbing)
    {
        APlayerCharacter* Player =
            Cast<APlayerCharacter>(
                UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

        if (Player)
        {
            float Distance = FVector::Dist(
                GetActorLocation(),
                Player->GetActorLocation());

            if (Distance <= AbsorbRange)
            {
                StartAbsorb(Player);
            }
        }
    }

    // 吸われているならPlayerへ飛ぶ
    if (bIsAbsorbing)
    {
        if (TargetActor)
        {
            // Playerへの方向を計算
            FVector Direction =
                (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();

            // 移動速度
            float MoveSpeed = 800.f;

            // Playerへ移動
            SetActorLocation(
                GetActorLocation() + Direction * MoveSpeed * DeltaTime);

            // Playerとの距離を測る
            float Distance = FVector::Dist(
                GetActorLocation(),
                TargetActor->GetActorLocation());


            // Playerに到着したら
            if (Distance < 50.f)
            {
                APlayerCharacter* Player = Cast<APlayerCharacter>(TargetActor);

                if (Player)
                {
                    if (USkillGaugeComponent* Gauge =
                        Player->FindComponentByClass<USkillGaugeComponent>())
                    {
                        Gauge->ModifyGauge(SkillGaugeAmount);
                        Player->UpdateSkillGaugeUI();
                    }

                }

                if (SpawnComponent)
                {
                    SpawnComponent->ReturnOrb();
                }

                // オーブを消す
                Destroy();
            }

        }

        return;
    }
    // 吸われていないときは浮く
    FloatTime += DeltaTime;

    FVector NewLocation = StartLocation;

    NewLocation.Z += FMath::Sin(FloatTime * FloatSpeed) * FloatHeight;

    SetActorLocation(NewLocation);
}

void AOrbActor::SetOrbDamage(float InDamage)
{
    OrbDamage = InDamage;
}

void AOrbActor::SetSpawnComponent(UOrbSpawnComponent* InComponent)
{
    SpawnComponent = InComponent;
}

//敵の体内から出現位置まで移動する設定
void AOrbActor::SetEmergenceTarget(FVector TargetLocation)
{
    EmergenceTarget = TargetLocation;
    bIsEmerging = true;

    //移動開始位置を保存
    StartLocation = GetActorLocation();
}
