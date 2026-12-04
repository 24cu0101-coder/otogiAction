//レベル上に配置するチェックポイント

#include "CheckPointActor.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Pawn.h"
#include "../../OtogiActionGameModeBase.h"


//コンストラクタ
ACheckPointActor::ACheckPointActor()
{
 	//ティックの有効
	PrimaryActorTick.bCanEverTick = false;

    // 接触判定
    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));

    RootComponent = TriggerBox;

    // 判定範囲の設定
    TriggerBox->SetBoxExtent(FVector(200.f, 200.f, 200.f));

    // コリジョンの設定
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);

    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn,ECR_Overlap);

    TriggerBox->SetGenerateOverlapEvents(true);

    // リスポーン地点
    RespawnPoint =
        CreateDefaultSubobject<UArrowComponent>(TEXT("RespawnPoint"));

    RespawnPoint->SetupAttachment(RootComponent);

    RespawnPoint->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
}

// Called when the game starts or when spawned
void ACheckPointActor::BeginPlay()
{
	Super::BeginPlay();

    //オーバーラップイベント登録
    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ACheckPointActor::OnTriggerBeginOverlap);
	
}

void ACheckPointActor::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // プレイヤーかどうかを確認
    APawn* Player = Cast<APawn>(OtherActor);

    if (!Player) return;

    if (!Player->IsPlayerControlled()) return;

    // IDの設定確認
    if (CheckpointId.IsNone())
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("CheckpointId is NOT set!")
        );

        return;
    }

    // GameModeの取得
    AOtogiActionGameModeBase* GM = GetWorld()->GetAuthGameMode<AOtogiActionGameModeBase>();

    if (!GM) return;

    // リスポーン座標の取得
    const FTransform RespawnTransform(RespawnPoint->GetComponentRotation(),RespawnPoint->GetComponentLocation());

    // チェックポイントの更新
    GM->ActivateCheckpoint(CheckpointId,RespawnTransform);
}


