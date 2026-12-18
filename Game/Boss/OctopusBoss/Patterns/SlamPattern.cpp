///*
//	@file   SlamPattern.cpp
//	@brief  叩きつけパターン
//	@author 鈴木蒼良
//	@date   2026年12月18日
//*/
#include "pch.h"
#include "SlamPattern.h"
#include "Game/Boss/OctopusBoss/Tentacle.h"
#include "AttackContext.h"
#include "Game/Screen.h"

namespace
{
    // 触手の根元の座標
	constexpr float ROOT_LEFT_X = -100.0f;  // 左の画面外
	constexpr float ROOT_RIGHT_X = 1380.0f; // 右の画面外
	constexpr float ROOT_Y = 720.0f;

	constexpr float SWING_TIME = 0.4f;   // 振り下ろしの時間(秒)
}

/// <summary>
/// 攻撃の開始処理
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
void SlamPattern::Begin(AttackContext& context)
{
	// 左側にPlayerが居たら
	if (context.playerPosition.x <= Screen::CENTER_X)
	{
		m_startAngle = -DX_PI_F / 2.0f;// 真上（-90°）は半円（180°）の半分 → DX_PI_F / 2.0f（マイナスなら -DX_PI_F / 2.0f）
		m_endAngle   = 0.2f;
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_LEFT_X, ROOT_Y });
	}
	else
	{
		m_startAngle = DX_PI_F * 1.5f; // 270°（3/2π）は半円の1.5倍 → DX_PI_F * 1.5f
		m_endAngle   = DX_PI_F - 0.2f;
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_RIGHT_X, ROOT_Y });
	}

	// 経過時間のリセット
	m_elapsed = 0.0f;

	// 根の向きを、上向きに設定
	context.slamTentacle.SetRootAngle(m_startAngle);
}





/// <summary>
/// 更新
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void SlamPattern::Update(AttackContext& context, float elapsedTime)
{
	// 経過時間を加算
	m_elapsed += elapsedTime;

	// 振りおろしの時間で、進んだ何割（1を超えない）
	const float t = std::min(m_elapsed / SWING_TIME, 1.0f);

	// 現在の角度にする
	const float angle = m_startAngle + (m_endAngle - m_startAngle) * t;
	context.slamTentacle.SetRootAngle(angle);
}





/// <summary>
/// 攻撃が終わったか？
/// </summary>
/// <returns>攻撃が完了していれば true、継続中なら false</returns>
bool SlamPattern::IsFinished() const
{
	// 経過時間が、スイング_タイム以上ならtrue
	return m_elapsed >= SWING_TIME;
}





/// <summary>
/// 攻撃の終了処理
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
void SlamPattern::End(AttackContext& context)
{
}