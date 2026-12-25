/*
 * @file   HpBar.h
 * @brief  テクスチャ式のHPバー（減少分の表示とヒット演出付き）
 * @author 鈴木蒼良
 * @date   2026年12月25日
 */
#include "pch.h"
#include "HpBar.h"
#include "Game/Common/ResourceManager.h"
#include <algorithm>

void HpBar::Reset()
{
	*this = HpBar{};
}

void HpBar::OnDamaged(float ratio)
{
	// 今見えている右端を保ったまま、待ち時間を数え直す
	m_shrinkFrom = GetTrailRatio();
	m_hpRatio = ratio;
	m_elapsed = 0.0f;
}

void HpBar::Update(float elapsedTime)
{
	// 演出が終わったら、それ以上は時間を増やさない
	m_elapsed = std::min(m_elapsed + elapsedTime, HOLD_TIME + SHRINK_TIME);
}

float HpBar::GetTrailRatio() const
{
	// 待ち時間の間は 0、その後 1 まで進む
	const float t = std::clamp((m_elapsed - HOLD_TIME) / SHRINK_TIME, 0.0f, 1.0f);
	return m_shrinkFrom + (m_hpRatio - m_shrinkFrom) * t;
}

void HpBar::RenderGauge(int handle, int x, int y, float ratio) const
{
	const int width = static_cast<int>(FILL_WIDTH * ratio);
	if (handle == -1 || width <= 0) return;

	// 引き伸ばさずに、必要な幅だけ切り出す
	DrawRectGraph(x + FILL_LEFT, y, FILL_LEFT, 0, width, IMAGE_HEIGHT, handle, TRUE, FALSE);
}

void HpBar::Render(const ResourceManager& resources, int x, int y) const
{
	// 背景 → 減少分 → 現在HP → 枠 の順に重ねる
	RenderGauge(resources.GetGraphicsHandle(sora::GraphicsID::BossHpBack), x, y, 1.0f);
	RenderGauge(resources.GetGraphicsHandle(sora::GraphicsID::BossHpDamage), x, y, GetTrailRatio());
	RenderGauge(resources.GetGraphicsHandle(sora::GraphicsID::BossHpFill), x, y, m_hpRatio);
	DrawGraph(x, y, resources.GetGraphicsHandle(sora::GraphicsID::BossHpFrame), TRUE);

	// ヒット演出（現在HPの右端で1回だけ再生）
	const auto& frames = resources.GetAnimationHandles(sora::AnimationID::BossHpHit);
	const size_t index = static_cast<size_t>(m_elapsed / HIT_FRAME_TIME);
	if (index >= frames.size()) return;

	const int effectX = x + FILL_LEFT + static_cast<int>(FILL_WIDTH * m_hpRatio);
	SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
	DrawRotaGraph(effectX, y + FILL_CENTER_Y, 1.0, 0.0, frames[index], TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
