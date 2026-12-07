/*
	@file   OctopusFace.h
	@brief  オクタパスの顔クラスのヘッダーファイル
	@author 鈴木蒼良
	@date   2026年12月7日
*/


#pragma once
#include "Library/GameMath.h"
struct GameContext;


/// <summary>
/// タコ型ボスの顔（本体）
/// </summary>
class OctopusFace
{
private:
	static constexpr float IMAGE_SIZE = 300.0f;  // 画像の表示サイズ
	static constexpr float COLLISION_RADIUS = 140.0f;  // 当たり判定の半径
	static constexpr float SWAY_AMPLITUDE = 12.0f;   // 上下の揺れ幅(px)
	static constexpr float SWAY_SPEED = 2.0f;    // 揺れの速さ(rad/秒)

	GameContext& m_gameContext;
	Vector2D m_homeCenter;  // 揺れの基準位置
	float    m_swayOffsetY{};
	float    m_time{};
	int      m_lastAttackId{};



public:
	OctopusFace(GameContext& gameContext, const Vector2D& homeCenter);
	~OctopusFace() = default;

	void Update(float elapsedTime);
	void Render() const;

	// プレイヤーとの押し出し判定
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut) const;

	// プレイヤーの攻撃判定（初めて当たったときだけ true）
	bool TakeDamageByCircle(const Vector2D& center, float radius, int attackId);

	Vector2D GetCenter() const;
	float    GetRadius() const { return COLLISION_RADIUS; }


	/// <summary>
	/// 揺れの基準位置を設定
	/// </summary>
	/// <param name="center">設定する位置</param>
	void SetHomeCenter(const Vector2D& center) { m_homeCenter = center; }
};