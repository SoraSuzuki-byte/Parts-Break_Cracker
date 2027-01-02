/*
    @file   ResultScene.cpp
    @brief  リザルトシーンクラス
    @author 鈴木蒼良
    @date   2026年10月29日
*/
#include "pch.h"
#include "ResultScene.h"
#include "SceneID.h"
#include "SceneManager.h"
#include "Game/Screen.h"
#include "Game/Common/GameContext.h"
#include "Library/MyLib/MyLibDrawString.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
ResultScene::ResultScene(GameContext& gameContext)
    : m_gameContext{ gameContext }
{
}

/// <summary>
/// 初期化
/// </summary>
void ResultScene::Initialize()
{
    // 背景のハンドルを設定
    m_winBgGraphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgWin);
    m_loseBgGraphicsHandle = m_gameContext.m_resourceManager.GetGraphicsHandle(sora::GraphicsID::BgLose);

}

/// <summary>
/// 更新
/// </summary>
/// <param name="sceneManager">シーンマネージャー</param>
void ResultScene::Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger)
{
    // 未使用変数の警告を防止
    UNREFERENCED_PARAMETER(elapsedTime);

    // スペースキーが押されたら
    if (keyTrigger & PAD_INPUT_10)
    {
        // シーンを変更する
        sceneManager.RequestNextSceneID(SceneID::SelectSceneID);
    }

    // 戦闘結果を取得して保持する
    m_result = sceneManager.GetBattleResult();
}





/// <summary>
/// 描画
/// </summary>
void ResultScene::Render()
{
    switch (m_result)
    {
        case BattleResult::PlayerWin:
        {
            //DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, m_winBgGraphicsHandle, TRUE);

            mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y - 100, L"WIN", mylib::StringAlign::Center, 50);
            break;
        }
        case BattleResult::PlayerLose:
        {
            //DrawRotaGraph(Screen::WIDTH / 2, Screen::HEIGHT / 2, 1.0, 0.0, m_loseBgGraphicsHandle, TRUE);
            mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y - 100, L"LOSE", mylib::StringAlign::Center, 50);
            break;
        }
        default:
            break;
    }
}

/// <summary>
/// 終了処理
/// </summary>
void ResultScene::Finalize()
{
}

/// <summary>
/// デバッグ表示
/// </summary>
void ResultScene::DebugDraw()
{
    mylib::DrawStringAligned(Screen::CENTER_X, Screen::CENTER_Y, L"Result Scene", mylib::StringAlign::Center, 50);

#if defined(_DEBUG)
    DrawString(Screen::WIDTH - 120, Screen::HEIGHT - 30, L"Result Scene", Colors::YELLOW);
#endif

}
