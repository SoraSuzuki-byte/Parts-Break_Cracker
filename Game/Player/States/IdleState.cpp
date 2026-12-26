/**
 * @file   IdleState.h
 *
 * @brief  プレイヤーのIdle状態のソースファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月5日
 */
#include "pch.h"
#include "IdleState.h"
#include "Game/Player/Player.h"
#include "Game/Player/PlayerConstants.h"
#include "RunState.h"
#include "JumpState.h"
#include "AttackState.h"




/// <summary>
/// Stateが切り替わった瞬間に呼ばれる関数
/// </summary>
/// <param name="player">Playerの参照</param>
void IdleState::Enter(Player& player)
{
	player.SetVelocityX(0.0f);
}

// ===========================================================================
 // IdleState（待機）
 // ===========================================================================
PlayerState* IdleState::Update(Player& player, float elapsedTime)
{
	(void)elapsedTime;


	// ジャンプ（上キー）
	if (player.IsPressed(PAD_INPUT_UP))
	{
		return player.GetJumpState();
	}

	// 左右に入力があれば走る
	if (player.GetMoveDirection() != 0)
	{
		return player.GetRunState();
	}

	// 攻撃（スペースキー && 攻撃のクールダウンタイムが終わっていれば）
	if (player.IsPressed(PAD_INPUT_10)
		&&player.CanAttack())
	{
		return player.GetAttackState();
	}

	// ビームボール（Spaceキー）
	if (player.IsPressed(PAD_INPUT_10) &&
		player.IsGrounded())
	{
		return player.GetChargeState();
	}

	return nullptr;
}

unsigned int IdleState::GetBodyColor() const
{
	return GetColor(80, 140, 255);   // 青
}
