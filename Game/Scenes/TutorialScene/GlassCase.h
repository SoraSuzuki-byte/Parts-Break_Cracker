/*
    @file   GlassCase.h
    @brief  プレイヤーを閉じ込めるガラスケース
    @author 鈴木蒼良
    @date   2026年12月28日
*/

#pragma once
#include "Game/Common/Animator.h"

struct GameContext;
class Player;

class GlassCase final
{
private:
    static constexpr int HITS_TO_BREAK = 3;  // 割れるまでの攻撃回数

    void KeepInside(Player& player) const;
    void CheckAttack(const Player& player);
    void Draw(int handle) const;

    GameContext& m_gameContext;
    Animator m_breakAnimator;
    Vector2D m_center{};
    int m_hitCount = 0;
    int m_lastHitAttackId = -1;  // 同じ攻撃が何度も当たるのを防ぐ

public:
    explicit GlassCase(GameContext& gameContext);

    // 床の上の指定した X 位置に置く
    void Initialize(float centerX);

    // 押し戻し、攻撃判定、割れるアニメーションの更新
    void Update(Player& player, float elapsedTime);

    void RenderBack() const;   // 割れた後のフレーム
    void RenderFront() const;  // ガラスと破片

    bool IsBroken() const { return m_hitCount >= HITS_TO_BREAK; }

};
