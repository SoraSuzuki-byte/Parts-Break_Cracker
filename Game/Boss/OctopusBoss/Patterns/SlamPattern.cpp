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

// 触手の根元の座標
namespace
{
	constexpr float ROOT_LEFT_X = -100.0f;  // 左の画面外
	constexpr float ROOT_RIGHT_X = 1380.0f;  // 右の画面外
	constexpr float ROOT_Y = 720.0f;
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
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_LEFT_X, ROOT_Y });
		context.slamTentacle.SetRootAngle(0.0f);       // 右向き
	}
	else
	{
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_RIGHT_X, ROOT_Y });
		context.slamTentacle.SetRootAngle(DX_PI_F);    // 左向き
	}
}





/// <summary>
/// 更新
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void SlamPattern::Update(AttackContext& context, float elapsedTime)
{
}





/// <summary>
/// 攻撃が終わったか？
/// </summary>
/// <returns>攻撃が完了していれば true、継続中なら false</returns>
bool SlamPattern::IsFinished() const
{
	return true;   // 今は仮
}





/// <summary>
/// 攻撃の終了処理
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
void SlamPattern::End(AttackContext& context)
{
}