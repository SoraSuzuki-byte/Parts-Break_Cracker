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

private:
	struct Bomb
	{
		Vector2D position;
		Vector2D velocity;
	};
	std::array<std::optional<Bomb>, 2> m_bombs;  // 前と後ろ
	float m_timer{ 0.0f };
};