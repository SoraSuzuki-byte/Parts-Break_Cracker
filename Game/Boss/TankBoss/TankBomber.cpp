/**
 * @file   TankBomber.cpp
 *
 * @brief Tankの爆弾投下クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#include "pch.h"
#include <algorithm>
#include <cmath>
#include "TankBomber.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
	constexpr float THROW_INTERVAL = 5.0f;
	constexpr float GRAVITY = 900.0f;
	constexpr float THROW_SPEED_X = 100.0f;
	constexpr float THROW_SPEED_Y = -500.0f;  // 上はマイナス
	constexpr float START_OFFSET_X = 150.0f;
	constexpr float GROUND_Y = 640.0f;
}

/// <summary>
/// リセットする関数
/// </summary>
void TankBomber::Reset()
{
	m_timer = 0.0f;
	for (auto& bomb : m_bombs) bomb.reset();
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition"></param>
/// <param name="canThrow"></param>
void TankBomber::Update(float elapsedTime, const Vector2D& tankPosition, bool canThrow)
{
	// 飛んでいる爆弾は、Middleが壊れても落ち続ける
	for (auto& bomb : m_bombs)
	{
		if (!bomb) continue;
		bomb->velocity.y += GRAVITY * elapsedTime;
		bomb->position.x += bomb->velocity.x * elapsedTime;
		bomb->position.y += bomb->velocity.y * elapsedTime;
		if (bomb->position.y >= GROUND_Y) bomb.reset();  // 後でここを爆発にする
	}

	if (!canThrow) return;

	m_timer += elapsedTime;
	if (m_timer < THROW_INTERVAL) return;
	m_timer = 0.0f;

	m_bombs[0] = Bomb{ { tankPosition.x - START_OFFSET_X, tankPosition.y },{ -THROW_SPEED_X, THROW_SPEED_Y } };
	m_bombs[1] = Bomb{ { tankPosition.x + START_OFFSET_X, tankPosition.y },{ THROW_SPEED_X, THROW_SPEED_Y } };
}

/// <summary>
/// 描画
/// </summary>
void TankBomber::Render() const
{
	for (const auto& bomb : m_bombs)
	{
		if (!bomb) continue;
		DrawCircle(static_cast<int>(bomb->position.x), static_cast<int>(bomb->position.y),
			16, GetColor(255, 100, 0), TRUE);
	}
}