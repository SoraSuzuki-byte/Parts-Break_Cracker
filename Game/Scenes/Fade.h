/*
    @file   TitleScene.h
    @brief  フェードクラス
    @author 鈴木蒼良
    @date   2026年12月30日
*/// このクラスで何ができるのか、を先に知れるようにするために、関数宣言を 変数宣言よりも先に書くようにします。（プロジェクトで統一感がないかもだけど今後あたらしく作るファイルはこの形にします）

#pragma once

// 画面全体の黒フェード
class Fade
{
public:
    void StartOut();  // だんだん黒く
    void StartIn();   // だんだん明るく
    void Update(float elapsedTime);
    void Render() const;

    bool IsFading() const;
    bool IsBlackOut() const { return m_darkness >= 1.0f; }

private:
    float m_darkness = 0.0f;  // 0:透明 1:真っ黒
    bool m_isFadingOut = false;
};