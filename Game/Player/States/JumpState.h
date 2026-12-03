/**
 * @file   JumpState.h
 *
 * @brief  プレイヤーのJump状態のヘッダファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月5日
 */
#pragma once
#include "AirState.h"// 基底クラスを継承するので必須
class Player;

 /**
  * @brief ジャンプ（黄）
  */
class JumpState : public AirState
{
public:
	void Enter(Player& player) override;
	unsigned int GetBodyColor() const override;

	// このStateで再生するアニメ
	virtual sora::AnimationID GetAnimationID() const { return sora::AnimationID::SlimeJump; }

	const wchar_t* GetName() const override { return L"Jump"; }
};


