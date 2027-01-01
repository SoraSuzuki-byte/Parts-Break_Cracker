/**
 * @file   TankCannon.h
 *
 * @brief Tankの主砲クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月1日
 */

#pragma once

class TankCannon
{
public:
	void SetImage(int handle) { m_handle = handle; }
	void Render(const Vector2D& tankPosition) const;
	void Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition);
private:
	int m_handle{ -1 };
	float m_angleDegree{ 0.0f }; // 左向きが0度
};