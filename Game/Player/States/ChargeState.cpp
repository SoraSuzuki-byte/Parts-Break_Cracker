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
	player.GetResourceManager().PlaySe(sora::SeID::BeamBallCharge, DX_PLAYTYPE_BACK);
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
/// チャージエフェクト（溜まり具合に合わせてコマを進める）
/// </summary>
void ChargeState::RenderEffect(const Player& player) const
{
	// 最後の3コマは消えていく絵なので使わない
	constexpr int CHARGE_FRAME_COUNT = 15;
	constexpr float CHARGE_EFFECT_SCALE = 0.5f;

	const std::vector<int>& frames = player.GetAnimationHandles(sora::AnimationID::BeamBallCharge);
	if (frames.size() < CHARGE_FRAME_COUNT) return;

	const float rate = std::min(m_timer / PlayerConstants::CHARGE_TIME, 1.0f);
	const int index = std::min(static_cast<int>(rate * CHARGE_FRAME_COUNT), CHARGE_FRAME_COUNT - 1);
	const Vector2D position = player.GetChargePosition();

	DrawRotaGraph(static_cast<int>(position.x), static_cast<int>(position.y),
		CHARGE_EFFECT_SCALE, 0.0, frames[index], TRUE);
}

unsigned int ChargeState::GetBodyColor() const
{
	return GetColor(80, 180, 255);
}


void ChargeState::Exit(Player& player)
{
	player.GetResourceManager().StopSe(sora::SeID::BeamBallCharge);
}
