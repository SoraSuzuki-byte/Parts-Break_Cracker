/**
 * @file   TankCannon.cpp
 *
 * @brief Tankの主砲クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月1日
 */

#include "pch.h"
#include <algorithm>
#include <cmath>
#include "TankCannon.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
	const Vector2D PIVOT_OFFSET{ -10.0f, -40.0f };  // 戦車の中心から回転軸まで

	// 画像の中の回転軸
	constexpr int IMAGE_PIVOT_X = 276;              
	constexpr int IMAGE_PIVOT_Y = 28;

	constexpr float TURN_SPEED = 75.0f;  // 1秒に回る角度
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition">Tankの位置</param>
/// <param name="targetPosition">Playerなどのターゲットの位置</param>
void TankCannon::Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition)
{
	const float dx = targetPosition.x - (tankPosition.x + PIVOT_OFFSET.x);
	const float dy = targetPosition.y - (tankPosition.y + PIVOT_OFFSET.y);

	// 水平から何度上か（画面は下が＋なので、dy を反転する）
	float elevation = std::atan2(-dy, std::abs(dx)) * 180.0f / DX_PI_F;
	elevation = std::clamp(elevation, -20.0f, 45.0f);

	// 右側なら、左右を反転した角度にする
	const float targetDegree = (dx < 0.0f) ? elevation : 180.0f - elevation;

	const float maxStep = TURN_SPEED * elapsedTime;
	m_angleDegree += std::clamp(targetDegree - m_angleDegree, -maxStep, maxStep);
}

/// <summary>
/// 描画
/// </summary>
void TankCannon::Render(const Vector2D& tankPosition) const
{
	// 真上を超えたら右向きなので、上下を反転する
	const double scaleY = (m_angleDegree > 90.0f) ? -1.0 : 1.0;

	DrawRotaGraph3(
		static_cast<int>(tankPosition.x + PIVOT_OFFSET.x),
		static_cast<int>(tankPosition.y + PIVOT_OFFSET.y),
		IMAGE_PIVOT_X, IMAGE_PIVOT_Y,
		1.0, scaleY,
		m_angleDegree * DX_PI_F / 180.0f,
		m_handle, TRUE);
}