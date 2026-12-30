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
    constexpr float HOLD_TIME   = 1.1f;  // 満タンまでの秒数
    constexpr float RETURN_TIME = 0.5f;  // 空に戻る秒数

    constexpr float BLINK_INTERVAL = 0.08f; // 点滅の間隔
    constexpr float BLINK_TIME     = 0.5f; // 点滅する時間

    constexpr float GAUGE_MAX = 1.0f;  // ゲージの満タン値（割合なので1.0）

    // 四角の位置
    constexpr int BUTTON_LEFT   = 165;
    constexpr int BUTTON_RIGHT  = 720;
    constexpr int TITLE_TOP     = 186;
    constexpr int TITLE_BOTTOM  = 270;
    constexpr int CANCEL_TOP    = 312;
    constexpr int CANCEL_BOTTOM = 394;
    constexpr int HIGHLIGHT_ALPHA = 150;

    // ボタンを光らせる（rate は横幅の割合）
    void DrawButtonHighlight(int top, int bottom, float rate)
    {
        const int width = static_cast<int>((BUTTON_RIGHT - BUTTON_LEFT) * rate);
        if (width <= 0) return;

        SetDrawBlendMode(DX_BLENDMODE_ADD, HIGHLIGHT_ALPHA);
        DrawBox(BUTTON_LEFT, top, BUTTON_LEFT + width, bottom,
            GetColor(0, 160, 255), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }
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
    switch (m_state)
    {
        case State::Closed:
        {
            // ESCキーを押したら
            if (keyTrigger & PAD_INPUT_9) {
                m_gameContext.m_resourceManager.PauseSe(); // 再生中のSEを停止
                ChangeState(State::Open);
                m_gameContext.m_resourceManager.PlaySe(sora::SeID::Pause);
            }

            break;
        }

        case State::Open:
        {
            UpdateOpen(elapsedTime, keyTrigger);
            break;
        }

        case State::CancelBlink:
        {
            m_timer += elapsedTime;
            if (m_timer >= BLINK_TIME)
            {
                m_gameContext.m_resourceManager.ResumeSe();// 止めていたSEを再開
                Reset();
            }
            break;
        }

        case State::TitleBlink:
        {
            m_timer += elapsedTime;
            if (m_timer >= BLINK_TIME) ChangeState(State::TitleDecided);
            break;
        }

        case State::TitleDecided:
        {
            break;
        }
    }

    // Open中にEnterを押している間だけ、ゲージSEを鳴らす
    const bool isOpen = (m_state == State::Open);                  // ポーズ画面が操作中か
    const bool isEnterHeld = (CheckHitKey(KEY_INPUT_RETURN) != 0); // Enterを押しているか
    const bool isCharging = isOpen && isEnterHeld; // 両方ならゲージが進む
    UpdateGaugeSe(isCharging);
}

/// <summary>
/// 描画
/// </summary>
void PauseMenu::Render() const
{
    if (!IsActive()) return;

    const int handle = m_gameContext.m_resourceManager.GetGraphicsHandle(
        sora::GraphicsID::Pause);
    DrawGraph(0, 0, handle, TRUE);

    // ゲージを描画
    DrawHighlight();
}

/// <summary>
/// ゲージのリセット
/// </summary>
void PauseMenu::Reset()
{
    m_gauge = 0.0f;
    ChangeState(State::Closed);
}


/// <summary>
/// ポーズメニューが開いている状態（Open）の更新処理を行う
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間（秒）</param>
/// <param name="keyTrigger">今フレームで押された入力フラグ</param>
void PauseMenu::UpdateOpen(float elapsedTime, int keyTrigger)
{
    if (keyTrigger & PAD_INPUT_9) // ESCキーを押したら、閉じる
    {
        m_gameContext.m_resourceManager.PlaySe(sora::SeID::Pause);
        m_gauge = 0.0f;
        ChangeState(State::CancelBlink);
        return;
    }

    UpdateGauge(elapsedTime);

    if (m_gauge >= GAUGE_MAX)
    {
        m_gameContext.m_resourceManager.PlaySe(sora::SeID::Decide, DX_PLAYTYPE_BACK);
        ChangeState(State::TitleBlink);
    }
}

/// <summary>
/// ゲージの更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void PauseMenu::UpdateGauge(float elapsedTime)
{
    const bool isEnterHeld = CheckHitKey(KEY_INPUT_RETURN) != 0;
    const float delta = isEnterHeld
        ? elapsedTime / HOLD_TIME
        : -elapsedTime / RETURN_TIME;

    m_gauge = std::clamp(m_gauge + delta, 0.0f, GAUGE_MAX);
}

/// <summary>
/// 状態を切り替える
/// </summary>
/// <param name="state">切り替える状態</param>
void PauseMenu::ChangeState(State state)
{
    m_state = state;
    m_timer = 0.0f;
}

/// <summary>
/// 選択中項目を光らせる（点滅状態を含む）を描画する
/// </summary>
void PauseMenu::DrawHighlight() const
{
    switch (m_state)
    {
        case State::Open:
            DrawButtonHighlight(TITLE_TOP, TITLE_BOTTOM, m_gauge);
            break;

        case State::CancelBlink:
            if (IsBlinkVisible()) DrawButtonHighlight(CANCEL_TOP, CANCEL_BOTTOM, 1.0f);
            break;

        case State::TitleBlink:
            if (IsBlinkVisible()) DrawButtonHighlight(TITLE_TOP, TITLE_BOTTOM, 1.0f);
            break;

        case State::TitleDecided:
            DrawButtonHighlight(TITLE_TOP, TITLE_BOTTOM, 1.0f);
            break;

        case State::Closed:
            break;
    }
}

/// <summary>
/// ゲージSEの再生・停止
/// </summary>
/// <param name="isCharging">ゲージが進んでいるか</param>
void PauseMenu::UpdateGaugeSe(bool isCharging)
{
    // 前と同じ状態なら何もしない（毎フレーム再生し直すのを防ぎます）
    if (isCharging == m_isGaugeSePlaying) return;

    if (isCharging)
    {
        m_gameContext.m_resourceManager.PlaySe(sora::SeID::PauseGauge, DX_PLAYTYPE_LOOP);
    }
    else
    {
        m_gameContext.m_resourceManager.StopSe(sora::SeID::PauseGauge);
    }

    // 今の状態を覚えておく
    m_isGaugeSePlaying = isCharging;
}

/// <summary>
/// 点滅演出で現在表示するフェーズかどうかを返す
/// </summary>
/// <returns>表示するタイミングなら true、非表示なら false</returns>
bool PauseMenu::IsBlinkVisible() const
{
    return static_cast<int>(m_timer / BLINK_INTERVAL) % 2 == 0;
}


