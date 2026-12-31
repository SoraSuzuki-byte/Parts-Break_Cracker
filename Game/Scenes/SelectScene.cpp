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
    //constexpr float POS_Y = 200.0f;  // ガラスケースの位置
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
//UNREFERENCED_PARAMETER(elapsedTime);
    UNREFERENCED_PARAMETER(keyCondition);
    UNREFERENCED_PARAMETER(keyTrigger);


    // BakcSpaceキーを押したら
    if (CheckHitKey(KEY_INPUT_BACK) != 0)
    {
        sceneManager.RequestNextSceneID(SceneID::TitleSceneID);
    }
}

/// <summary>
/// 描画
/// </summary>
void SelectScene::Render()
{
    constexpr int POS_Y = 80; // 「Bossを選択」を表示するY座標
    int fontSize = 100;
    mylib::DrawStringAligned(Screen::CENTER_X, POS_Y, L"Bossを選択", mylib::StringAlign::Center, fontSize);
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
