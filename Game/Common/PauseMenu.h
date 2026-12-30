/*
 * @file   PauseMenu.h
 * @brief  ポーズメニュークラス
 * @author 鈴木蒼良
 * @date   2026年12月30日
 */
#pragma once

struct GameContext;

class PauseMenu
{
public:
    explicit PauseMenu(GameContext& gameContext);

    void Update(float elapsedTime, int keyTrigger);
    void Render() const;


    /// <summary>
    /// ゲームの更新
    /// </summary>
    /// <param name="elapsedTime">前フレームからの経過時間</param>
    void UpdateGauge(float elapsedTime);

    /// <summary>
    /// ゲージの描画
    /// </summary>
    void DrawGauge() const;

// 取得
    /// <summary>
    /// 有効中か
    /// </summary>
    /// <returns>開いていれば true</returns>
    bool IsActive() const { return m_state != State::Closed; }
private:
    enum class State { Closed, Open };

    GameContext& m_gameContext;
    State m_state = State::Closed;

    float m_gauge = 0.0f;  // 0:空 1:満タン
};