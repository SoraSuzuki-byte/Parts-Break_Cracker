/**
 * @file   AttackState.cpp
 *
 * @brief  プレイヤーのAttack状態のソースファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月5日
 */
#include "pch.h"
#include "Game/Player/PlayerConstants.h"
#include "AttackState.h"
#include "Game/Player/Player.h"
#include "IdleState.h"
#include "ChargeState.h"

 // ===========================================================================
 // AttackState（攻撃）
 // ===========================================================================

/// <summary>
/// このStateの切り替わった瞬間に呼ばれる関数
/// </summary>
/// <param name="player">Playerの参照</param>
void AttackState::Enter(Player& player)
{
	m_timer = PlayerConstants::ATTACK_TIME;

	// 攻撃SEを再生
	player.GetResourceManager().PlaySe(sora::SeID::SlimeAttack, DX_PLAYTYPE_BACK);

	// 攻撃中は左右移動させない
	player.SetVelocityX(0.0f);

	// 今回の攻撃用の新しい識別番号（ID）を発行する
	player.BeginAttack();

	// 攻撃のエフェクトのを開始
	player.StartAttackEffect();
}




/// <summary>
/// このStateの更新
/// </summary>
/// <param name="player">Playerの参照</param>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <returns>次に切り替わるState</returns>
PlayerState* AttackState::Update(Player& player, float elapsedTime)
{
	// 持続時間が終わったら次の状態へ
	m_timer -= elapsedTime;
	if (m_timer <= 0.0f)
	{
		if (!player.IsGrounded()) {
			return player.GetFallState();
		}

		// 押し続けていればチャージへ
		if (player.IsHeld(PAD_INPUT_10))
		{
			return player.GetChargeState();
		}

		return player.GetIdleState();
	}
	return nullptr;
}




/// <summary>
/// 描画
/// </summary>
/// <param name="player">Playerの参照</param>
void AttackState::RenderEffect(const Player& player) const
{
	// 有効な描画ハンドルがない場合（未再生・終了後など）はスキップ
	const int handle = player.GetAttackEffectAnimator().GetCurrentHandle();
	if (handle == (-1)) {
		return;
	}


	const Vector2D center = player.GetAttackCenter();
		
	DrawRotaGraph(static_cast<int>(center.x),
		static_cast<int>(center.y),
		1.0, 0.0, handle, TRUE,
		!player.IsFacingRight());   // 向きに合わせて反転


	// デバッグ描画
	if (player.IsDebugDraw())
	{
		DrawCircle(static_cast<int>(center.x),
			static_cast<int>(center.y),
			static_cast<int>(player.GetAttackRadius()),
			GetColor(255, 180, 180),
			TRUE);
	}
}




/// <summary>
/// 色を取得する
/// </summary>
/// <returns>取得される色</returns>
unsigned int AttackState::GetBodyColor() const
{
	return GetColor(255, 90, 90);   // 赤
}



/// <summary>
/// 別のStateに切り替わる瞬間に 呼ばれる関数
/// </summary>
/// <param name="player">Playerの参照</param>
void AttackState::Exit(Player& player)
{
	//攻撃用クールダウンタイムの開始
	player.StartAttackCooldown();
}

