/**
 * @file   TankMissile.h
 *
 * @brief Tankのミサイルクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#pragma once
#include <optional>

#include "Explosion.h"

class TankMissile
{
public:
	void Reset();
	void Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool canFire);
	void Render() const;
	bool IsExplosionHit(const Vector2D& center, float radius) const;
private:
	struct Missile
	{
		Vector2D position;
		float angle;  // 進む向き（ラジアン）
		float age;    // 発射からの時間
	};
	std::optional<Missile> m_missile;
	float m_timer{ 0.0f };

	// 爆発
	Explosion m_explosion;
};