//担当：飯島
//ステージギミック共通ダメージ処理


#include "GimmickDamageComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"
#include "Engine/World.h"

#include "OtogiAction/PlayerCharacter/PlayerCharacter.h"
#include "OtogiAction/minions/MinionsCharacter.h"
#include "OtogiAction/Boss/Main/BossCharacter.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "OtogiAction/PlayerCharacter/PlayerStatusComponent.h"
#include "OtogiAction/Component/Status/StatusComponent.h"

//コンストラクタ
UGimmickDamageComponent::UGimmickDamageComponent()
{
		PrimaryComponentTick.bCanEverTick = false;
}

// ダメージ対象か確認
bool UGimmickDamageComponent::IsValidTarget(AActor* TargetActor) const
{
    if (!IsValid(TargetActor)) return false;

    // 自分自身を除外
    if (TargetActor == GetOwner()) return false;

    // ダメージ受付が無効なら除外
    if (!TargetActor->CanBeDamaged()) return false;

    // プレイヤー
    if (TargetActor->IsA<APlayerCharacter>())
    {
        return bDamagePlayer;
    }

    // ボス
    if (TargetActor->IsA<ABossCharacter>())
    {
        return bDamageBoss;
    }

    // 雑魚敵
    if (TargetActor->IsA<AMinionsCharacter>())
    {
        return bDamageEnemy;
    }

    return false;
}

// ダメージを与えられるか確認
bool UGimmickDamageComponent::CanHitTarget(AActor* TargetActor) const
{
    if (!IsValidTarget(TargetActor)) return false;

    if (!GetWorld()) return false;

    const TWeakObjectPtr<AActor> TargetKey(TargetActor);

    // 最終ヒット時間を取得
    const double* LastHitTime = HitHistory.Find(TargetKey);

    // まだ攻撃していない対象
    if (!LastHitTime)
    {
        return true;
    }

    // 一度しか攻撃しない設定
    if (bHitOnce)
    {
        return false;
    }

    // 現在の時間
    const double CurrentTime = GetWorld()->GetTimeSeconds();

    // 再攻撃可能か
    return CurrentTime - *LastHitTime >= HitInterval;
}

void UGimmickDamageComponent::RegisterHit(AActor* TargetActor)
{
    if (!IsValid(TargetActor)) return;

    if (!GetWorld()) return;

    HitHistory.Add(TWeakObjectPtr<AActor>(TargetActor),GetWorld()->GetTimeSeconds());
}

void UGimmickDamageComponent::ApplyKnockback(AActor* TargetActor, const FVector& HitDirection)
{
    if (KnockbackType == EGimmickKnockbackType::None)
        return;

    if (!IsValid(GetOwner())) return;

    ACharacter* TargetCharacter =Cast<ACharacter>(TargetActor);

    if (!IsValid(TargetCharacter)) return;

    UCharacterMovementComponent* MoveComp =TargetCharacter->GetCharacterMovement();

    if (!MoveComp) return;

    // 移動不能状態は上書きしない
    if (MoveComp->MovementMode == MOVE_None)
        return;

    FVector KnockbackDirection = FVector::ZeroVector;

    switch (KnockbackType)
    {
    case EGimmickKnockbackType::Radial:

        // ギミックの中心から対象へ向かう方向
        KnockbackDirection =TargetCharacter->GetActorLocation() - GetOwner()->GetActorLocation();

        break;

    case EGimmickKnockbackType::Directional:

        // 外部から指定された方向
        KnockbackDirection = HitDirection;

        break;

    default:
        return;
    }

    // 水平方向のみにする
    KnockbackDirection.Z = 0.0f;

    // 正規化
    KnockbackDirection.Normalize();

    // 方向を取得できなかった場合
    if (KnockbackDirection.IsNearlyZero())
    {
        KnockbackDirection =-TargetCharacter->GetActorForwardVector();

        KnockbackDirection.Z = 0.0f;
        KnockbackDirection.Normalize();
    }

    // 吹き飛ばし速度を計算
    const FVector LaunchVelocity =KnockbackDirection * KnockbackPower + FVector(0.0f, 0.0f, KnockbackUpPower);

    // 吹き飛ばし
    TargetCharacter->LaunchCharacter( LaunchVelocity, true, true);
}

float UGimmickDamageComponent::GetTargetHP(AActor* TargetActor) const
{
    if (!IsValid(TargetActor))
        return -1.0f;

    // プレイヤー
    if (UPlayerStatusComponent* Status =TargetActor->FindComponentByClass<UPlayerStatusComponent>())
    {
        return Status->GetCurrentHP();
    }

    // ボス
    if (ABossCharacter* Boss =Cast<ABossCharacter>(TargetActor))
    {
        return Boss->GetCurrentHP();
    }

    // 雑魚敵
    if (UStatusComponent* Status =TargetActor->FindComponentByClass<UStatusComponent>())
    {
        return Status->GetCurrentHP();
    }

    return -1.0f;
}

// ダメージを与える
bool UGimmickDamageComponent::ApplyGimmickDamage(AActor* TargetActor, FVector HitDirection)
{
    if (!IsValid(GetOwner())) return false;

    if (Damage <= 0.0f) return false;

    if (!CanHitTarget(TargetActor)) return false;

    // ダメージ前のHP
    const float BeforeHP = GetTargetHP(TargetActor);

    // 死亡済み、またはHPを取得できない対象
    if (BeforeHP <= 0.0f) return false;

    // ヒット履歴を登録
    RegisterHit(TargetActor);

    // 既存のダメージ処理を実行
    UGameplayStatics::ApplyDamage(
        TargetActor,
        Damage,
        GetOwner()->GetInstigatorController(),
        GetOwner(),
        UDamageType::StaticClass()
    );

    // ダメージ後に破棄されていないか確認
    if (!IsValid(TargetActor)) return false;

    // ダメージ後のHP
    const float AfterHP = GetTargetHP(TargetActor);

    // 実際にダメージが入ったか
    const bool bDamageApplied =
        AfterHP >= 0.0f && AfterHP < BeforeHP;

    if (!bDamageApplied) return false;

    // 生存している場合のみ吹き飛ばす
    if (AfterHP > 0.0f)
    {
        ApplyKnockback(
            TargetActor,
            HitDirection);
    }

    return true;
}

// ヒット履歴の初期化
void UGimmickDamageComponent::ResetHitHistory()
{
    HitHistory.Empty();
}