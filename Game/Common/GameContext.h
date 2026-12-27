/*
    @file   GameContext.h
    @brief  ゲームコンテキストクラス（構造体）
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#pragma once
#include "InputManager.h"
#include "ResourceManager.h"

struct GameContext
{
    InputManager& m_inputManager;
    ResourceManager& m_resourceManager;

    // デバッグ表示のフラグ
    bool& m_isDebugDraw;

    // ゲーム終了フラグ
    bool& m_isExitRequested;

    // コンストラクタ
    GameContext(
        InputManager& inputManager,
        ResourceManager& resourceManager,
        bool& isDebugDraw,
        bool& isExitRequested)
        : m_inputManager    { inputManager }
        , m_resourceManager { resourceManager }
        , m_isDebugDraw     { isDebugDraw }
        , m_isExitRequested{ isExitRequested }
    {
    }


    // 再代入不可、所有権を持たないことを明示するため　コピーとムーブを禁止する
    // 「= delete」は、その関数を使用禁止にするための指定です
    GameContext(const GameContext&) = delete;
    GameContext& operator=(const GameContext&) = delete;
    GameContext(GameContext&&) = delete;
    GameContext& operator=(GameContext&&) = delete;

};




/*
    NOTE:
    ・データメンバに参照を持つ場合、コンストラクタは必須（値だけを持つ構造体の場合、コンストラクタは不要）
    ・コピーとムーブを禁止することで、シングルトンやマネジャーでオブジェクトの唯一性を保証する
*/



/*
	NOTE:
	GameContextは、ゲーム全体で共有する基盤系の参照を束ねる構造体です。
	ここに「戦闘結果」のような状態を置くと、責務がぼやけます。
GameContextは参照を束ねるだけの構造体（コピー・ムーブ禁止）という設計意図が明確なので、そこに状態を混ぜると責務がぼやけます。
何でも置ける場所になると、後から他のシーンも勝手に読み書きし始め、依存関係が追いにくくなります。
*/