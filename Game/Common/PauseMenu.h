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

    void Update(int keyTrigger);
    void Render() const;
    bool IsActive() const { return m_state != State::Closed; }

private:
    enum class State { Closed, Open };

    GameContext& m_gameContext;
    State m_state = State::Closed;
};