/**
 * @file   Explosion.cpp
 *
 * @brief Tankの爆発クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#include "pch.h"
#include "Explosion.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
}




/// <summary>
/// 爆発を開始する
/// </summary>
/// <param name="position">爆発の中心座標</param>
void Explosion::Start(const Vector2D& position)
{
	m_position = position; m_remainingTime = TIME;
}

/// <summary>
/// 爆発の状態をリセットする
/// </summary>
void Explosion::Reset()
{
	 m_remainingTime = 0.0f;
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void Explosion::Update(float elapsedTime)
{
	if (IsActive()) {
		m_remainingTime -= elapsedTime;
	}
}

/// <summary>
/// 描画
/// </summary>
void Explosion::Render() const
{
	if (!IsActive()) return;

	DrawCircle(static_cast<int>(m_position.x), static_cast<int>(m_position.y),
		static_cast<int>(RADIUS), GetColor(255, 150, 0), TRUE);
}

bool Explosion::IsHit(const Vector2D& center, float radius) const
{
	const float dx = center.x - m_position.x;
	const float dy = center.y - m_position.y;
	const float r = radius + RADIUS;
	return IsActive() && (dx * dx + dy * dy < r * r);
}
