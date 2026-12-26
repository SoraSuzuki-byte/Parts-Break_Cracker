/*
	@file   OctopusFace.cpp
	@brief  オクタパスの顔クラスのソースファイル
	@author 鈴木蒼良
	@date   2026年12月7日
*/
#include <cmath>

#include "pch.h"
#include "OctopusFace.h"
#include "Game/Common/GameContext.h" 
#include "Library/MyLib/MyLibCircleCollision.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
/// <param name="homeCenter">揺れの基準位置（中心座標）</param>
OctopusFace::OctopusFace(GameContext& gameContext, const Vector2D& homeCenter)
	: m_gameContext{ gameContext }
	, m_homeCenter{ homeCenter }
{
}



/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusFace::Update(float elapsedTime)
{
	m_time += elapsedTime;
	m_swayOffsetY = std::sin(m_time * SWAY_SPEED) * SWAY_AMPLITUDE;
}



/// <summary>
/// 描画
/// </summary>
void OctopusFace::Render() const
{
	const Vector2D c = GetCenter();

	const sora::GraphicsID imageId = m_isAttacking
		? sora::GraphicsID::OctopusFaceAttack
		: sora::GraphicsID::OctopusFace;
	const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(imageId);	

	if (handle != (-1))
	{
		int width = 0;
		int height = 0;
		GetGraphSize(handle, &width, &height);
		const double scale = IMAGE_SIZE / width;

		DrawRotaGraph(static_cast<int>(c.x), static_cast<int>(c.y), scale, 0.0, handle, TRUE,
			m_isFacingRight ? TRUE : FALSE);// 条件式 ? 真のときの値 : 偽のときの値

	}

	if (m_gameContext.m_isDebugDraw)
	{
		DrawCircle(static_cast<int>(c.x), static_cast<int>(c.y),
			static_cast<int>(COLLISION_RADIUS), GetColor(0, 255, 0), FALSE);

		const Vector2D forehead = GetForeheadPosition();
		DrawCircle(static_cast<int>(forehead.x), static_cast<int>(forehead.y),
			static_cast<int>(FOREHEAD_RADIUS), GetColor(255, 255, 0), FALSE);
	}
}





/// <summary>
/// 円形との当たり判定を行い、めり込み解消用の押し出しベクトルを計算する
/// </summary>
/// <param name="center">判定対象の円の中心座標</param>
/// <param name="radius">判定対象の円の半径</param>
/// <param name="pushOut">衝突時にめり込みを押し出すベクトル（出力）</param>
/// <returns>衝突していれば true </returns>
bool OctopusFace::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut) const
{
	const Vector2D c = GetCenter();
	const float dx = center.x - c.x;
	const float dy = center.y - c.y;
	const float r = COLLISION_RADIUS + radius;
	const float distSq = dx * dx + dy * dy;

	if (distSq >= r * r) return false;

	// 中心がほぼ一致 → 上に押し出す（BossPart と同じ扱い）
	if (distSq < 0.0001f)
	{
		pushOut = Vector2D{ 0.0f, -r };
		return true;
	}

	const float dist = std::sqrt(distSq);
	const float depth = r - dist;
	pushOut = Vector2D{ (dx / dist) * depth, (dy / dist) * depth };
	return true;
}






/// <summary>
/// 揺れを反映した現在の中心座標を取得する
/// </summary>
/// <returns>現在の中心座標</returns>
Vector2D OctopusFace::GetCenter() const
{
	// 揺れ込みの現在位置（描画と判定で同じ座標を使う）
	return Vector2D{ m_homeCenter.x, m_homeCenter.y + m_swayOffsetY };
}





/// <summary>
/// おでこの位置をゲット
/// </summary>
Vector2D OctopusFace::GetForeheadPosition() const
{
	// 向きに合わせて、X のずれを反転する
	const float offsetX = m_isFacingRight ? FOREHEAD_OFFSET.x : -FOREHEAD_OFFSET.x;
	return m_homeCenter + Vector2D{ offsetX, FOREHEAD_OFFSET.y };
}






/// <summary>
/// 円がおでこに当たっているか？
/// </summary>
bool OctopusFace::IsHitForehead(const Vector2D& center, float radius) const
{
	////ここでは、円と円の当たり判定を、自作ライブラリを用いて行っているッ！！！！
	// 円を２つ作る（構造体）
	const mylib::BoundingCircle forehead{
			GetForeheadPosition(),
			FOREHEAD_RADIUS
	};
	const mylib::BoundingCircle attack{
		center,
		radius
	};

	// 円と円の当たり判定（ライブラリの）
	return mylib::IsCircleHit(forehead, attack);
}






