/*
    @file   SelectScene.cpp
    @brief  セレクトシーンクラス
    @author 鈴木蒼良
    @date   2026年12月31日
*/
#include "pch.h"
#include "SelectScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Screen.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"
#include "Library/MyLib/MyLibDrawProgressBorder.h"


namespace
{
    // 決定に必要な長押し時間
    constexpr float ENTER_CONFIRM_DURATION = 0.3f;

    constexpr const wchar_t* BOSS_NAMES[]{ L"Tank", L"Octopus", L"Wyrm" };  // BossIDと同じ順
    constexpr int BOSS_SPACING = 350;
    constexpr int NAME_FONT_SIZE = 50;
}

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
SelectScene::SelectScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

/// <summary>
/// 初期化
/// </summary>
void SelectScene::Initialize()
{
    m_gameContext.m_resourceManager.PlayBgm(sora::BgmID::Title, true);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void SelectScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    // 未使用変数の警告を防止
    UNREFERENCED_PARAMETER(keyCondition);


    // BakcSpaceキーを押したら
    if (CheckHitKey(KEY_INPUT_BACK) != 0) {
        sceneManager.RequestNextSceneID(SceneID::TitleSceneID);
    }

    // ←→でカーソル移動
    {
        constexpr int bossCount = static_cast<int>(std::size(BOSS_NAMES));
        int index = static_cast<int>(m_cursor);

        if (keyTrigger & PAD_INPUT_LEFT)  index = (index - 1 + bossCount) % bossCount;
        if (keyTrigger & PAD_INPUT_RIGHT) index = (index + 1) % bossCount;

        const BossID nextCursor = static_cast<BossID>(index);
        if (nextCursor != m_cursor)
        {
            m_cursor = nextCursor;
            m_enterHoldTime = 0.0f;  // 移動したら長押しをやり直す
        }
    }

    // Enterキー長押しと、PlaySceneへ移行
    {
        const bool isPressed = CheckHitKey(KEY_INPUT_RETURN) != 0;
        if (!isPressed) m_waitEnterRelease = false;

        if (isPressed && !m_waitEnterRelease)
        {
            m_enterHoldTime += elapsedTime;
        }
        else
        {
            m_enterHoldTime = (std::max)(m_enterHoldTime - elapsedTime, 0.0f);
        }

        if (m_enterHoldTime >= ENTER_CONFIRM_DURATION)
        {
            sceneManager.SetSelectedBoss(m_cursor);
            sceneManager.RequestNextSceneID(SceneID::PlaySceneID);
        }
    }
}

/// <summary>
/// 描画
/// </summary>
void SelectScene::Render()
{
    const int graphicsHandle_Bg = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgSelect);
    DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle_Bg, TRUE);

    mylib::DrawStringAligned(Screen::CENTER_X,  200, L"BackSpace：戻る", mylib::StringAlign::Center, 50);


    constexpr int POS_Y = 80; // 「Bossを選択」を表示するY座標
    int fontSize = 100;
    mylib::DrawStringAligned(Screen::CENTER_X, POS_Y, L"Bossを選択", mylib::StringAlign::Center, fontSize);

    // Bossの名まえを描画
    for (int i = 0; i < static_cast<int>(std::size(BOSS_NAMES)); ++i)
    {
        const int x = Screen::CENTER_X + (i - 1) * BOSS_SPACING;  // 3体なので中央が1
        mylib::DrawStringAligned(x, Screen::CENTER_Y, BOSS_NAMES[i], mylib::StringAlign::Center, NAME_FONT_SIZE);

        if (i == static_cast<int>(m_cursor))
        {
            mylib::DrawStringAligned(x, Screen::CENTER_Y + 70, L"▲", mylib::StringAlign::Center, NAME_FONT_SIZE);

            // 長押しの枠
            const float progress = m_enterHoldTime / ENTER_CONFIRM_DURATION;

            const int oldFontSize = GetFontSize();
            SetFontSize(NAME_FONT_SIZE);
            const int textWidth = GetDrawStringWidth(BOSS_NAMES[i], static_cast<int>(wcslen(BOSS_NAMES[i])));
            SetFontSize(oldFontSize);

            constexpr int PADDING_X = 24;
            constexpr int PADDING_Y = 12;

            mylib::DrawProgressBorder(
                x - textWidth / 2 - PADDING_X,                    // 左
                Screen::CENTER_Y - PADDING_Y,                     // 上
                x + textWidth / 2 + PADDING_X,                    // 右
                Screen::CENTER_Y + NAME_FONT_SIZE + PADDING_Y,    // 下
                progress);
        }
    }
}

/// <summary>
/// 終了
/// </summary>
void SelectScene::Finalize()
{
}
/// <summary>
/// デバッグ描画
/// </summary>
void SelectScene::DebugDraw()
{
}
