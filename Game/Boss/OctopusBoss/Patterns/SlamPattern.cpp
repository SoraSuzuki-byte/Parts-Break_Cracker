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

// このファイルでのみ使える
namespace
{
    // 触手の根元の座標
	constexpr float ROOT_LEFT_X = -100.0f;  // 左の画面外
	constexpr float ROOT_RIGHT_X = 1380.0f; // 右の画面外
	constexpr float ROOT_Y = 720.0f;

	constexpr float SWING_TIME = 4.0f;   // 振り下ろしの時間(秒)

	constexpr float CHANCE_TIME  = 5.0f;  // 後隙のチャンス時間(秒)
	constexpr float RETREAT_TIME = 1.5f;  // 縮む時間(秒)

	constexpr float BEND_MAX = 0.3f;  // 振り下ろし開始時の曲がり(ラジアン/節)
}

/// <summary>
/// 攻撃の開始処理
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
void SlamPattern::Begin(AttackContext& context)
{
	// 有効化
	context.slamTentacle.SetActive(true);

	bool isLeft = true;
	// 左側にPlayerが居たら
	if (context.playerPosition.x <= Screen::CENTER_X)
	{
		isLeft = false;
		m_startAngle = -DX_PI_F / 2.0f;// 真上（-90°）は半円（180°）の半分 → DX_PI_F / 2.0f（マイナスなら -DX_PI_F / 2.0f）
		m_endAngle   = 0.0f;
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_LEFT_X, ROOT_Y });
	}
	else
	{
		m_startAngle = DX_PI_F * 1.5f; // 270°（3/2π）は半円の1.5倍 → DX_PI_F * 1.5f
		m_endAngle   = DX_PI_F;
		context.slamTentacle.SetHomeRoot(Vector2D{ ROOT_RIGHT_X, ROOT_Y });
	}


	m_step = Step::Swing;
	m_stepTimer = 0.0f;

	// 触手の伸び具合を設定
	context.slamTentacle.SetLengthScale(1.0f);

	// 根の向きを、上向きに設定
	context.slamTentacle.SetRootAngle(m_startAngle);
	
	// 揺れの向きの設定（ひだりなら1.0f） 
	context.slamTentacle.SetWaveSign(isLeft ? 1.0f : -1.0f);

	// 攻撃フラグを有効化
	context.slamTentacle.SetAttacking(true);
}





/// <summary>
/// 更新
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void SlamPattern::Update(AttackContext& context, float elapsedTime)
{
	// Stepタイマーに経過時間を加算
	m_stepTimer += elapsedTime;

	switch (m_step)
	{
		// 振り下ろしStep
		case Step::Swing:
		{
			// 振りおろしの時間で、進んだ何割（1を超えない）
			const float t = std::min(m_stepTimer / SWING_TIME, 1.0f);

			// 速くなっていくイージング（振り下ろしの勢い）
			const float eased = t * t;

			// 現在の角度にする
			const float angle = m_startAngle + (m_endAngle - m_startAngle) * eased;
			context.slamTentacle.SetRootAngle(angle);

			// 曲がりが、だんだん真っすぐになる
			WaveParams wave;
			wave.bend = BEND_MAX * (1.0f - t);
			context.slamTentacle.SetWaveShape(wave);

			// Stepの切り替え
			if (t >= 1.0f) {
				context.slamTentacle.SetAttacking(false);
				ChangeStep(Step::Chance);
			}
			break;
		}

		// チャンスStep
		case Step::Chance:
		{
			// Stepの切り替え
			if (m_stepTimer >= CHANCE_TIME) {
				ChangeStep(Step::Retreat);
			}
			break;
		}

		// 引き下がるStep
		case Step::Retreat:
		{
			// 引き下がりの時間で、進んだ何割（1を超えない）
			const float t = std::min(m_stepTimer / RETREAT_TIME, 1.0f);

			// 伸び具合を設定
			context.slamTentacle.SetLengthScale(1.0f - t);

			// Stepの切り替え
			if (t >= 1.0f) {
				ChangeStep(Step::Done);
			}
			break;
		}

		case Step::Done:
			break;
	}
}





/// <summary>
/// 攻撃が終わったか？
/// </summary>
/// <returns>攻撃が完了していれば true、継続中なら false</returns>
bool SlamPattern::IsFinished() const
{
	return m_step == Step::Done;
}





/// <summary>
/// 攻撃の終了処理
/// </summary>
/// <param name="context">攻撃パターンのコンテキスト</param>
void SlamPattern::End(AttackContext& context)
{
	context.slamTentacle.SetAttacking(false);
}





/// <summary>
/// 今の動きをやめて、縮む段階へ移る
/// </summary>
void SlamPattern::Cancel(AttackContext& context)
{
	// すでに縮んでいる・終わっているなら何もしない
	if (m_step == Step::Retreat || m_step == Step::Done) return;

	context.slamTentacle.SetAttacking(false);
	ChangeStep(Step::Retreat);
}





/// <summary>
/// ステップの切り替え
/// </summary>
/// <param name="next">切り替える次のステップ</param>
void SlamPattern::ChangeStep(Step next)
{
	m_step = next;
	m_stepTimer = 0.0f; // タイマーをリセット
}