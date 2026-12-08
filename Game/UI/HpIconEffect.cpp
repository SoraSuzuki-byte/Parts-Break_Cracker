/**
 * @file   HpIconEffect.cpp
 *
 * @brief   HPアイコンの破壊エフェクト
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月8日
 */

#include "pch.h"
#include "HpIconEffect.h"
#include "Game/Common/ResourceManager.h"

namespace
{
	constexpr float FRAME_TIME = 0.08f;
}

void HpIconEffect::Start(const ResourceManager& rm, int centerX, int centerY)
{
	m_x = centerX;
	m_y = centerY;
	m_animator.Play(
		&rm.GetAnimationHandles(sora::AnimationID::HpIconBreakEffect),
		FRAME_TIME,
		false);   // 1回だけ
}

void HpIconEffect::Update(float elapsedTime)
{
	m_animator.Update(elapsedTime);
}

void HpIconEffect::Render() const
{
	if (!m_animator.IsPlaying()) return;

	const int handle = m_animator.GetCurrentHandle();
	if (handle == (-1)) return;

	// 中心基準で描くので、画像サイズがアイコンと違っても位置が揃う
	DrawRotaGraph(m_x, m_y, 1.0, 0.0, handle, TRUE);
}