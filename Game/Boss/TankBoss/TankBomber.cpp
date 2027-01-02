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

	constexpr float EXPLOSION_RADIUS = 60.0f;
	constexpr float EXPLOSION_TIME = 0.4f;
}

/// <summary>
/// リセットする関数
/// </summary>
void TankBomber::Reset()
{
	m_timer = 0.0f;
	for (auto& bomb : m_bombs) bomb.reset();
	for (auto& explosion : m_explosions) explosion.reset();
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition"></param>
/// <param name="canThrow"></param>
void TankBomber::Update(float elapsedTime, const Vector2D& tankPosition, bool canThrow)
{
	// 爆発の残り時間を減らす
	for (auto& explosion : m_explosions)
	{
		if (!explosion) continue;
		explosion->remainingTime -= elapsedTime;
		if (explosion->remainingTime <= 0.0f) explosion.reset();
	}

	// 飛んでいる爆弾は、Middleが壊れても落ち続ける
	for (std::size_t i = 0; i < m_bombs.size(); ++i)
	{
		auto& bomb = m_bombs[i];
		if (!bomb) continue;

		bomb->velocity.y += GRAVITY * elapsedTime;
		bomb->position.x += bomb->velocity.x * elapsedTime;
		bomb->position.y += bomb->velocity.y * elapsedTime;

		if (bomb->position.y >= GROUND_Y)
		{
			m_explosions[i] = Explosion{ { bomb->position.x, GROUND_Y }, EXPLOSION_TIME };
			bomb.reset();
		}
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
	// 飛んでいる爆弾
	for (const auto& bomb : m_bombs)
	{
		if (!bomb) continue;
		DrawCircle(static_cast<int>(bomb->position.x), static_cast<int>(bomb->position.y),
			16, GetColor(255, 100, 0), TRUE);
	}

	// 爆発（爆風範囲の仮描画）
	for (const auto& explosion : m_explosions)
	{
		if (!explosion) continue;
		DrawCircle(
			static_cast<int>(explosion->position.x),
			static_cast<int>(explosion->position.y),
			static_cast<int>(EXPLOSION_RADIUS),
			GetColor(255, 50, 50), TRUE);
	}
}


/// <summary>
/// 爆発が指定の円と当たっているか判定する
/// </summary>
/// <param name="center">判定する円の中心座標</param>
/// <param name="radius">判定する円の半径</param>
/// <returns>当たっていればtrue</returns>
bool TankBomber::IsExplosionHit(const Vector2D& center, float radius) const
{
	for (const auto& explosion : m_explosions)
	{
		if (!explosion) continue;
		const float dx = center.x - explosion->position.x;
		const float dy = center.y - explosion->position.y;
		const float r = radius + EXPLOSION_RADIUS;
		if (dx * dx + dy * dy < r * r) return true;
	}
	return false;
}
