/*
	@file   GroundEruptPattern.cpp
	@brief  地面から生えるパターンのソースファイル
	@author 鈴木蒼良
	@date   2026年11月30日
*/
#include "pch.h"
#include "GroundEruptPattern.h"
#include "Game/Screen.h"
#include "Game/Boss/OctopusBoss/Tentacle.h"

/// <summary>
/// パターン開始時の初期化
/// </summary>
/// <param name="tentacles">操作対象の触手たち</param>
void GroundEruptPattern::Start(
	std::vector<std::unique_ptr<Tentacle>>& tentacles,
	const Vector2D& playerPos)
{
	m_timer = 0.0f;
	m_targetX = playerPos.x;


	// 中央のインデックス
	const float centerIndex = (ERUPT_COUNT - 1) * 0.5f;

	// Playerが画面の右半分にいるか
	const bool isRightHalf = (playerPos.x >= Screen::WIDTH * 0.5f);

	// 触手のX座標を代入
	for (int i = 0; i < ERUPT_COUNT; i++)
	{
		float offset = (centerIndex - i) * SPACING_X;
		if (isRightHalf)
		{
			// プレイヤーが画面右半分にいるときは左右の並び順を反転
			// 左から迫るため
			offset = -offset;
		}
		m_markX[i] = m_targetX + offset;
	}
}





/// <summary>
/// パターン終了時の設定
/// </summary>
/// <param name="tentacles">操作対象の触手たち</param>
void GroundEruptPattern::End(std::vector<std::unique_ptr<Tentacle>>& tentacles)
{
}





/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">経過時間</param>
/// <param name="tentacles">操作対象の触手たち</param>
/// <param name="playerPos">Playerの位置</param>
void GroundEruptPattern::Update(float elapsedTime, std::vector<std::unique_ptr<Tentacle>>& tentacles, const Vector2D& playerPos)
{
	m_timer += elapsedTime;
}





/// <summary>
/// 描画
/// </summary>
void GroundEruptPattern::Render() const
{
	for (int i = 0; i < ERUPT_COUNT; i++)
	{
		// 表示開始時刻
		const float startTime = i * SPAWN_INTERVAL;
		// 表示終了時刻
		const float endTime = startTime + WARN_TIME;

		// 予告マークの描画
		if (m_timer >= startTime
			&& m_timer < endTime)
		{
			DrawCircle(
				static_cast<int>(m_markX[i]),
				static_cast<int>(GROUND_Y),
				WARN_RADIUS,
				Colors::RED, 
				FALSE);
		}
	}
}
