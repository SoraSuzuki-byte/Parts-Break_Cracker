/*
    @file   SwitchDoor.cpp
    @brief  ビームボールで作動するスイッチと、連動する扉
    @author 鈴木蒼良
    @date   2026年12月29日
*/

#include "pch.h"
#include "SwitchDoor.h"

#include "Game/Common/GameContext.h"
#include "Game/Player/Player.h"
#include "Library/MyLib/MyLibCircleCollision.h"

namespace
{
    constexpr float SWITCH_RADIUS = 30.0f;

    constexpr float DOOR_HALF_WIDTH = 50.0f;
    constexpr float DOOR_HEIGHT = 200.0f;
}

SwitchDoor::SwitchDoor(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

void SwitchDoor::Initialize(const Vector2D& switchPosition, const Vector2D& doorBottomCenter)
{
    m_switchPosition = switchPosition;
    m_doorBottomCenter = doorBottomCenter;
    m_isOpen = false;
}

void SwitchDoor::Update(Player& player)
{
    if (m_isOpen) return;

    CheckSwitch(player);
    BlockPlayer(player);
}

// ビームボールがスイッチに当たったら、扉を開ける
void SwitchDoor::CheckSwitch(Player& player)
{
    BeamBall& beamBall = player.GetBeamBall();
    if (!beamBall.IsActive()) return;

    const mylib::BoundingCircle ball{ beamBall.GetPosition(), beamBall.GetRadius() };
    const mylib::BoundingCircle button{ m_switchPosition, SWITCH_RADIUS };
    if (!mylib::IsCircleHit(ball, button)) return;

    beamBall.OnHit();
    m_isOpen = true;
}

// 閉じた扉は壁にする
void SwitchDoor::BlockPlayer(Player& player) const
{
    const float playerRight = player.GetBodyCenter().x + player.GetBodyRadius();
    const float overlap = playerRight - (m_doorBottomCenter.x - DOOR_HALF_WIDTH);
    if (overlap > 0.0f)
    {
        player.ApplyPushOut(Vector2D{ -overlap, 0.0f });
    }
}

bool SwitchDoor::IsPassed(const Player& player) const
{
    const Vector2D center = player.GetBodyCenter();

    const bool isReached = center.x + player.GetBodyRadius() >= m_doorBottomCenter.x;
    const bool isDoorHeight = center.y >= m_doorBottomCenter.y - DOOR_HEIGHT;

    return m_isOpen && isReached && isDoorHeight;
}

void SwitchDoor::Render() const
{
    RenderSwitch();
    RenderDoor();
}

// スイッチは画像の中心を、当たり判定の中心に合わせる
void SwitchDoor::RenderSwitch() const
{
    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(
        m_isOpen ? sora::GraphicsID::SwitchOn : sora::GraphicsID::SwitchOff);

    DrawRotaGraph(static_cast<int>(m_switchPosition.x), static_cast<int>(m_switchPosition.y),
        1.0, 0.0, handle, TRUE);
}

// 扉は画像の下端を、床に合わせる
void SwitchDoor::RenderDoor() const
{
    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(
        m_isOpen ? sora::GraphicsID::DoorOpen : sora::GraphicsID::DoorClosed);

    int width = 0;
    int height = 0;
    if (GetGraphSize(handle, &width, &height) == -1) return;

    DrawGraph(static_cast<int>(m_doorBottomCenter.x) - width / 2,
        static_cast<int>(m_doorBottomCenter.y) - height,
        handle, TRUE);
}