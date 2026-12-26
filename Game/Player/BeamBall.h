/**
 * @file   BeamBall.h
 *
 * @brief  ビームボールに関するヘッダファイル
 */
#pragma once

#include "Library/GameMath.h"

/**
 * @brief プレイヤーが発射するビームボール（仮の見た目は円）
 */
class BeamBall
{
private:
	static constexpr float SPEED = 900.0f; ///< 移動速度（ピクセル/秒）
	static constexpr float RADIUS = 24.0f;  ///< 半径

	Vector2D m_position{};
	float    m_velocityX{};
	bool     m_isActive{};
	int  m_attackId{};

public:
	/// <summary>
	/// 攻撃IDをゲット
	/// </summary>
	/// <returns>攻撃ID</returns>
	int  GetAttackId() const { return m_attackId; }

	/// <summary>発射する</summary>
	/// <param name="position">発射位置</param>
	/// <param name="facingRight">右向きに飛ばすか</param>
	void Fire(const Vector2D& position, bool facingRight, int attackId);

	void Update(float elapsedTime);
	void Render() const;

	// 消す（敵に当たったとき、初期化のとき）
	void Deactivate() { m_isActive = false; }

	// 当たり判定で使う情報
	bool     IsActive() const    { return m_isActive; }
	Vector2D GetPosition() const { return m_position; }
	float    GetRadius() const   { return RADIUS; }

};
