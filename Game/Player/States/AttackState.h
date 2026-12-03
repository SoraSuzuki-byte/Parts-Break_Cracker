/**
 * @file   AttackState.h
 *
 * @brief  プレイヤーのAttack状態のヘッダファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月5日
 */
#pragma once
#include "Game/Player/States/PlayerState.h"// 基底クラスを継承するので必須
#include "Game/Common/GameContext.h"
class Player;

 /**
  * @brief 攻撃（赤）
  */
class AttackState : public PlayerState
{
private:
	float m_timer = 0.0f;   ///< 攻撃の残り時間（この状態だけが持つデータ）

	// GameContextの参照
	//GameContext& m_gameContext;


public:
	void Enter(Player& player) override;

	// 更新
	PlayerState* Update(Player& player, float elapsedTime) override;

	// エフェクト描画
	void RenderEffect(const Player& player) const override;

	unsigned int GetBodyColor() const override;

	// このStateで再生するアニメ
	sora::AnimationID GetAnimationID() const override { return sora::AnimationID::SlimeAttack; }
	float GetFrameTime() const override { return 0.08f; }
	bool  IsLoopAnimation() const override { return false; }   // 1回だけ再生

	const wchar_t* GetName() const override { return L"Attack"; }
	void Exit(Player& player) override;
};

