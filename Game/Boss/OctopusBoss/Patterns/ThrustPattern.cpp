///*
//	@file   ThrustPattern.cpp
//	@brief  突きパターン
//	@author 鈴木蒼良
//	@date   2026年12月20日
//*/
#include "pch.h"
#include "ThrustPattern.h"
#include "Game/Boss/OctopusBoss/Tentacle.h"
#include "AttackContext.h"
#include "Game/Screen.h"

// このファイルでのみ使える
namespace
{
	constexpr float ROOT_LEFT_X = -100.0f;
	constexpr float ROOT_RIGHT_X = 1380.0f;
	constexpr float MIN_Y = 100.0f, MAX_Y = 700.0f; // 狙える高さの範囲

	constexpr float WINDUP_TIME = 1.8f;  // 予備動作(秒)
	constexpr float THRUST_TIME = 0.15f; // 突きの速さ(秒)
	constexpr float CHANCE_TIME = 2.0f;  // 後隙(秒)
	constexpr float RETREAT_TIME = 0.5f;  // 縮む時間(秒)

	constexpr float WINDUP_SCALE = 0.3f;  // 予備動作で出る長さの割合
}

void ThrustPattern::Begin(AttackContext& context)
{
	// プレイヤーと同じ側から突く
	m_isFromLeft = (context.playerPosition.x <= Screen::CENTER_X);

	m_step = Step::Windup;
	m_stepTimer = 0.0f;
	m_retreatStartScale = 1.0f;
	m_rootY = std::clamp(context.playerPosition.y, MIN_Y, MAX_Y);

	Tentacle& tentacle = context.thrustTentacle;
	tentacle.SetActive(true);
	tentacle.SetRootAngle(m_isFromLeft ? 0.0f : DX_PI_F);
	tentacle.SetLengthScale(0.0f);
}

void ThrustPattern::Update(AttackContext& context, float elapsedTime)
{
	m_stepTimer += elapsedTime;
	Tentacle& tentacle = context.thrustTentacle;

	switch (m_step)
	{
		case Step::Windup:
		{
			// 高さはプレイヤーを追う（突きの直前に固定される）
			m_rootY = std::clamp(context.playerPosition.y, MIN_Y, MAX_Y);

			const float t = std::min(m_stepTimer / WINDUP_TIME, 1.0f);
			tentacle.SetLengthScale(WINDUP_SCALE * t);
			if (t >= 1.0f) {
				tentacle.SetAttacking(true);
				ChangeStep(Step::Thrust);
			}
			break;
		}
		case Step::Thrust:
		{
			const float t = std::min(m_stepTimer / THRUST_TIME, 1.0f);
			tentacle.SetLengthScale(WINDUP_SCALE + (1.0f - WINDUP_SCALE) * t);
			if (t >= 1.0f) {
				tentacle.SetAttacking(false);
				ChangeStep(Step::Chance);
			}
			break;
		}
		case Step::Chance:
			if (m_stepTimer >= CHANCE_TIME) ChangeStep(Step::Retreat);
			break;

		case Step::Retreat:
		{
			const float t = std::min(m_stepTimer / RETREAT_TIME, 1.0f);
			tentacle.SetLengthScale(m_retreatStartScale * (1.0f - t));
			if (t >= 1.0f) ChangeStep(Step::Done);
			break;
		}
		case Step::Done:
			break;
	}

	// 根元の位置は毎フレーム反映する（Windup 中だけ高さが変わる）
	const float rootX = m_isFromLeft ? ROOT_LEFT_X : ROOT_RIGHT_X;
	tentacle.SetHomeRoot(Vector2D{ rootX, m_rootY });
}

bool ThrustPattern::IsFinished() const
{
	return m_step == Step::Done;
}

void ThrustPattern::End(AttackContext& context)
{
	context.thrustTentacle.SetAttacking(false);
	context.thrustTentacle.SetActive(false);
}


/// <summary>
/// 今の動きをやめて、縮む段階へ移る
/// </summary>
void ThrustPattern::Cancel(AttackContext& context)
{
	// すでに縮んでいる・終わっているなら何もしない
	if (m_step == Step::Retreat || m_step == Step::Done) return;

	Tentacle& tentacle = context.thrustTentacle;
	tentacle.SetAttacking(false);
	m_retreatStartScale = tentacle.GetLengthScale(); // 今の長さから縮む
	ChangeStep(Step::Retreat);
}

void ThrustPattern::ChangeStep(Step next)
{
	m_step = next;
	m_stepTimer = 0.0f;
}