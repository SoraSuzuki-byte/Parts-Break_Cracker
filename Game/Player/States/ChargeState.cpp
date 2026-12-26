/**
 * @file   ChargeState.cpp
 *
 * @brief  プレイヤーのCharge状態のソースファイル
 */
#include "pch.h"
#include "ChargeState.h"

#include <algorithm>

#include "Game/Player/Player.h"
#include "Game/Player/PlayerConstants.h"


/// <summary>
/// チャージ開始
/// </summary>
void ChargeState::Enter(Player& player)
{
	m_timer = 0.0f;
	player.SetVelocityX(0.0f);
}


/// <summary>
/// 長押し時間を計測し、溜まったら発射する
/// </summary>
PlayerState* ChargeState::Update(Player& player, float elapsedTime)
{
	// 足場がなくなったら中断して落下
	if (!player.IsGrounded())
	{
		return player.GetFallState();
	}

	// 溜まる前に Spaceキーを離したら中断
	if (!player.IsHeld(PAD_INPUT_10))
	{
		return player.GetIdleState();
	}

	// チャージ中も向きは変えられる
	const int direction = player.GetMoveDirection();
	if (direction != 0)
	{
		player.SetFacingRight(direction > 0);
	}

	m_timer += elapsedTime;
	if (m_timer >= PlayerConstants::CHARGE_TIME)
	{
		player.FireBeamBall();
		return player.GetIdleState();
	}

	return nullptr;
}


/// <summary>
/// チャージエフェクト（溜まるほど大きくなる円）
/// </summary>
void ChargeState::RenderEffect(const Player& player) const
{
	const float rate = std::min(m_timer / PlayerConstants::CHARGE_TIME, 1.0f);
	const float radius =
		PlayerConstants::CHARGE_MIN_RADIUS +
		(PlayerConstants::CHARGE_MAX_RADIUS - PlayerConstants::CHARGE_MIN_RADIUS) * rate;

	const Vector2D position = player.GetChargePosition();

	DrawCircle(static_cast<int>(position.x),
		static_cast<int>(position.y),
		static_cast<int>(radius),
		GetColor(80, 180, 255),
		TRUE);
}


unsigned int ChargeState::GetBodyColor() const
{
	return GetColor(80, 180, 255);
}


void ChargeState::Exit(Player& /*player*/)
{
}
