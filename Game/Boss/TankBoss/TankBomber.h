/**
 * @file   TankBomber.h
 *
 * @brief Tankの爆弾投下クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#pragma once
#include <optional>

class TankBomber
{
public:
	void Reset();
	void Update(float elapsedTime, const Vector2D& tankPosition, bool canThrow);
	void Render() const;
	bool IsExplosionHit(const Vector2D& center, float radius) const;

private:
	// 爆弾1発分のデータ
	struct Bomb
	{
		Vector2D position;
		Vector2D velocity;
	};
	// 爆発1回分のデータ
	struct Explosion
	{
		Vector2D position;
		float remainingTime;
	};

	std::array<std::optional<Bomb>, 2> m_bombs;  // 前と後ろ
	float m_timer{ 0.0f };
	std::array<std::optional<Explosion>, 2> m_explosions;
};