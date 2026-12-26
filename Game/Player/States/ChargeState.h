/**
 * @file   ChargeState.h
 *
 * @brief  プレイヤーのCharge状態のヘッダファイル
 */
#pragma once

#include "PlayerState.h"

/**
 * @brief ビームボールのチャージ状態
 *
 * ※ 関数の const / override は AttackState.h の宣言に合わせてください
 */
class ChargeState : public PlayerState
{
public:
	void Enter(Player& player) override;
	PlayerState* Update(Player& player, float elapsedTime) override;
	void RenderEffect(const Player& player) const override;
	void Exit(Player& player) override;

	unsigned int GetBodyColor() const override;
	const wchar_t* GetName() const override { return L"Charge"; }

	// 専用アニメができるまでは待機を流用（IdleState と同じIDにしてください）
	sora::AnimationID GetAnimationID() const override { return sora::AnimationID::SlimeIdle; }

private:
	float m_timer{}; ///< チャージした時間
};
