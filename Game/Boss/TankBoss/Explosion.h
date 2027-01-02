/**
 * @file   Explosion.h
 *
 * @brief Tankの爆発クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月2日
 */

#pragma once
#include <optional>

class Explosion
{
public:
	void Start(const Vector2D& position);
	void Reset();
	void Update(float elapsedTime);

	void Render() const;
	bool IsHit(const Vector2D& center, float radius) const;

private:
	bool IsActive() const { return m_remainingTime > 0.0f; }

	static constexpr float RADIUS = 60.0f;
	static constexpr float TIME = 0.4f;
	Vector2D m_position{};
	float m_remainingTime{ 0.0f };
};;