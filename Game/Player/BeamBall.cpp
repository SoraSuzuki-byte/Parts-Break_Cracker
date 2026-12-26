/**
 * @file   BeamBall.cpp
 *
 * @brief  ビームボールに関するソースファイル
 */
#include "pch.h"
#include "BeamBall.h"

#include "Game/Screen.h"


/// <summary>
/// 発射する
/// </summary>
void BeamBall::Fire(const Vector2D& position, bool facingRight, int attackId)
{
	m_position = position;
	m_velocityX = facingRight ? SPEED : -SPEED;
	m_isActive = true;
	m_attackId = attackId;
}


/// <summary>
/// 移動し、画面外に出たら消す
/// </summary>
void BeamBall::Update(float elapsedTime)
{
	if (!m_isActive) return;

	m_position.x += m_velocityX * elapsedTime;

	const bool isOutOfScreen =
		m_position.x < -RADIUS ||
		m_position.x > static_cast<float>(Screen::WIDTH) + RADIUS;

	if (isOutOfScreen)
	{
		Deactivate();
	}
}


/// <summary>
/// 描画（テクスチャ実装までの仮表示）
/// </summary>
void BeamBall::Render() const
{
	if (!m_isActive) return;

	const int x = static_cast<int>(m_position.x);
	const int y = static_cast<int>(m_position.y);

	DrawCircle(x, y, static_cast<int>(RADIUS), GetColor(80, 180, 255), TRUE);
	DrawCircle(x, y, static_cast<int>(RADIUS * 0.5f), GetColor(255, 255, 255), TRUE);
}
