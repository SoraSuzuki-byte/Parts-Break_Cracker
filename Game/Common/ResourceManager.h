/*
    @file   ResourceManager.h
    @brief  リソースマネジャー
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#pragma once
#include <vector>
#include <unordered_map>
#include "ResourceIdentifiers.h"
#include "ResourceTable.h"

class ResourceManager
{
#pragma region グラフィックス
private:
    // グラフィックスハンドルの連想配列
    std::unordered_map<sora::GraphicsID, int> m_graphicsHandles{};
    // アニメーション用:1つのIDに複数のハンドル
    std::unordered_map<sora::AnimationID, std::vector<int>> m_animationHandles{};

public:
    // 処理を書く必要がないため「= default」を使っています
    ResourceManager()  = default; // コンストラクタ
    ~ResourceManager() = default; // デストラクタ

    // 再代入不可、所有権を持たないことを明示するため　コピーとムーブを禁止する
    // 「= delete」は、その関数を使用禁止にするための指定です
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;


    // グラフィックスを読み込んで登録する（登録済みなら何もしない）
    bool LoadGraphics(sora::GraphicsID id, const wchar_t* path);

    // グラフィックスハンドルを削除する
    //void DeleteGraphicsHandle(sora::GraphicsID id);

    // すべてのグラフィックスハンドルを削除する
    void DeleteAllGraphics();

    // 指定のグラフィックスハンドルを、取得する
    int GetGraphicsHandle(sora::GraphicsID id) const;


    // 分割画像を読み込んで登録する（登録済みなら何もしない）
    bool LoadDivGraphics(const sora::AnimationEntry& entry);

    // すべてのアニメーション用ハンドルを削除する
    void DeleteAllAnimations();

    // 分割画像のハンドル配列を取得する(未登録なら空の配列)
    const std::vector<int>& GetAnimationHandles(sora::AnimationID id) const;

#pragma endregion




#pragma region サウンド
private:
    // ポーズによって止めた SEのハンドル
    std::vector<int> m_pausedSeHandles{};

    // SEハンドルの連想配列
    std::unordered_map<sora::SeID, int> m_seHandles{};

    // BGMハンドルの連想配列
    std::unordered_map<sora::BgmID, int> m_bgmHandles{};
    // 今のBGMを入れる変数
    sora::BgmID m_currentBgmId = sora::BgmID::None;

public:
    // SEを読み込んで登録する（登録済みなら何もしない）
    bool LoadSe(sora::SeID id, const wchar_t* path);

    // 指定のSEハンドルを、取得する
    int GetSeHandle(sora::SeID id) const;

    // すべてのSEハンドルを削除する
    void DeleteAllSe();


    // BGMを読み込んで登録する（登録済みなら何もしない）
    bool LoadBgm(sora::BgmID id, const wchar_t* path);

    // 指定のBGMハンドルを取得する
    int GetBgmHandle(sora::BgmID id) const;

    // すべてのBGMハンドルを削除する
    void DeleteAllBgm();


    // SEの再生・停止
    void PlaySe(sora::SeID id, int playType = DX_PLAYTYPE_BACK) const;
    void StopSe(sora::SeID id) const;

    // BGMの再生・停止
    void PlayBgm(sora::BgmID id, bool loop = true);
    void StopBgm();

    // 再生中のSEを一時停止・再開する
    void PauseSe();
    void ResumeSe();

#pragma endregion

};