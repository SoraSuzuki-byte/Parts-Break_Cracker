/*
    @file   SceneManager.h
    @brief  シーンマネジャークラス
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#include "pch.h"
#include <cassert>

#include "SceneManager.h"
#include "Game/Common/GameContext.h"
#include "TitleScene/TitleScene.h"
#include "TutorialScene/TutorialScene.h"
#include "SelectScene.h"
#include "PlayScene.h"
#include "ResultScene.h"

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="gameContext">ゲームコンテキスト</param>
SceneManager::SceneManager(GameContext& gameContext)
    : m_gameContext{ gameContext }
    , m_pauseMenu{ gameContext }
{
}

/// <summary>
/// 初期化
/// </summary>
void SceneManager::Initialize()
{
    // 初回のシーン生成
    CreateScene(SceneID::TitleSceneID);

    m_fade.StartIn();
}

/// <summary>
/// 更新
/// </summary>
void SceneManager::Update(float elapsedTime, int keyCondition, int keyTrigger)
{
    // フェードの更新（ポーズよりも優先）
    m_fade.Update(elapsedTime);

    // 真っ黒になったら、シーンを切り替える
    if (m_fade.IsBlackOut())
    {
        const SceneID nextID = m_requedtedSceneID;
        m_requedtedSceneID = SceneID::NoneID;

        ChangeScene(nextID);
        m_fade.StartIn();
        return;
    }

    // フェード中は、シーンを止める
    if (m_fade.IsFading()) return;// 早期リターン-------------------

    // ポーズできるシーンなら
    if (m_currentScene &&
        m_currentScene->CanPause())
    {
        // ポーズメニューの更新
        m_pauseMenu.Update(elapsedTime, keyTrigger);

        // タイトルに戻るなら
        if (m_pauseMenu.IsTitleRequested())
        {
            RequestNextSceneID(SceneID::TitleSceneID);
            m_fade.StartOut();
            return;
        }

        //（アクティブ中はシーンを止める）
        if (m_pauseMenu.IsActive()) return;// 早期リターン----------
    }

    // 現在のシーンを更新
    if (m_currentScene)
    {
        m_currentScene->Update(*this, elapsedTime, keyCondition, keyTrigger);
    }

    // シーン切り替えのリクエストが発生していたら
    if (m_requedtedSceneID != SceneID::NoneID)
    {
        m_fade.StartOut();
    }
}

/// <summary>
/// 描画
/// </summary>
void SceneManager::Render()
{
    if (m_currentScene)
    {
        m_currentScene->Render();
        m_currentScene->DebugDraw();
    }
    // ポーズメニューを描画
    m_pauseMenu.Render();

    // フェードがあったら描画される
    m_fade.Render();
}

/// <summary>
/// 終了処理
/// </summary>
void SceneManager::Finalize()
{
    DeleteScene();
}

/// <summary>
/// 次のシーンをリクエストする
/// </summary>
/// <param name="requestSceneID">リクエストのシーンID</param>
void SceneManager::RequestNextSceneID(SceneID requestSceneID)
{
    m_requedtedSceneID = requestSceneID;
}

/// <summary>
/// デバッグ表示
/// </summary>
void SceneManager::DebugDraw()
{
    m_currentScene->DebugDraw();
}

/// <summary>
/// シーンを変更する
/// </summary>
/// <param name="sceneID">変更したいシーンのID</param>
void SceneManager::ChangeScene(SceneID sceneID)
{
    m_pauseMenu.Reset();
    DeleteScene();
    CreateScene(sceneID);
}

/// <summary>
/// シーンを作成する
/// </summary>
/// <param name="sceneID">作成したいシーンのID</param>
void SceneManager::CreateScene(SceneID sceneID)
{
    assert(m_currentScene == nullptr && "SceneManager::CreateScene::既存シーンが破棄されていません");

    // 必要に応じてシーンを生成する
    switch (sceneID)
    {
        case SceneID::TitleSceneID:
        {
            m_currentScene = std::make_unique<TitleScene>(m_gameContext);
            break;
        }
        case SceneID::TutorialSceneID:
        {
            m_currentScene = std::make_unique<TutorialScene>(m_gameContext);
            break;
        }
        case SceneID::SelectSceneID:
        {
            m_currentScene = std::make_unique<SelectScene>(m_gameContext);
            break;
        }

        case SceneID::PlaySceneID:
        {
            m_currentScene = std::make_unique<PlayScene>(m_gameContext, m_selectedBoss);
            break;
        }
        case SceneID::ResultSceneID:
        {
            m_currentScene = std::make_unique<ResultScene>(m_gameContext);
            break;
        }
        default:
        {
            assert(!"SceneManager::CreateScene::指定されたSceneIDが存在しません");
            break;
        }
    }
        // 現在シーンを初期化する
        assert(m_currentScene && "Scenemanager::CreateScene::シーン生成に失敗しました");
        m_currentScene->Initialize();
}

/// <summary>
/// シーンを削除する
/// </summary>
void SceneManager::DeleteScene()
{
    if (m_currentScene)
        {
            // 破棄する前に終了処理を行う
            m_currentScene->Finalize();

            // 現在のシーンを破棄
            m_currentScene.reset();
        }
}
