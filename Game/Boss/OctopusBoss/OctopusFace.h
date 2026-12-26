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
	GameContext& m_gameContext;

	static constexpr float IMAGE_SIZE       = 300.0f;  // 画像の表示サイズ
	static constexpr float COLLISION_RADIUS = 140.0f;  // 当たり判定の半径
	static constexpr float SWAY_AMPLITUDE   = 12.0f;   // 上下の揺れ幅(px)
	static constexpr float SWAY_SPEED       = 2.0f;    // 揺れの速さ(rad/秒)

	// おでこの判定の、顔の中心からのずれ（向きによって左右反転する）
	static constexpr Vector2D FOREHEAD_OFFSET = { 40.0f, -60.0f };
	// おでこの判定の半径
	static constexpr float FOREHEAD_RADIUS    = 40.0f;


	// 揺れの基準位置
	Vector2D m_homeCenter;  

	// 現在のY方向の揺れオフセット
	float    m_swayOffsetY{};

	// 揺れアニメーションの経過時間
	float    m_time{};

	//最後に受けた攻撃ID（ 重複ヒット防止用）
	int      m_lastAttackId{};

	// 右向きか？
	bool m_isFacingRight{ false };

	// 攻撃中か？
	bool m_isAttacking{ false };


public:
	OctopusFace(GameContext& gameContext, const Vector2D& homeCenter);
	~OctopusFace() = default;

	void Update(float elapsedTime);
	void Render() const;

	// プレイヤーとの押し出し判定
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut) const;


	Vector2D GetCenter() const;
	float    GetRadius() const { return COLLISION_RADIUS; }


	/// <summary>
	/// 揺れの基準位置を設定
	/// </summary>
	/// <param name="center">設定する位置</param>
	void SetHomeCenter(const Vector2D& center) { m_homeCenter = center; }


	/// <summary>
	/// 顔を右向きにセット
	/// </summary>
	/// <param name="isRight"></param>
	void SetFacingRight(bool isRight) { m_isFacingRight = isRight; }


	/// <summary>
	/// 攻撃状態を設定する（画像とダメージ判定が変わる）
	/// </summary>
	/// <param name="isAttacking">攻撃中なら true</param>
	void SetAttacking(bool isAttacking) { m_isAttacking = isAttacking; }


	/// <summary>
	/// 攻撃状態かどうか
	/// </summary>
	bool IsAttacking() const { return m_isAttacking; }


	/// <summary>
	/// おでこの位置をゲット
	/// </summary>
	Vector2D GetForeheadPosition() const;


	/// <summary>
	/// 円がおでこに当たっているか？
	/// </summary>
	bool IsHitForehead(const Vector2D& center, float radius) const;
};