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
    UNREFERENCED_PARAMETER(elapsedTime);
    UNREFERENCED_PARAMETER(keyCondition);

    // 上下キーで選択変更
    {
        constexpr int optionCount = static_cast<int>(TitleMenuOption::Count);
        int currentIndex = static_cast<int>(m_currentMenuOption);

        // 上キーで前の項目へ（先頭から上へ押したら末尾へループ）
        if (keyTrigger & PAD_INPUT_UP) {
            currentIndex = (currentIndex - 1 + optionCount) % optionCount;
            m_currentMenuOption = static_cast<TitleMenuOption>(currentIndex);
        }

        // 下キーで次の項目へ（末尾から下へ押したら先頭へループ）
        if (keyTrigger & PAD_INPUT_DOWN) {
            currentIndex = (currentIndex + 1) % optionCount;
            m_currentMenuOption = static_cast<TitleMenuOption>(currentIndex);
        }
    }

    // Enterキーを0.5秒押したら
    if (CheckHitKey(KEY_INPUT_RETURN) == 1)
    {
        // シーンを変更
        

        switch (m_currentMenuOption)
        {
            case TitleMenuOption::Tutorial: sceneManager.RequestNextSceneID(SceneID::TutorialSceneID); break;
            case TitleMenuOption::BossPlay: sceneManager.RequestNextSceneID(SceneID::PlaySceneID);     break;
            case TitleMenuOption::Exit:     m_gameContext.m_isExitRequested = true;                    break; // ゲームを終了
            default: break;
        }


    }
}

/// <summary>
/// 描画
/// </summary>
void TitleScene::Render()
{
    const int graphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgTitle);
    //DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle, TRUE);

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

        if (label != nullptr && !isDropout)
        {
            if (isGhost)
            {
                // 残像・走査線ズレっぽい薄表示
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 90);
                mylib::DrawStringAligned(Screen::CENTER_X + 3, Screen::CENTER_Y, label, mylib::StringAlign::Center, 50);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0); // 環境に合わせて DX_BLENDMODE_ALPHA, 255 でもOK
            }

            mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y, label, mylib::StringAlign::Center, 50);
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
