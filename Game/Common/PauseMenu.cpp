/*
 * @file   PauseMenu.cpp
 * @brief  ポーズメニュークラス
 * @author 鈴木蒼良
 * @date   2026年12月30日
 */

#include "pch.h"
#include "PauseMenu.h"
#include "GameContext.h"

PauseMenu::PauseMenu(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

void PauseMenu::Update(int keyTrigger)
{
    if (keyTrigger & PAD_INPUT_9)  // ESCキー
    {
        m_state = IsActive() ? State::Closed : State::Open;
    }
}

void PauseMenu::Render() const
{
    if (!IsActive()) return;

    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(
        sora::GraphicsID::Pause);
    DrawGraph(0, 0, handle, TRUE);
}