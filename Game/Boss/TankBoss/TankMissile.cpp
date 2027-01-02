/**
 * @file   TankMissile.cpp
 *
 * @brief Tankのミサイルクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#include "pch.h"
#include <algorithm>
#include <cmath>
#include "TankMissile.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
	constexpr float FIRE_INTERVAL = 10.0f;
	constexpr float SPEED = 250.0f;
	constexpr float TURN_SPEED = DX_PI_F / 2.0f;  // 1秒に90度
	constexpr float RISE_TIME = 0.6f;            // 追尾を始めるまで
	constexpr float LIFE_TIME = 4.0f;
}

/// <summary>
/// リセットする関数
/// </summary>
void TankMissile::Reset()
{
	m_missile.reset();
	m_explosion.Reset();
	m_timer = 0.0f;
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition"></param>
/// <param name="canFire"></param>
void TankMissile::Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool canFire)
{
	m_explosion.Update(elapsedTime);
	

	if (canFire) m_timer += elapsedTime;
	if (canFire && m_timer >= FIRE_INTERVAL)
	{
		m_timer = 0.0f;
		m_missile = Missile{ tankPosition, -DX_PI_F / 2.0f, 0.0f };  // 真上
	}

	if (!m_missile) return;
	Missile& missile = *m_missile;
	missile.age += elapsedTime;

	if (missile.age >= RISE_TIME)
	{
		const float target = std::atan2(targetPosition.y - missile.position.y,
			targetPosition.x - missile.position.x);
		// 近い方向に回るための差（-180～180度）
		const float difference = std::remainder(target - missile.angle, DX_PI_F * 2.0f);
		const float maxStep = TURN_SPEED * elapsedTime;
		missile.angle += std::clamp(difference, -maxStep, maxStep);
	}

	missile.position.x += std::cos(missile.angle) * SPEED * elapsedTime;
	missile.position.y += std::sin(missile.angle) * SPEED * elapsedTime;


	// 爆発
	{
		const float dx = targetPosition.x - missile.position.x;
		const float dy = targetPosition.y - missile.position.y;
		const bool hitsPlayer = (dx * dx + dy * dy) < (40.0f * 40.0f);  // 仮の距離

		if (hitsPlayer || missile.position.y >= 640.0f || missile.age >= LIFE_TIME)
		{
			m_explosion.Start(missile.position);
			m_missile.reset();
		}
	}
}

/// <summary>
/// 描画
/// </summary>
void TankMissile::Render() const
{
	m_explosion.Render();

	if (!m_missile) return;
	DrawCircle(static_cast<int>(m_missile->position.x), static_cast<int>(m_missile->position.y),
		10, GetColor(255, 50, 50), TRUE);
}

/// <summary>
/// 爆発範囲が指定の円と当たっているか判定する
/// </summary>
/// <param name="center">判定する円の中心座標</param>
/// <param name="radius">判定する円の半径</param>
/// <returns>当たっていればtrue</returns>
bool TankMissile::IsExplosionHit(const Vector2D& center, float radius) const
{
	return m_explosion.IsHit(center, radius);
}
