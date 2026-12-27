/*
 * @file   MyLibTextWindow.h
 * @brief  DXライブラリ向け テキストウィンドウライブラリ
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#pragma once

#include <string>
#include <vector>

namespace mylib
{
    /**
     * @brief テキストウィンドウの動作状態
     */
    enum class TextWindowState
    {
        Closed,     // 非表示・非アクティブ
        Opening,    // 枠の開閉（展開）アニメーション中
        Typing,     // 高速文字送り中
        Waiting,    // 全文表示完了・閉じる命令待ち
        Erasing,    // 高速で1文字ずつ消去中（枠が縮み始める前段階）
        Closing     // 左右中央へ幅を縮めて閉じるアニメーション中
    };

    /**
     * @brief ウィンドウの見た目・文字送り設定
     */
    struct TextWindowConfig
    {
        // ウィンドウ矩形（基準：画面座標系、横幅は左右中央へ収縮）
        int posX = 160;                 // ウィンドウ左端X座標
        int posY = 40;                  // ウィンドウ上端Y座標
        int width = 960;                // ウィンドウ幅
        int height = 140;               // ウィンドウ高さ

        // ウィンドウ内パディング（テキスト描画領域の余白）
        int paddingLeft = 28;           // 左余白
        int paddingRight = 28;          // 右余白
        int paddingTop = 20;            // 上余白
        int paddingBottom = 20;         // 下余白
        int lineSpacing = 8;            // 行間（ピクセル）

        // 背景・枠線（DXライブラリカラー＆ブレンド）
        unsigned int bgColor = 0x10141C;        // 背景色（RGB）
        int bgAlpha = 190;                      // 背景不透明度（0〜255）
        unsigned int borderColor = 0xD0E0FF;    // 枠線色（RGB）
        int borderAlpha = 230;                  // 枠線不透明度（0〜255）
        int borderThickness = 2;                // 枠線の太さ（ピクセル）

        // テキスト描画設定
        unsigned int textColor = 0xFFFFFF;      // 文字色（RGB）
        int textAlpha = 255;                    // 文字不透明度（0〜255）
        int fontHandle = -1;                    // 外部フォントハンドル（-1でデフォルトフォント）

        // アニメーション時間（秒・実装しながら調整用）
        float openDuration = 0.25f;             // 開くアニメ時間
        float closeDuration = 0.25f;            // 閉じるアニメ時間

        // 文字送り・文字消去速度（文字/秒・実装しながら調整用）
        float typingCharsPerSec = 90.0f;        // 文字送り速度
        float eraseCharsPerSec = 180.0f;        // 文字消去速度（高速で1文字ずつ消す）
    };

    /**
     * @brief 1回につき1テキストを表示するウィンドウクラス
     */
    class TextWindow
    {
    public:
        TextWindow() = default;
        ~TextWindow() = default;

        /**
         * @brief 単一文字列（\n改行対応）でウィンドウを開く
         * @param text   表示テキスト
         * @param config ウィンドウ設定（省略時はデフォルト）
         */
        void Open(const std::wstring& text, const TextWindowConfig& config = {});

        /**
         * @brief 複数行配列でウィンドウを開く
         * @param lines  行ごとのテキスト配列
         * @param config ウィンドウ設定（省略時はデフォルト）
         */
        void Open(const std::vector<std::wstring>& lines, const TextWindowConfig& config = {});

        /**
         * @brief 閉じる命令を出す（文字を高速消去してから枠を左右中央へ閉じる）
         */
        void Close();

        /**
         * @brief 状態・アニメーション・文字送り/消去を更新する
         * @param elapsedTime 経過時間（秒）
         */
        void Update(float elapsedTime);

        /**
         * @brief ウィンドウとテキストを描画する
         */
        void Render() const;

        // 状態参照ヘルパ
        TextWindowState GetState() const { return m_state; }
        bool IsClosed() const { return m_state == TextWindowState::Closed; }
        bool IsTyping() const { return m_state == TextWindowState::Typing; }
        bool IsWaiting() const { return m_state == TextWindowState::Waiting; }
        bool IsClosingOrErasing() const
        {
            return m_state == TextWindowState::Erasing || m_state == TextWindowState::Closing;
        }

    private:
        // 内部行データ（折り返し・行単位の描画用）
        struct LineEntry
        {
            std::wstring text;
            size_t startCharIndex = 0; // フラット化した全文字列内の開始位置
        };

        // 入力行をフラット化し、最大幅に合わせて折り返す
        void BuildWrappedLines(const std::vector<std::wstring>& rawLines);

        // イージング（0.0〜1.0 -> 0.0〜1.0、滑らかな加減速）
        static float EaseInOutCubic(float t);

        // 枠（背景＋枠線）描画
        void DrawFrame(int drawX, int drawY, int drawW, int drawH) const;

        // テキスト描画（パディング基準・表示文字数制限）
        void DrawTextContent(int drawX, int drawY, int drawW, int drawH) const;

        // 1行分の高さ（フォントハンドル考慮）
        int GetLineHeight() const;

        // 文字列幅（フォントハンドル考慮）
        int GetTextWidth(const wchar_t* str, int charCount) const;

    private:
        TextWindowConfig m_config{};
        TextWindowState m_state = TextWindowState::Closed;

        std::wstring m_fullText;          // 改行を除いた全文字（文字数管理用）
        std::vector<LineEntry> m_lines;   // 描画用の行リスト

        float m_stateTimer = 0.0f;        // 現在状態の経過時間
        float m_charAccumulator = 0.0f;   // 文字送り・消去の端数積算
        size_t m_visibleCharCount = 0;    // 現在表示中の文字数
    };
}