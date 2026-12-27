/*
    @file   TutorialScene.cpp
    @brief  チュートリアルシーンクラス
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#include "pch.h"
#include "TutorialScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Screen.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
TutorialScene::TutorialScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

/// <summary>
/// 初期化
/// </summary>
void TutorialScene::Initialize()
{
    //m_gameContext.m_resourceManager.PlayBgm(sora::BgmID::Title, true);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void TutorialScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    // 未使用変数の警告を防止
    UNREFERENCED_PARAMETER(elapsedTime);

    // スペースキーが押されたら
    if (keyTrigger & PAD_INPUT_10)
    {
        // シーンを変更
        sceneManager.RequestNextSceneID(SceneID::PlaySceneID);
    }
}

/// <summary>
/// 描画
/// </summary>
void TutorialScene::Render()
{
    const int graphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgTitle);
    //DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, graphicsHandle, TRUE);
}

/// <summary>
/// 終了処理
/// </summary>
void TutorialScene::Finalize()
{
}

/// <summary>
/// デバッグ表示
/// </summary>
void TutorialScene::DebugDraw()
{
    mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y, L"Tutorial Scene", mylib::StringAlign::Center, 50);

#if defined(_DEBUG)
    DrawString(Screen::WIDTH - 120, Screen::HEIGHT - 30, L"Tutorial Scene", Colors::YELLOW);
#endif
}
