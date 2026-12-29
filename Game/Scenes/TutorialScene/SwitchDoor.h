/*
    @file   SwitchDoor.h
    @brief  ビームボールで作動するスイッチと、連動する扉
    @author 鈴木蒼良
    @date   2026年12月29日
*/
#pragma once

struct GameContext;
class Player;

class SwitchDoor final
{
private:
    void CheckSwitch(Player& player);
    void BlockPlayer(Player& player) const;
    void RenderSwitch() const;
    void RenderDoor() const;

    GameContext& m_gameContext;

    Vector2D m_switchPosition{};
    Vector2D m_doorBottomCenter{};
    bool m_isOpen = false;  // スイッチが押されると true

public:
    explicit SwitchDoor(GameContext& gameContext);

    void Initialize(const Vector2D& switchPosition, const Vector2D& doorBottomCenter);

    // ビームボールの命中判定と、閉じた扉の押し戻し
    void Update(Player& player);

    void Render() const;

    bool IsOpen() const { return m_isOpen; }

    // 開いた扉の先へプレイヤーが進んだか
    bool IsPassed(const Player& player) const;
};