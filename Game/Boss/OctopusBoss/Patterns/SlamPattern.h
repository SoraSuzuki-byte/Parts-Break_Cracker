///*
//	@file   SlamPattern.h
//	@brief  叩きつけパターン
//	@author 鈴木蒼良
//	@date   2026年12月18日
//*/
#pragma once
#include "AttackPattern.h"
#include "Library/GameMath.h"

class Tentacle;

class SlamPattern : public AttackPattern
{
private:


public:
	/// <summary>
	/// 攻撃の開始処理
	/// </summary>
	/// <param name="context">攻撃パターンのコンテキスト</param>
	void Begin(AttackContext& context) override;


	/// <summary>
	/// 更新
	/// </summary>
	/// <param name="context">攻撃パターンのコンテキスト</param>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void Update(AttackContext& context, float elapsedTime) override;

	
	/// <summary>
	/// 攻撃が終わったか？
	/// </summary>
	/// <returns>攻撃が完了していれば true、継続中なら false</returns>
	bool IsFinished() const override;


	/// <summary>
	/// 攻撃の終了処理
	/// </summary>
	/// <param name="context">攻撃パターンのコンテキスト</param>
	void End(AttackContext& context) override;
};