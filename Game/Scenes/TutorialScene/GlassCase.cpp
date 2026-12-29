/*
    @file   GlassCase.cpp
    @brief  プレイヤーを閉じ込めるガラスケース
    @author 鈴木蒼良
    @date   2026年12月28日
*/

#include "pch.h"
#include "GlassCase.h"

#include <algorithm>
#include <array>

#include "Game/GameConstants.h"
#include "Game/Common/GameContext.h"
#include "Game/Player/Player.h"
#include "Library/MyLib/MyLibCircleCollision.h"

namespace
{
    // ガラスケースの大きさ（画像に合わせて調整する）
    constexpr float HALF_WIDTH = 118.0f;
    constexpr float HEIGHT = 220.0f;

    // 中で攻撃すれば、向きや位置に関係なく当たる大きさ
    constexpr float HIT_RADIUS = HALF_WIDTH * 2.0f;

    constexpr float BREAK_FRAME_TIME = 0.05f;  // 割れるアニメーションの1コマの時間

    // アニメーションの位置の補正値
    constexpr float BREAK_OFFSET_Y = 20.0f;  // 大きいほど下にずれる
}

GlassCase::GlassCase(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

void GlassCase::Initialize(float centerX)
{
    m_center = { centerX, GameConstants::GROUND_Y - HEIGHT / 2.0f };
    m_hitCount = 0;
    m_lastHitAttackId = -1;
}

void GlassCase::Update(Player& player, float elapsedTime)
{
    if (IsBroken())
    {
        m_breakAnimator.Update(elapsedTime);
        return;
    }

    KeepInside(player);
    CheckAttack(player);
}

// プレイヤーをガラスの内側に押し戻す
void GlassCase::KeepInside(Player& player) const
{
    const Vector2D center = player.GetBodyCenter();
    const float radius = player.GetBodyRadius();

    // 体の中心が動ける範囲
    const float minX = m_center.x - HALF_WIDTH + radius;
    const float maxX = m_center.x + HALF_WIDTH - radius;
    const float minY = m_center.y - HEIGHT / 2.0f + radius;

    const Vector2D pushOut{
        std::clamp(center.x, minX, maxX) - center.x,
        std::max(center.y, minY) - center.y };

    // 天井にぶつかったら上昇を止める
    if (pushOut.y > 0.0f)
    {
        player.SetVelocityY(0.0f);
    }
    player.ApplyPushOut(pushOut);
}

// 攻撃判定。最後の1回で割れるアニメーションを開始する
void GlassCase::CheckAttack(const Player& player)
{
    if (!player.CanDealAttackDamage()) return;
    if (player.GetAttackId() == m_lastHitAttackId) return;

    const mylib::BoundingCircle attack{ player.GetAttackCenter(), player.GetAttackRadius() };
    const mylib::BoundingCircle glass{ m_center, HIT_RADIUS };
    if (!mylib::IsCircleHit(attack, glass)) return;

    m_lastHitAttackId = player.GetAttackId();
    ++m_hitCount;

    if (IsBroken())
    {
        // 割れた：破壊音を鳴らして、アニメーションを開始
        m_gameContext.m_resourceManager.PlaySe(sora::SeID::GlassBreak, DX_PLAYTYPE_BACK);
        m_breakAnimator.Play(
            &m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::GlassBreak),
            BREAK_FRAME_TIME, false);
    }
    else
    {
        // まだ割れない：ヒビが入る音
        m_gameContext.m_resourceManager.PlaySe(sora::SeID::GlassDamage, DX_PLAYTYPE_BACK);
    }
}

void GlassCase::RenderBack() const
{
    if (!IsBroken()) return;

    Draw(m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::GlassFrame));
}

void GlassCase::RenderFront() const
{
    if (IsBroken())
    {
        const int handle = m_breakAnimator.GetCurrentHandle();
        if (!m_breakAnimator.IsFinished() && handle != -1)
        {
            DrawRotaGraph(static_cast<int>(m_center.x),
                static_cast<int>(m_center.y + BREAK_OFFSET_Y),
                1.0, 0.0, handle, TRUE);
        }
        return;
    }

    // 添字 = 攻撃が当たった回数
    const std::array<sora::GraphicsID, HITS_TO_BREAK> textures{
        sora::GraphicsID::GlassNormal,
        sora::GraphicsID::GlassCrackSmall,
        sora::GraphicsID::GlassCrackLarge };

    Draw(m_gameContext.m_resourceManager.GetGraphicsHandle(textures[m_hitCount]));
}

void GlassCase::Draw(int handle) const
{
    if (handle == -1) return;

    DrawRotaGraph(static_cast<int>(m_center.x), static_cast<int>(m_center.y),
        1.0, 0.0, handle, TRUE);
}
