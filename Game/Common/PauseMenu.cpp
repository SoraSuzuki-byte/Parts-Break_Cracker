/*
 * @file   PauseMenu.cpp
 * @brief  ポーズメニュークラス
 * @author 鈴木蒼良
 * @date   2026年12月30日
 */

#include "pch.h"
#include <algorithm>

#include "PauseMenu.h"
#include "GameContext.h"


namespace
{
    constexpr float HOLD_TIME = 2.0f;    // 満タンまでの秒数
    constexpr float RETURN_TIME = 1.0f;  // 空に戻る秒数

    // 「タイトルに戻る」の内側（見ながら調整）
    constexpr int GAUGE_LEFT = 230;
    constexpr int GAUGE_TOP = 193;
    constexpr int GAUGE_RIGHT = 680;
    constexpr int GAUGE_BOTTOM = 273;
    constexpr int GAUGE_ALPHA = 150;
}


PauseMenu::PauseMenu(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
/// <param name="keyTrigger">キートリガー入力</param>
void PauseMenu::Update(float elapsedTime, int keyTrigger)
{
    if (keyTrigger & PAD_INPUT_9)  // ESCキー
    {
        m_state = IsActive() ? State::Closed : State::Open;
        m_gauge = 0.0f;  // 開閉のたびに空にする
    }

    if (m_state == State::Open)
    {
        UpdateGauge(elapsedTime);
    }
}


void PauseMenu::Render() const
{
    if (!IsActive()) return;

    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(
        sora::GraphicsID::Pause);
    DrawGraph(0, 0, handle, TRUE);

    // ゲージを描画
    DrawGauge();
}


/// <summary>
/// ゲームの更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void PauseMenu::UpdateGauge(float elapsedTime)
{
    const bool isEnterHeld = CheckHitKey(KEY_INPUT_RETURN) != 0;
    const float delta = isEnterHeld
        ? elapsedTime / HOLD_TIME
        : -elapsedTime / RETURN_TIME;

    m_gauge = std::clamp(m_gauge + delta, 0.0f, 1.0f);
}


/// <summary>
/// ゲージの描画
/// </summary>
void PauseMenu::DrawGauge() const
{
    const int width = static_cast<int>((GAUGE_RIGHT - GAUGE_LEFT) * m_gauge);
    if (width <= 0) return;

    SetDrawBlendMode(DX_BLENDMODE_ADD, GAUGE_ALPHA);
    DrawBox(GAUGE_LEFT, GAUGE_TOP, GAUGE_LEFT + width, GAUGE_BOTTOM,
        GetColor(0, 160, 255), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}