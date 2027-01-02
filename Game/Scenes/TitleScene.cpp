/*
    @file   TitleScene.cpp
    @brief  タイトルシーンクラス
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#include "pch.h"
#include "TitleScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Screen.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"
#include "Library/MyLib/MyLibDrawProgressBorder.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
TitleScene::TitleScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

/// <summary>
/// 初期化
/// </summary>
void TitleScene::Initialize()
{
    m_gameContext.m_resourceManager.PlayBgm(sora::BgmID::Title, true);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void TitleScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    // 未使用変数の警告を防止
    //UNREFERENCED_PARAMETER(elapsedTime);
    UNREFERENCED_PARAMETER(keyCondition);

	// カーソル点滅タイマーを減らす
    m_cursorBlinkTimer--;
	if (m_cursorBlinkTimer < 0.0f) m_cursorBlinkTimer = CURSOR_BLINK_INTERVAL_MS * 2.0f;

    // 上下キーで選択変更
    {
        constexpr int optionCount = static_cast<int>(TitleMenuOption::Count);
        int currentIndex = static_cast<int>(m_currentMenuOption);
        bool optionChanged = false;

        // 上キーで前の項目へループ
        if (keyTrigger & PAD_INPUT_UP)
        {
            currentIndex = (currentIndex - 1 + optionCount) % optionCount;
            m_currentMenuOption = static_cast<TitleMenuOption>(currentIndex);
            optionChanged = true;
        }

        // 下キーで次の項目へループ
        if (keyTrigger & PAD_INPUT_DOWN)
        {
            currentIndex = (currentIndex + 1) % optionCount;
            m_currentMenuOption = static_cast<TitleMenuOption>(currentIndex);
            optionChanged = true;
        }

        // カーソル移動時はゲージをリセット
        if (optionChanged)
        {
            m_enterHoldTime = 0.0f;
        }

        // Enterキーを押している間だけカウンターを進める
        if (CheckHitKey(KEY_INPUT_RETURN) != 0)
        {
            m_enterHoldTime += elapsedTime;

            if (m_enterHoldTime >= EnterConfirmDuration)
            {
                m_enterHoldTime = 0.0f;
                ExecuteSelectedOption(sceneManager);
            }
        }
        else
        {
            // 途中で離したらリセット
            m_enterHoldTime = 0.0f;
        }
    }
}

/// <summary>
/// 描画
/// </summary>
void TitleScene::Render()
{
    const int graphicsHandle_Bg = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgTitle);
    //DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle_Bg, TRUE);
    const int graphicsHandle_Logo = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::Logo);
    DrawRotaGraph(Screen::WIDTH / 2, (Screen::HEIGHT - 600) / 2, 1.0, 0.0, graphicsHandle_Logo, TRUE);


    const wchar_t* labels[] = {
            L"チュートリアルステージ",
            L"Boss戦",
            L"ゲーム終了",
    };

    // 画面下部寄りに配置
    const int baseY = Screen::CENTER_Y + 210;
    const int lineHeight = 56;
    const int fontSize = 40;

    for (int i = 0; i < static_cast<int>(TitleMenuOption::Count); ++i)
    {
        const bool isSelected = (static_cast<int>(m_currentMenuOption) == i);
        const int centerY = baseY + lineHeight * i;

        // ラベル本体だけを中央揃えして、選択中の項目は色やカーソルで強調
        if (isSelected 
            && m_cursorBlinkTimer < CURSOR_BLINK_INTERVAL_MS)
        {
            mylib::DrawStringAligned(Screen::CENTER_X - 240, centerY, L"▶", mylib::StringAlign::Center, fontSize);
        }

        mylib::DrawStringAligned(Screen::CENTER_X, centerY, labels[i], mylib::StringAlign::Center, fontSize);
    }

    // チラつき文字の描画
    {
        m_renderFrame++;

        // 擬似乱数（フレーム番号から毎回同じような不規則パターンを作る）
        unsigned int hash = static_cast<unsigned int>(m_renderFrame) * 2654435761u;
        hash ^= hash >> 16;

        // 例：約15〜20%くらいの確率で「抜ける」、さらにごくたまに「二重でズレる」
        const bool isDropout = (hash % 100) < 18;
        const bool isGhost = ((hash >> 8) % 100) < 8;

        const wchar_t* label = nullptr;
        switch (m_currentMenuOption)
        {
            case TitleMenuOption::Tutorial: label = L"チュートリアルステージ"; break;
            case TitleMenuOption::BossPlay: label = L"Boss戦";                 break;
            case TitleMenuOption::Exit:     label = L"ゲーム終了";             break;
            default: break;
        }

        const int glitchCenterX = Screen::CENTER_X;
        const int glitchCenterY = Screen::CENTER_Y;

        if (label != nullptr && !isDropout)
        {
            if (isGhost)
            {
                // 残像・走査線ズレっぽい薄表示
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 90);
                mylib::DrawStringAligned(glitchCenterX + 3, glitchCenterY, label, mylib::StringAlign::Center, 70);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            }

            mylib::DrawStringAligned(glitchCenterX, glitchCenterY, label, mylib::StringAlign::Center, 70);
        }

        const float progress = m_enterHoldTime / EnterConfirmDuration;
        // Enter長押し中はチラつき文字の周囲に白い枠を描画
        if (progress > 0.0f && label != nullptr)
        {
            constexpr int fontSize = 70;  // 上の文字描画と同じサイズ
            constexpr int paddingX = 24;  // 左右の余白
            constexpr int paddingY = 12;  // 上下の余白

            // 文字の幅を測る
            const int oldFontSize = GetFontSize();
            SetFontSize(fontSize);
            const int textWidth = GetDrawStringWidth(label, static_cast<int>(wcslen(label)));
            SetFontSize(oldFontSize);

            const int ghostOffsetX = (!isDropout && isGhost) ? 3 : 0;
            const int centerX = glitchCenterX + ghostOffsetX;

            mylib::DrawProgressBorder(
                centerX - textWidth / 2 - paddingX,          // 左
                glitchCenterY - paddingY,                    // 上
                centerX + textWidth / 2 + paddingX,          // 右
                glitchCenterY + fontSize + paddingY,         // 下
                progress);
        }
    }
}

/// <summary>
/// 終了処理
/// </summary>
void TitleScene::Finalize()
{
}

/// <summary>
/// デバッグ表示
/// </summary>
void TitleScene::DebugDraw()
{

#if defined(_DEBUG)
    DrawString(Screen::WIDTH - 120, Screen::HEIGHT - 30, L"Title Scene", Colors::YELLOW);
#endif
}



/// <summary>
/// 選択中メニューの実行処理
/// </summary>
/// <param name="sceneManager">シーンマネージャーの参照</param>
void TitleScene::ExecuteSelectedOption(SceneManager& sceneManager)
{
    // シーンを変更
    switch (m_currentMenuOption)
    {
        case TitleMenuOption::Tutorial:
        {
            // チュートリアル開始処理
            sceneManager.RequestNextSceneID(SceneID::TutorialSceneID);
            break;
        }

        case TitleMenuOption::BossPlay:
        {
            sceneManager.RequestNextSceneID(SceneID::SelectSceneID);
            break;
        }

        case TitleMenuOption::Exit:
        {
            // ゲーム終了処理
            m_gameContext.m_isExitRequested = true;
            break;
        }

        default:
            break;
    }
}