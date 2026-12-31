/*
    @file   PlayScene.h
    @brief  プレイシーンクラス
    @author 鈴木蒼良
    @date   2026年10月29日
*/
#pragma once
#include "Game/Screen.h"
#include "Game/Scenes/IScene.h"
#include "Game/Common/Animator.h"
#include "Game/Common/BossID.h"
#include "Game/UI/PlayerHpUI.h"
#include "Game/UI/HpIconEffect.h"
#include "Game/Stage/OneWayPlatform.h"
#include <memory>

// 前方宣言
class SceneManager;
struct GameContext;
class Player;
class Boss;

class PlayScene final : public IScene
{
public:
    // コンストラクタ / デストラクタ
    explicit PlayScene(GameContext& gameContext, BossID bossID);
    virtual ~PlayScene() override;

    // 初期化、更新、描画、後始末、デバッグ表示、ポーズできるか
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render() override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;
    virtual bool CanPause() const override { return true; }
    
private:

    /// <summary>
    /// Playerと足場の当たり判定
    /// </summary>
    void UpdateOneWayPlatform();

    /// <summary>
    /// 選択中のボスIDに応じてBossを生成する
    /// </summary>
    /// <returns>生成したボスの所有権を持つ unique_ptr</returns> 
    std::unique_ptr<Boss> CreateBoss() const;

    /// <summary>
    /// ステージに合わせたロード
    /// </summary>
    void LoadStage();


private:
    // ゲームコンテキスト
    GameContext& m_gameContext; // 初期化リストと順番を合わせるため 先に書く
    BossID m_bossID;            // m_gameContextの直後に宣言

    // PlayerのHPアイコン
    PlayerHpUI m_playerHpUI;

    //// シーンで保持するオブジェクト
    std::unique_ptr<Player> m_player;
    std::unique_ptr<Boss>   m_boss; // ボスを基底クラスで保持
    OneWayPlatform m_oneWay; // 足場クラスのインスタンス
    int m_bgHandle = -1;  // 背景の画像ハンドル


    //CollisionManager m_collisionManager{};
};