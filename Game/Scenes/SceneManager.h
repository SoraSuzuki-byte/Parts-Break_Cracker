/*
    @file   SceneManager.h
    @brief  シーンマネジャークラス
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#pragma once

// ヘッダファイルの読み込み ===================================================
#include "SceneID.h"
#include "IScene.h"
#include "Fade.h"
#include "Game/Common/BattleResult.h"
#include "Game/Common/BossID.h"
#include "Game/Common/PauseMenu.h"
// 前方宣言 =================================================================
struct GameContext;



class SceneManager
{
    // メンバ関数の宣言 -------------------------------------------------
public:
    // コンストラクタ / デストラクタ
    explicit SceneManager(GameContext& gameContext);
    ~SceneManager() = default;    

// 操作
public:
    // 初期化
    void Initialize();

    // 更新
    void Update(float elapsedTime, int keyCondition, int keyTrigger);

    // 描画
    void Render();

    // 終了処理
    void Finalize();

    // 次のシーンをリクエストする
    void RequestNextSceneID(SceneID requestSceneID);

    // デバッグ表示
    void DebugDraw();

	// 戦闘結果をセット・ゲット
    void SetBattleResult(BattleResult result) { m_battleResult = result; }
    BattleResult GetBattleResult() const { return m_battleResult; }

    // セレクトされたBossを セット・ゲット
    void   SetSelectedBoss(BossID bossID) { m_selectedBoss = bossID; }
    BossID GetSelectedBoss() const { return m_selectedBoss; }

// 内部実装------------------------------------------------------------
private:
    // シーンの変更、生成、破棄
    void ChangeScene(SceneID sceneID);
    void CreateScene(SceneID sceneID);
    void DeleteScene();



    // 公開する定数や列挙型の宣言 ---------------------------------------
public:

    // 隠蔽する定数や列挙型の宣言 ---------------------------------------
private:


    // データメンバの宣言 -----------------------------------------------
private:
    // ゲームコンテキスト
    GameContext& m_gameContext;
    // ポーズメニューの インスタンス
    PauseMenu m_pauseMenu;

    // フェードの インスタンス
    Fade m_fade;

    // リクエストされたシーン
    SceneID m_requedtedSceneID{ SceneID::NoneID };

    // 現在のシーン
    std::unique_ptr<IScene> m_currentScene{ nullptr };

    // 戦闘結果
    BattleResult m_battleResult = BattleResult::None;

    // セレクトされたBoss
    BossID m_selectedBoss{ BossID::Octopus };

};