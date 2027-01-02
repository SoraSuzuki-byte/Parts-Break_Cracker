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

	constexpr float AIM_DURATION = 1.5f; // 狙う時間（秒）
	constexpr float WARN_DURATION = 0.6f; // 予兆・警告時間（秒）
	constexpr float REST_DURATION = 1.0f; // 休憩・クールタイム（秒）

	constexpr float MUZZLE_LENGTH = 270.0f;  // 回転軸から砲口までの距離
	constexpr float SHELL_SPEED = 600.0f;    // 弾丸の速度（1秒あたりの移動量）

	constexpr float SHELL_RADIUS = 12.0f; // 弾の半径
}

/// <summary>
/// リセットする関数
/// </summary>
void TankCannon::Reset()
{
	m_state = State::Aim;
	m_timer = 0.0f;
	m_angleDegree = 0.0f;
	m_shell.reset();
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition">Tankの位置</param>
/// <param name="targetPosition">Playerなどのターゲットの位置</param>
/// <param name="canTurn">旋回可能か</param>
void TankCannon::Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool canTurn)
{
	// 弾丸を更新
	UpdateShell(elapsedTime);

	// 旋回可能なら、ターゲットの方向へ回す
	if (m_state == State::Aim && canTurn)
	{
		bool isTurningAround = false;
		Turn(elapsedTime, tankPosition, targetPosition, isTurningAround);
		if (isTurningAround) { m_timer = 0.0f; return; }  // 回り終わるまで撃たない
	}

	m_timer += elapsedTime;

	if (m_state == State::Aim && m_timer >= AIM_DURATION) { m_state = State::Warn; m_timer = 0.0f; }
	else if (m_state == State::Warn && m_timer >= WARN_DURATION) { m_state = State::Rest; m_timer = 0.0f; Fire(tankPosition); }
	else if (m_state == State::Rest && m_timer >= REST_DURATION) { m_state = State::Aim;  m_timer = 0.0f; }
}


/// <summary>
/// 描画
/// </summary>
void TankCannon::Render(const Vector2D& tankPosition, bool isBroken) const
{
	// 真上を超えたら右向きなので、上下を反転する
	const double scaleY = (m_angleDegree > 90.0f) ? -1.0 : 1.0;

	// 画像のハンドルを選ぶ
	const int handle = isBroken ? m_brokenHandle : m_handle;
	DrawRotaGraph3(
		static_cast<int>(tankPosition.x + PIVOT_OFFSET.x),
		static_cast<int>(tankPosition.y + PIVOT_OFFSET.y),
		IMAGE_PIVOT_X, IMAGE_PIVOT_Y,
		1.0, scaleY,
		m_angleDegree * DX_PI_F / 180.0f,
		handle, TRUE);


	if (m_state == State::Warn)
	{
		DrawCircle(static_cast<int>(tankPosition.x + PIVOT_OFFSET.x),
			static_cast<int>(tankPosition.y + PIVOT_OFFSET.y), 10, GetColor(255, 0, 0), TRUE);
	}

	// 弾丸があれば描画
	if (m_shell)
	{
		DrawCircle(
			static_cast<int>(m_shell->position.x),
			static_cast<int>(m_shell->position.y),
			SHELL_RADIUS, GetColor(255, 200, 0), TRUE);
	}
}


/// <summary>
/// 砲弾が指定の円と当たっているか判定する
/// </summary>
/// <param name="center">判定する円の中心座標</param>
/// <param name="radius">判定する円の半径</param>
/// <returns>当たっていればtrue</returns>
bool TankCannon::IsShellHit(const Vector2D& center, float radius) const
{
	if (!m_shell) return false;

	const float dx = center.x - m_shell->position.x;
	const float dy = center.y - m_shell->position.y;
	const float r = radius + SHELL_RADIUS;
	return (dx * dx + dy * dy) < (r * r);
}





#pragma region 内部実装
/// <summary>
/// 主砲を回す
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="tankPosition">Tankの位置</param>
/// <param name="targetPosition">ターゲットの位置</param>
/// <param name="isTurningAround">旋回中か</param>
void TankCannon::Turn(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool& isTurningAround)
{
	const float dx = targetPosition.x - (tankPosition.x + PIVOT_OFFSET.x);
	const float dy = targetPosition.y - (tankPosition.y + PIVOT_OFFSET.y);

	// 水平から何度上か（画面は下が＋なので、dy を反転する）
	float elevation = std::atan2(-dy, std::abs(dx)) * 180.0f / DX_PI_F;
	elevation = std::clamp(elevation, -20.0f, 90.0f);

	// 右側なら、左右を反転した角度にする
	const float targetDegree = (dx < 0.0f) ? elevation : 180.0f - elevation;

	const float maxStep = TURN_SPEED * elapsedTime;

	// 反対側へ回っている途中か
	isTurningAround = 
		(m_angleDegree > 90.0f && m_angleDegree < 135.0f)
		|| ((m_angleDegree > 90.0f) != (targetDegree > 90.0f));

	m_angleDegree += std::clamp(targetDegree - m_angleDegree, -maxStep, maxStep);
}


/// <summary>
/// 撃つ
/// </summary>
/// <param name="tankPosition">Tankの位置</param>
void TankCannon::Fire(const Vector2D& tankPosition)
{
	const float radian = m_angleDegree * DX_PI_F / 180.0f;
	const float dirX = -std::cos(radian);  // 0度は左向き
	const float dirY = -std::sin(radian);  // 画面は上がマイナス

	m_shell = Shell{
		{ tankPosition.x + PIVOT_OFFSET.x + dirX * MUZZLE_LENGTH,
		  tankPosition.y + PIVOT_OFFSET.y + dirY * MUZZLE_LENGTH },
		{ dirX * SHELL_SPEED, dirY * SHELL_SPEED }
	};
}


/// <summary>
/// 弾丸を更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void TankCannon::UpdateShell(float elapsedTime)
{
	if (!m_shell) return;

	m_shell->position.x += m_shell->velocity.x * elapsedTime;
	m_shell->position.y += m_shell->velocity.y * elapsedTime;

	const Vector2D& p = m_shell->position;
	if (p.x < 0.0f || p.x > 1280.0f || p.y < 0.0f || p.y > 720.0f) m_shell.reset();
}
#pragma endregion