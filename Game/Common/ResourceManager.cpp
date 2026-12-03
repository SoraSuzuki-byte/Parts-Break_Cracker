/*
    @file   ResourceManager.cpp
    @brief  リソースマネジャー
    @author 鈴木蒼良
    @date   2026年10月28日
*/
#include "pch.h"
#include "ResourceManager.h"
#include <cassert>

///// <summary>
///// グラフィックスハンドルを登録する
///// </summary>
///// <param name="id">登録するグラフィックスのID</param>
///// <param name="graphicsHandle">LoadGraph などで取得した画像ハンドル（-1 は不可）</param>
///// <remarks>
///// すでに同じIDが登録されている場合は、何もせず先の登録を維持する
///// </remarks>
//void ResourceManager::AddGraphicsHandle(sora::GraphicsID id, int graphicsHandle)
//{
//    assert(graphicsHandle != (-1) && "ResourceManager::AddGraphicsHandle::画像をロードできませんでした");
//
//    // 二重登録の防止
//    if (!m_graphicsHandles.contains(id))
//    {
//        m_graphicsHandles[id] = graphicsHandle;
//    }
//}
//// contains は、std::map や std::unordered_map などの連想配列に「そのキーがすでに登録されているか」を調べる関数です。あれば true、なければ false を返します。

/// <summary>
/// グラフィックスを読み込んで登録する
/// </summary>
/// <param name="id">登録するグラフィックスのID</param>
/// <param name="path">画像ファイルのパス</param>
/// <returns>登録済み、または読み込みに成功したら true</returns>
/// <remarks>
/// すでに同じIDが登録されている場合は、読み込まずに true を返す
/// </remarks>
bool ResourceManager::LoadGraphics(sora::GraphicsID id, const wchar_t* path)
{
    // 登録済みなら、読み込む前に終了する
    if (m_graphicsHandles.contains(id))
    {
        return true;
    }

    const int handle = LoadGraph(path);
    assert(handle != (-1) && "ResourceManager::LoadGraphics::画像をロードできませんでした");
    if (handle == (-1))
    {
        return false;   // リリースビルドで assert が無効でも安全にする
    }

    m_graphicsHandles.emplace(id, handle);
    return true;
}//// contains は、std::map や std::unordered_map などの連想配列に「そのキーがすでに登録されているか」を調べる関数です。あれば true、なければ false を返します。





/// <summary>
/// グラフィクスハンドルを削除する
/// </summary>
/// <param name="id">削除するグラフィクスのID</param>
void ResourceManager::DeleteGraphicsHandle(sora::GraphicsID id)
{
    auto it = m_graphicsHandles.find(id);   // 探すだけ（作らない）
    if (it != m_graphicsHandles.end())      // 見つかった場合だけ
    {
        DeleteGraph(it->second);
        m_graphicsHandles.erase(it);
    }
}





/// <summary>
/// すべてのグラフィックスハンドルを削除する
/// </summary>
void ResourceManager::DeleteAllGraphics()
{
    for (auto& pair : m_graphicsHandles)
    {
        if (pair.second != (-1))
        {
            DeleteGraph(pair.second);// pair が持っているデータのうち、2番目の要素を消している
        }
    }
    m_graphicsHandles.clear(); // clear() はコンテナに格納されている要素を削除するものであり、コンテナそのものを破棄するわけではありません。
}





/// <summary>
/// 指定のグラフィックスハンドルを取得する
/// </summary>
/// <param name="id">削除するグラフィックスのID</param>
/// <returns>グラフィックスハンドル。該当するIDが存在しない場合は-1</returns>
int ResourceManager::GetGraphicsHandle(sora::GraphicsID id) const
{
    auto it = m_graphicsHandles.find(id);
    if (it != m_graphicsHandles.end())
    {
        return it->second;
    }

    return (-1);
}





/// <summary>
/// 分割画像を読み込んで登録する
/// </summary>
/// <param name="entry">登録するアニメーションの分割設定</param>
/// <returns>登録済み、または読み込みに成功したら true</returns>
/// <remarks>
/// すでに同じIDが登録されている場合は、読み込まずに true を返す
/// </remarks>
bool ResourceManager::LoadDivGraphics(const sora::AnimationEntry& entry)
{
    if (m_animationHandles.contains(entry.id))// 登録済みなら、読み込む前に終了する
    {
        return true;
    }

    // 分割画像ハンドルを格納する配列を全コマ数分で初期化する（失敗時の値として -1 を設定）
    std::vector<int> handles(entry.allNum, -1);

    // 画像を指定の分割数・サイズで分割読み込みする（戻り値：成功時は 0、失敗時は -1）
    const int result = LoadDivGraph(entry.path, entry.allNum,
        entry.xNum, entry.yNum,
        entry.xSize, entry.ySize,
        handles.data());
    assert(result != (-1) && "ResourceManager::LoadDivGraphics::画像をロードできませんでした");
    if (result == (-1))
    {
        return false;
    }

    // 所有権をムーブしてマップに登録する
    m_animationHandles.emplace(entry.id, std::move(handles));
    return true;
}





/// <summary>
/// 全てのアニメーションを削除
/// </summary>
void ResourceManager::DeleteAllAnimations()
{
    for (auto& pair : m_animationHandles)
    {
        for (int handle : pair.second)
        {
            if (handle != (-1))
            {
                DeleteGraph(handle);
            }
        }
    }
    m_animationHandles.clear();
}





/// <summary>
/// アニメーションのハンドルを取得
/// </summary>
/// <param name="id">アニメーションID</param>
/// <returns>アニメーションのハンドル</returns>
const std::vector<int>& ResourceManager::GetAnimationHandles(sora::AnimationID id) const
{
    static const std::vector<int> empty{};   // 見つからない時に返す空配列
    auto it = m_animationHandles.find(id);
    if (it != m_animationHandles.end())
    {
        return it->second;
    }
    return empty;
}