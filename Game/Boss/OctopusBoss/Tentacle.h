/*
	@file   Tentacle.h
	@brief  触手クラスのヘッダーファイル
	@author 鈴木蒼良
	@date   2026年11月4日
*/
#pragma once
#include "Library/GameMath.h"
#include <vector>
#include <memory>
#include "Game/Boss/IBossPartObserver.h"
#include "Game/Boss/BossPart.h"
class ITentacleObserver;
struct GameContext;


// 触手の波のパラメータ
struct WaveParams
{
	float bend = 0.0f;   // 各節で一定に曲がる量
	float amplitude = 0.0f;   // 波の振れ幅(ラジアン)
	float speed = 0.0f;   // 波の速さ
	float phase = 0.0f;   // 節ごとの位相のずれ
	float time = 0.0f;   // 波の現在時刻
};



class Tentacle 
	: public IBossPartObserver
{
private:
	// GameContextの参照
	GameContext& m_gameContext;


	// 部位（関部位）と部位の間の長さ
	static constexpr float SEGMENT_LENGTH = 30.0f;

	// 根元の半径
	static constexpr float BASE_RADIUS   = 27.0f;

	// 部位1つあたりの最大HP
	static constexpr int PART_MAX_HP = 100;


	// 崩壊が次の部位へ進むまでの時間（秒）
	static constexpr float COLLAPSE_INTERVAL = 0.05f;



	// 本来の付け根の座標
	Vector2D m_homeRoot{};

	// 付け根の座標
	Vector2D m_root{};

	// 付け根の向き（ラジアン）
	float m_rootAngle{}; // 値を0ではなく、DX_PI_Fにすると左向き

	// 伸び具合
	float m_lengthScale{ 1.0f };

	// false なら描画・判定を飛ばす
	bool m_isActive{ true };

	//部位の数
	int m_segmentCount{};

	// 部位（位置・半径・HP・状態を持つ）
	std::vector<std::unique_ptr<BossPart>> m_parts{};
	
	// 次に壊す部位の番号（-1 なら崩壊していない）
	int m_collapseIndex{ -1 };

	// 次の部位を壊すまでの残り時間
	float m_collapseTimer{};

	// 攻撃中であるか
	bool m_isAttacking{};

	// 部位が壊れたことを通知する先
	ITentacleObserver* m_observer{ nullptr };

	// パターンから渡される波のパラメータ
	WaveParams m_wave;

	// パターンによるずらし量
	Vector2D m_rootOffset{ 0.0f, 0.0f };   

	// 1.0:左向き、-1.0:右向き（揺れを鏡写しにする）
	float m_waveSign{ 1.0f };   

public:
	// コンストラクタ / デストラクタ
	Tentacle(GameContext& gameContext, const Vector2D& root, int segmentCount, const PartImageSet& images);
	~Tentacle();
	
	// 部位が Tentacle の this を覚えるので、コピーおよびムーブを禁止する
	Tentacle(const Tentacle&) = delete;
	Tentacle& operator=(const Tentacle&) = delete;
	Tentacle(Tentacle&&) = delete;
	Tentacle& operator=(Tentacle&&) = delete;

	// 更新 / 描画
	void Update(float elapsedTime);
	void Render() const;

	/// <summary>
	/// プレイヤーの攻撃を受ける（当たった部位の個数を返す）
	/// </summary>
	/// <param name="center">円の中心</param>
	/// <param name="radius">円の半径</param>
	/// <param name="damage">ダメージ量</param>
	/// <returns></returns>
	int TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId);

	/// <summary>
	/// index番目の部位にダメージを与える
	/// </summary>
	/// <param name="index">部位の番号</param>
	/// <param name="damage">ダメージ量</param>
	void TakeDamage(int index, int damage);

	/// <summary>
	/// 部位が 壊れた時に呼ばれる（Observer）
	/// </summary>
	/// <param name="index">壊れた部位の番号</param>
	void OnPartBroken(int index) override;


	/// <summary>
	/// 円（プレイヤ等）と触手の各部位との当たり判定を行い、押し戻しベクトルを計算する
	/// </summary>
	/// <param name="center">円の中心座標</param>
	/// <param name="radius">円の半径</param>
	/// <param name="pushOut">円を押し出すベクトル</param>
	/// <param name="dealsDamage">触手がダメージを与える状態かどうか</param>
	/// <returns>いずれかの部位と重なっているか</returns>
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const;




#pragma region 設定・取得

	/// <summary>
	/// 現在の伸び具合を取得する（0.0f〜1.0f）
	/// </summary>
	float GetLengthScale() const { return m_lengthScale; }


	/// <summary>
	/// 波の現在時刻を設定する（触手ごとの揺れタイミングをずらす用）
	/// </summary>
	/// <param name="time">波の開始時刻</param>
	void SetWaveTime(float time) { m_wave.time = time; }


	/// <summary>
	/// 触手の波の符号（揺れやうねりの向き）を設定する
	/// </summary>
	/// <param name="sign">波の符号（例: +1.0f または -1.0f）</param>
	void SetWaveSign(float sign) { m_waveSign = sign; }


	/// <summary>
	/// 現在の前フレームからの経過時間を維持したまま、波の形状パラメータを設定する
	/// </summary>
	/// <param name="wave">波のパラメータ</param>
	void SetWaveShape(const WaveParams& wave)
	{
		m_wave.bend = wave.bend;
		m_wave.amplitude = wave.amplitude;
		m_wave.speed = wave.speed;
		m_wave.phase = wave.phase;
	}



	/// <summary>
	/// 攻撃中のフラグを取得
	/// </summary>
	/// <returns>攻撃中かどうか</returns>
	bool IsAttacking() const { return m_isAttacking; }


	/// <summary>
	/// 通知先（ボス）を登録する
	/// </summary>
	/// <param name="observer">通知先のオブザーバー</param>
	void SetObserver(ITentacleObserver* observer) { m_observer = observer; }


	/// <summary>
	/// 本来の位置からのずらし量（オフセット）を設定する
	/// </summary>
	/// <param name="offset">基準位置からの移動量</param>
	void SetRootOffset(const Vector2D& offset);

	
	/// <summary>
	/// 壊れた部位と崩壊状態を元に戻す
	/// </summary>
	void Restore();


	/// <summary>
	/// 攻撃中かどうかを設定する
	/// </summary>
	/// <param name="isAttacking">攻撃中ならtrue</param>
	void SetAttacking(bool isAttacking) { m_isAttacking = isAttacking; }


	/// <summary>
	/// 根元の初期位置を設定
	/// </summary>
	/// <param name="homeRoot">初期位置</param>
	void SetHomeRoot(const Vector2D& homeRoot);


	/// <summary>
	/// 向きを設定
	/// </summary>
	/// <param name="angle">付け根の向き（ラジアン）</param>
	void SetRootAngle(float angle);


	/// <summary>
	/// 伸び具合を設定（0.0f〜1.0f ）
	/// </summary>
	void SetLengthScale(float scale);


	/// <summary>
	/// アクティブにする
	/// </summary>
	/// <param name="isActive">有効にする場合は true、無効にする場合は false</param>
	void SetActive(bool isActive);


	/// <summary>
	/// アクティブかどうか
	/// </summary>
	bool IsActive() const { return m_isActive; }

#pragma endregion


private:
	// 崩壊（壊れた部位より 先端側を、1部位ずつ壊していく）を、進める
	void UpdateCollapse(float elapsedTime);
	

	// 到達できるリーチ
	float CalcReach() const 
	{
		return m_segmentCount 
			* SEGMENT_LENGTH 
			* m_lengthScale + BASE_RADIUS;
	}

};