/*
 * @file   MyLibTextWindow.cpp
 * @brief  DXライブラリ向け テキストウィンドウライブラリ実装
    @author 鈴木蒼良
    @date   2026年12月27日
*/

#include "pch.h"
#include "MyLibTextWindow.h"

#include "DxLib.h"
#include <algorithm>

namespace mylib
{
    namespace
    {
        // 0.0〜1.0 のクランプ
        float Clamp01(float v)
        {
            return (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v);
        }

        // \n を区切りとして行配列へ分解（\r は除去）
        std::vector<std::wstring> SplitByNewline(const std::wstring& text)
        {
            std::vector<std::wstring> result;
            std::wstring current;

            for (wchar_t ch : text)
            {
                if (ch == L'\r')
                {
                    continue;
                }
                if (ch == L'\n')
                {
                    result.push_back(current);
                    current.clear();
                }
                else
                {
                    current.push_back(ch);
                }
            }
            result.push_back(current);
            return result;
        }
    }

    void TextWindow::Open(const std::wstring& text, const TextWindowConfig& config)
    {
        Open(SplitByNewline(text), config);
    }

    void TextWindow::Open(const std::vector<std::wstring>& lines, const TextWindowConfig& config)
    {
        m_config = config;
        m_config.width = (std::max)(1, m_config.width);
        m_config.height = (std::max)(1, m_config.height);
        m_config.typingCharsPerSec = (std::max)(1.0f, m_config.typingCharsPerSec);
        m_config.eraseCharsPerSec = (std::max)(1.0f, m_config.eraseCharsPerSec);

        BuildWrappedLines(lines);

        m_stateTimer = 0.0f;
        m_charAccumulator = 0.0f;
        m_visibleCharCount = 0;

        // 開くアニメ時間が0以下なら即文字送りへ
        if (m_config.openDuration <= 0.0f)
        {
            m_state = m_fullText.empty() ? TextWindowState::Waiting : TextWindowState::Typing;
        }
        else
        {
            m_state = TextWindowState::Opening;
        }
    }

    void TextWindow::Close()
    {
        // すでに閉じている、または閉じる工程に入っている場合は何もしない
        if (m_state == TextWindowState::Closed || m_state == TextWindowState::Closing)
        {
            return;
        }

        // 文字が残っていれば、枠が縮み始める前に高速で1文字ずつ消す
        if (m_visibleCharCount > 0 && m_config.eraseCharsPerSec > 0.0f)
        {
            m_state = TextWindowState::Erasing;
            m_stateTimer = 0.0f;
            m_charAccumulator = 0.0f;
            return;
        }

        // 文字がなければ即座に枠の収縮へ
        m_visibleCharCount = 0;
        m_stateTimer = 0.0f;
        if (m_config.closeDuration <= 0.0f)
        {
            m_state = TextWindowState::Closed;
        }
        else
        {
            m_state = TextWindowState::Closing;
        }
    }

    void TextWindow::Update(float elapsedTime)
    {
        if (m_state == TextWindowState::Closed)
        {
            return;
        }

        const float dt = (std::max)(0.0f, elapsedTime);
        m_stateTimer += dt;

        switch (m_state)
        {
            case TextWindowState::Opening:
            {
                if (m_stateTimer >= m_config.openDuration)
                {
                    m_stateTimer = 0.0f;
                    m_charAccumulator = 0.0f;
                    m_state = m_fullText.empty() ? TextWindowState::Waiting : TextWindowState::Typing;
                }
                break;
            }

            case TextWindowState::Typing:
            {
                m_charAccumulator += dt * m_config.typingCharsPerSec;
                const size_t addCount = static_cast<size_t>(m_charAccumulator);
                if (addCount > 0)
                {
                    m_charAccumulator -= static_cast<float>(addCount);
                    m_visibleCharCount = (std::min)(m_fullText.size(), m_visibleCharCount + addCount);
                }

                if (m_visibleCharCount >= m_fullText.size())
                {
                    m_visibleCharCount = m_fullText.size();
                    m_state = TextWindowState::Waiting;
                    m_stateTimer = 0.0f;
                    m_charAccumulator = 0.0f;
                }
                break;
            }

            case TextWindowState::Waiting:
            {
                // Close() が呼ばれるまで待機
                break;
            }

            case TextWindowState::Erasing:
            {
                m_charAccumulator += dt * m_config.eraseCharsPerSec;
                const size_t removeCount = static_cast<size_t>(m_charAccumulator);
                if (removeCount > 0)
                {
                    m_charAccumulator -= static_cast<float>(removeCount);
                    if (removeCount >= m_visibleCharCount)
                    {
                        m_visibleCharCount = 0;
                    }
                    else
                    {
                        m_visibleCharCount -= removeCount;
                    }
                }

                // 文字がすべて消えたら、左右中央へ枠を縮める Closing へ遷移
                if (m_visibleCharCount == 0)
                {
                    m_stateTimer = 0.0f;
                    m_charAccumulator = 0.0f;
                    if (m_config.closeDuration <= 0.0f)
                    {
                        m_state = TextWindowState::Closed;
                    }
                    else
                    {
                        m_state = TextWindowState::Closing;
                    }
                }
                break;
            }

            case TextWindowState::Closing:
            {
                if (m_stateTimer >= m_config.closeDuration)
                {
                    m_stateTimer = 0.0f;
                    m_state = TextWindowState::Closed;
                }
                break;
            }

            default:
                break;
        }
    }

    void TextWindow::Render() const
    {
        if (m_state == TextWindowState::Closed)
        {
            return;
        }

        // 枠の横幅スケール計算（Opening: 0->1, Closing: 1->0, その他: 1）
        float widthScale = 1.0f;
        if (m_state == TextWindowState::Opening)
        {
            const float t = Clamp01(m_stateTimer / m_config.openDuration);
            widthScale = EaseInOutCubic(t);
        }
        else if (m_state == TextWindowState::Closing)
        {
            const float t = Clamp01(m_stateTimer / m_config.closeDuration);
            widthScale = 1.0f - EaseInOutCubic(t);
        }

        const int drawW = (std::max)(1, static_cast<int>(static_cast<float>(m_config.width) * widthScale));
        const int drawH = m_config.height;
        const int centerX = m_config.posX + m_config.width / 2;
        const int drawX = centerX - drawW / 2; // 左右中央基準で拡縮
        const int drawY = m_config.posY;

        // 矩形＋枠線を描画
        DrawFrame(drawX, drawY, drawW, drawH);

        // 文字は縮み始める前（Opening完了後〜Erasing中）のみ描画する
        const bool canDrawText =
            (m_state == TextWindowState::Typing) ||
            (m_state == TextWindowState::Waiting) ||
            (m_state == TextWindowState::Erasing);

        if (canDrawText && m_visibleCharCount > 0)
        {
            DrawTextContent(m_config.posX, m_config.posY, m_config.width, m_config.height);
        }
    }

    void TextWindow::BuildWrappedLines(const std::vector<std::wstring>& rawLines)
    {
        m_fullText.clear();
        m_lines.clear();

        const int maxTextWidth = (std::max)(1, m_config.width - m_config.paddingLeft - m_config.paddingRight);

        for (const auto& rawLine : rawLines)
        {
            // 改行を挟んだ各行をさらに折り返し判定
            const std::vector<std::wstring> splitLines = SplitByNewline(rawLine);

            for (const auto& src : splitLines)
            {
                if (src.empty())
                {
                    m_lines.push_back(LineEntry{ L"", m_fullText.size() });
                    continue;
                }

                size_t pos = 0;
                while (pos < src.size())
                {
                    size_t len = 1;
                    while (pos + len <= src.size())
                    {
                        const int w = GetTextWidth(src.c_str() + pos, static_cast<int>(len));
                        if (w > maxTextWidth && len > 1)
                        {
                            len--;
                            break;
                        }
                        len++;
                    }
                    if (pos + len > src.size())
                    {
                        len = src.size() - pos;
                    }

                    const std::wstring chunk = src.substr(pos, len);
                    m_lines.push_back(LineEntry{ chunk, m_fullText.size() });
                    m_fullText += chunk;
                    pos += len;
                }
            }
        }
    }

    float TextWindow::EaseInOutCubic(float t)
    {
        const float c = Clamp01(t);
        if (c < 0.5f)
        {
            return 4.0f * c * c * c;
        }
        const float f = -2.0f * c + 2.0f;
        return 1.0f - (f * f * f) / 2.0f;
    }

    void TextWindow::DrawFrame(int drawX, int drawY, int drawW, int drawH) const
    {
        const int x1 = drawX;
        const int y1 = drawY;
        const int x2 = drawX + drawW;
        const int y2 = drawY + drawH;

        // 半透明の背景矩形
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_config.bgAlpha);
        DrawBox(x1, y1, x2, y2, m_config.bgColor, TRUE);

        // 枠線（上下左右を太さ指定で描画）
        const int t = (std::max)(1, m_config.borderThickness);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_config.borderAlpha);
        DrawBox(x1, y1, x2, y1 + t, m_config.borderColor, TRUE);          // 上
        DrawBox(x1, y2 - t, x2, y2, m_config.borderColor, TRUE);          // 下
        DrawBox(x1, y1, x1 + t, y2, m_config.borderColor, TRUE);          // 左
        DrawBox(x2 - t, y1, x2, y2, m_config.borderColor, TRUE);          // 右

        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    void TextWindow::DrawTextContent(int drawX, int drawY, int drawW, int drawH) const
    {
        const int textX = drawX + m_config.paddingLeft;
        const int textY = drawY + m_config.paddingTop;
        const int clipRight = drawX + drawW - m_config.paddingRight;
        const int clipBottom = drawY + drawH - m_config.paddingBottom;

        if (textX >= clipRight || textY >= clipBottom)
        {
            return;
        }

        const int lineHeight = GetLineHeight();

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_config.textAlpha);

        for (size_t i = 0; i < m_lines.size(); ++i)
        {
            const int y = textY + static_cast<int>(i) * (lineHeight + m_config.lineSpacing);
            if (y >= clipBottom)
            {
                break;
            }

            const LineEntry& entry = m_lines[i];
            if (entry.startCharIndex >= m_visibleCharCount)
            {
                break;
            }

            const size_t remaining = m_visibleCharCount - entry.startCharIndex;
            const size_t drawCount = (std::min)(entry.text.size(), remaining);
            if (drawCount == 0)
            {
                continue;
            }

            const std::wstring visibleLine = entry.text.substr(0, drawCount);

            if (m_config.fontHandle >= 0)
            {
                DrawStringToHandle(textX, y, visibleLine.c_str(), m_config.textColor, m_config.fontHandle);
            }
            else
            {
                DrawString(textX, y, visibleLine.c_str(), m_config.textColor);
            }
        }

        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    int TextWindow::GetLineHeight() const
    {
        if (m_config.fontHandle >= 0)
        {
            const int size = GetFontSizeToHandle(m_config.fontHandle);
            return (size > 0) ? size : 16;
        }
        const int size = GetFontSize();
        return (size > 0) ? size : 16;
    }

    int TextWindow::GetTextWidth(const wchar_t* str, int charCount) const
    {
        if (charCount <= 0 || str == nullptr)
        {
            return 0;
        }
        std::wstring sub(str, static_cast<size_t>(charCount));
        if (m_config.fontHandle >= 0)
        {
            return GetDrawStringWidthToHandle(sub.c_str(), static_cast<int>(sub.size()), m_config.fontHandle);
        }
        return GetDrawStringWidth(sub.c_str(), static_cast<int>(sub.size()));
    }
}