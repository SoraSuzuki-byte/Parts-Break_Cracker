/**
 * @file   PlayerHpUI.cpp
 *
 * @brief   PlayerのHPアイコン表示
 *
 * @author 鈴木蒼良
 *
 * @date   2026年12月8日
 */

#include "pch.h"
#include "PlayerHpUI.h"
#include "Game/Common/GameContext.h"
#include "Game/Player/PlayerConstants.h"

PlayerHpUI::PlayerHpUI(const ResourceManager& rm)
	: m_resourceManager{ rm }
{
}

void PlayerHpUI::Reset(int hp)
{
	m_prevHp = hp;
	m_currentHp = hp;
}

void PlayerHpUI::Update(int hp, float elapsedTime)
{
	// 減ったら、変化した一番下のアイコンの位置でエフェクト開始
	if (hp < m_prevHp)
	{
		const int index = (m_prevHp - 1) / 2;

		// アイコン画像が50の中心X座標
		const int centerX = static_cast<int>(
			PlayerConstants::HP_POS_X + 25
			); 

		const int centerY = static_cast<int>(
			PlayerConstants::HP_POS_Y
			+ (index * PlayerConstants::HP_ICON_DISTANCE)
			+ 25
			);

		m_effect.Start(m_resourceManager, centerX, centerY);
	}

	m_prevHp = hp;
	m_currentHp = hp;
	m_effect.Update(elapsedTime);
}

void PlayerHpUI::Render() const
{
	const int halfHp = m_currentHp / 2;

	// 奇数なら半分用のアイコン
	if (m_currentHp % 2 == 1)
	{
		DrawGraph(
			static_cast<int>(PlayerConstants::HP_POS_X),
			static_cast<int>(
				PlayerConstants::HP_POS_Y
				+ (halfHp * PlayerConstants::HP_ICON_DISTANCE)
				),
			m_resourceManager.GetGraphicsHandle(sora::GraphicsID::IconHpHalf),
			TRUE
		);
	}

	for (int i = 0; i < halfHp; i++)
	{
		DrawGraph(
			static_cast<int>(PlayerConstants::HP_POS_X),
			static_cast<int>(
				PlayerConstants::HP_POS_Y
				+ (i * PlayerConstants::HP_ICON_DISTANCE)
				),
			m_resourceManager.GetGraphicsHandle(sora::GraphicsID::IconHpMax),
			TRUE
		);
	}

	m_effect.Render();
}