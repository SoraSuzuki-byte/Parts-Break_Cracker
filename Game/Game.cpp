/*
	@file   Game.cpp
	@brief  ゲーム全体に関するソースファイル
	@author 鈴木蒼良
	@date   2026年10月28日
*/
#include "pch.h"
#include "Game.h"

#include "Game/Screen.h"
#include "Common/ResourceIdentifiers.h"
#include "Common/ResourceTable.h"

/// <summary>
/// コンストラクタ
/// </summary>
Game::Game()
{
}

/// <summary>
/// デストラクタ
/// </summary>
Game::~Game()
{
}

/// <summary>
/// 初期化
/// </summary>
void Game::Initialize()
{
    // 入力マネジャーを初期化する
    m_inputManager.Initialize();

    // 画像を読み込んで登録する
    for (const auto& entry : sora::GRAPHICS_TABLE)
    {
        m_resourceManager.LoadGraphics(entry.id, entry.path);
    }
    // アニメーションを読み込んで登録
    for (const auto& e : sora::ANIMATION_TABLE)
    {
        m_resourceManager.LoadDivGraphics(e);
    }
    // SEを読み込んで登録
    for (const auto& e : sora::SE_TABLE)
    {
        m_resourceManager.LoadSe(e.id, e.path);
    }
    // BGMを読み込んで登録
    for (const auto& e : sora::BGM_TABLE)
    {
        m_resourceManager.LoadBgm(e.id, e.path);
    }

    m_isDebugDraw = false;    
    m_isExitRequested = false;

    // ゲームコンテキストを作成する
    m_gameContext = std::make_unique<GameContext>(
        m_inputManager,
        m_resourceManager,
        m_isDebugDraw,
        m_isExitRequested
    );
    // シーンマネジャーの作成と初期化をする
    m_sceneManager = std::make_unique<SceneManager>(*m_gameContext);
    m_sceneManager->Initialize();
}





/// <summary>
/// 更新
/// </summary>
void Game::Update(float elapsedTime)
{
    // いまのフレームのキー情報の取得
    const auto& keyCondition = m_inputManager.GetKeyCondition();
    // キートリガーの取得
    const auto& keyTrigger = m_inputManager.GetKeyTrigger();

    // 入力マネジャーを更新する
    m_inputManager.Update();

    // Ｑキーが押されたら
    if (keyTrigger & PAD_INPUT_7)
    {
        // デバッグ描画フラグの切り替え
        m_isDebugDraw = (!m_isDebugDraw);
    }

    // シーンマネジャーを更新する
    m_sceneManager->Update(elapsedTime, keyCondition, keyTrigger);
}





/// <summary>
/// 描画
/// </summary>
void Game::Render()
{
    // シーンを描画する
    m_sceneManager->Render();

    // デバッグ描画フラグの状態を画面左上に表示する（確認用）
    if (m_isDebugDraw)
    {
        DrawString(10, 10, L"DEBUG DRAW : ON", GetColor(255, 255, 0));
    }
    else
    {
        DrawString(10, 10, L"DEBUG DRAW : OFF", GetColor(150, 150, 150));
    }
}






/// <summary>
/// 終了処理
/// </summary>
void Game::Finalize()
{
	// シーンマネジャーを終了する
	m_sceneManager->Finalize();

    // すべてのリソースを削除
    m_resourceManager.DeleteAllGraphics();
    m_resourceManager.DeleteAllAnimations();
    m_resourceManager.DeleteAllSe();
    m_resourceManager.DeleteAllBgm();

	// ゲームコンテキストを破棄する
	m_gameContext.reset();
}
