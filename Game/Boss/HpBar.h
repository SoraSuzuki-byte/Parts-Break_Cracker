/*
 * @file   HpBar.h
 * @brief  テクスチャ式のHPバー（減少分の表示とヒット演出付き）
 * @author 鈴木蒼良
 * @date   2026年12月25日
 */
#pragma once

class ResourceManager;

class HpBar
{
public:
	// 満タンの状態に戻す
	void Reset();

	// HPが減ったことを伝える（ratio: 残りHPの割合 0〜1）
	void OnDamaged(float ratio);

	// 時間を進める
	void Update(float elapsedTime);

	// 描画する（x, y は画像の左上）
	void Render(const ResourceManager& resources, int x, int y) const;

private:
	static constexpr float HOLD_TIME = 1.0f;         // 減少分をそのまま見せる秒数
	static constexpr float SHRINK_TIME = 1.0f;       // 減少分が縮む秒数
	static constexpr float HIT_FRAME_TIME = 0.05f;   // ヒット演出の1コマの秒数

	static constexpr int FILL_LEFT = 156;            // 画像内のゲージ左端
	static constexpr int FILL_WIDTH = 514;           // ゲージの幅
	static constexpr int FILL_CENTER_Y = 56;         // ゲージの中心の高さ
	static constexpr int IMAGE_HEIGHT = 100;         // バー画像の高さ

	// 減少分の右端の割合
	float GetTrailRatio() const;

	// ゲージ画像を左から割合ぶんだけ描画する
	void RenderGauge(int handle, int x, int y, float ratio) const;

	float m_hpRatio = 1.0f;                          // 現在のHPの割合
	float m_shrinkFrom = 1.0f;                       // 減少分が縮み始める位置
	float m_elapsed = HOLD_TIME + SHRINK_TIME;       // 最後のダメージからの経過時間
};
