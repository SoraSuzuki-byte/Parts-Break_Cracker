/*
    @file   ResultScene.h
    @brief  リザルトシーンクラス
    @author 鈴木蒼良
    @date   2026年10月29日
*/
#pragma once
#include "Game/Scenes/IScene.h"
#include "Game/Common/BattleResult.h"
// 前方宣言
class SceneManager;
struct GameContext;


class ResultScene final
    : public IScene
{
private:
    // ゲームコンテキスト
    GameContext& m_gameContext;

    // 戦闘結果
    BattleResult m_result = BattleResult::None;

    // 背景のハンドルを保持する変数
    int m_winBgGraphicsHandle{};
    int m_loseBgGraphicsHandle{};



public:
    // コンストラクタ / デストラクタ
    explicit ResultScene(GameContext& gameContext);
    virtual ~ResultScene() override = default;

    // 初期化、更新、描画、後始末、デバッグ表示、ポーズできるか
    virtual void Initialize() override;
    virtual void Update(SceneManager& sceneManager, float elapsedTime, int keyCondition, int keyTrigger) override;
    virtual void Render() override;
    virtual void Finalize() override;
    virtual void DebugDraw() override;
    virtual bool CanPause() const override { return false; }

};