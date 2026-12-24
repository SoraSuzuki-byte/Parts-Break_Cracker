///*
//	@file   ThrustPattern.h
//	@brief  突きパターン
//	@author 鈴木蒼良
//	@date   2026年12月20日
//*/
#pragma once
#include "AttackPattern.h"
#include "Library/GameMath.h"

class ThrustPattern : public AttackPattern
{
private:
	enum class Step { Windup, Thrust, Chance, Retreat, Done };

	Step  m_step{ Step::Windup };
	float m_stepTimer{ 0.0f };  // 今の段階の経過時間
	bool  m_isFromLeft{ true }; // 左の画面外から出るか
	float m_rootY{ 0.0f };      // 根元の高さ
	float m_retreatStartScale{ 1.0f }; // 縮み始めた時の長さ


public:
	void Begin(AttackContext& context) override;
	void Update(AttackContext& context, float elapsedTime) override;
	bool IsFinished() const override;
	void End(AttackContext& context) override;

	/// <summary>
	/// 今の動きをやめて、縮む段階へ移る
	/// </summary>
	void Cancel(AttackContext& context) override;
private:
	void ChangeStep(Step next);
};