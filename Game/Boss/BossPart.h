/**
 * @file   BossPart.h
 *
 * @brief  ボスの部位に関するヘッダファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年10月21日
 */
#pragma once
#include <memory>
#include <vector>
#include <optional>
#include "Library/GameMath.h"
#include "IBossPartObserver.h"
#include "Game/Boss/States/PartNormalState.h"
#include "Game/Boss/States/PartDamagedState.h"
#include "Game/Boss/States/PartBrokenState.h"
#include "Game/Common/Animator.h"
struct GameContext;
class ResourceManager;


// 四角の当たり判定をする場合用の
struct HitBox
{
	Vector2D offset;   // 部位の位置からのずれ
	Vector2D halfSize;
};

class BossPart
{
private:
	// 画像用の変数
	int m_images[static_cast<int>(PartImage::Count)] = { -1 }; // 先頭しか初期化していないので、コンストラクタに全要素の初期化を書いた

	// 破壊エフェクト用
	Animator m_breakAnimator;

	// 破壊エフェクトのコマ配列（借りているだけ）
	const std::vector<int>* m_breakFrames = nullptr;


	// 通常のステート
	PartNormalState m_normalState;
	// HPが半分以下のステート
	PartDamagedState m_damagedState;
	// 壊れたステート
	PartBrokenState m_brokenState;
	// 今のステート
	BossPartState*    m_state       {nullptr};

	// 部位破壊などのイベントを通知するオブジェクト（通知先）
	IBossPartObserver* m_observer{ nullptr };

	// 何番目の部位か
	int m_index{};

	// 現在のHP
	int m_hp{};

	// 最大HP（記録用）
	int m_maxHp{};

	// 中心座標
	Vector2D m_centerPosition{};

	// 半径
	float m_radius{};

	// 最後にダメージを受けた攻撃の番号（0 は「まだなし」）
	int m_lastAttackId{};

	// 描画に使用する画像ハンドル（未設定時は -1）
	int m_graphicsHandle = -1;

	// 攻撃中か？
	bool m_isAttacking = false;

	// optional（値あり/なしを保持）：値があれば「四角の判定」
	std::optional<HitBox> m_hitBox;  

	bool m_isSolidWhenBroken = false;  // 壊れてもすり抜けないか


public:
	BossPart(const Vector2D& pos, float radius, int maxHp);

	// 自分のメンバを指すポインタを持つため、コピーとムーブを禁止する
	BossPart(const BossPart&) = delete;
	BossPart& operator=(const BossPart&) = delete;
	BossPart(BossPart&&) = delete;
	BossPart& operator=(BossPart&&) = delete;

	// 初期化・更新・描画
	void Initialize();
	void Update(float elapsedTime);
	void Render(const GameContext& gameContext)const;


	// 破壊アニメーションを開始させる
	void StartBreakEffect();



#pragma region 取得・設定

	// 破壊後も押し出し判定を残すかを設定する（既定は false）
	void SetSolidWhenBroken(bool isSolid) { m_isSolidWhenBroken = isSolid; }

	/// <summary>
	/// 攻撃中フラグを設定
	/// </summary>
	/// <param name="isAttacking">trueなら攻撃中になる</param>
	void SetAttacking(bool isAttacking) { m_isAttacking = isAttacking; }

	/// <summary>
	/// 矩形（AABB）の当たり判定を、設定する
	/// </summary>
	/// <param name="hitBox">部位の中心からのずれと半サイズを持つ当たり判定情報</param>
	void SetHitBox(const HitBox& hitBox) { m_hitBox = hitBox; }

	/// <summary>
	/// 部位で使用する画像セット（通常・ダメージ・攻撃・破壊エフェクト）を設定する
	/// </summary>
	/// <param name="rm">リソースマネージャー</param>
	/// <param name="set">設定する画像IDのセット</param>
	void SetImages(const ResourceManager& rm, const PartImageSet& set);

	/// <summary>
	/// 部位の状態に応じた画像ハンドルを設定する
	/// </summary>
	/// <param name="type">画像の種類（Normal など）</param>
	/// <param name="handle">ResourceManager で取得した画像ハンドル（未設定時は -1）</param>
	void SetImage(PartImage type, int handle)
	{
		m_images[static_cast<int>(type)] = handle;
	}

	/// <summary>
	/// 破壊エフェクト用のアニメーションコマ配列を設定する
	/// </summary>
	/// <param name="frames">ResourceManager で取得したハンドル配列へのポインタ（借りるだけ・所有権なし）</param>
	void SetBreakFrames(const std::vector<int>* frames)
	{
		m_breakFrames = frames;
	}


	// 当たったかどうかの判定
	bool IsHit(const Vector2D& center, float radius) const;

	// ダメージを受け、HPが減る
	void TakeDamage(int damage);

	// HPがあるかどうか
	bool IsBroken() const { return m_hp <= 0; }

	// 現在のHPのゲッター
	int GetHp() const {	return m_hp; }

	// 最大HPのゲッター
	int GetMaxHp() const { return m_maxHp; }

	// 半径・中心のゲッター
	Vector2D GetCenter() const { return m_centerPosition; }
	float GetRadius() const { return m_radius; }

	// Stateのゲッター
	PartNormalState* GetPartNormalState() { return &m_normalState; }
	PartDamagedState* GetPartDamagedState(){ return &m_damagedState; }
	PartBrokenState* GetPartBrokenState(){ return &m_brokenState; }


	/// <summary>
	/// 位置のセッター
	/// </summary>
	/// <param name="pos"></param>
	void SetPosition(const Vector2D& pos) { m_centerPosition = pos;	}

	/// <summary>
	/// 部位破壊通知用のオブザーバーとパーツのインデックスを設定する
	/// </summary>
	/// <param name="observer">オブザーバークラスの</param>
	/// <param name="index">設定する部位のインデックス</param>
	void SetObserver(IBossPartObserver* observer, int index);

	/// <summary>
	/// パーツが破壊されたことをオブザーバーに通知する
	/// </summary>
	void NotifyBroken();

	/// <summary>
	/// パーツを強制的に破壊状態にする
	/// </summary>
	void ForceBreak();

	/// <summary>
	/// 攻撃IDを確認し、未ヒットの攻撃であればダメージを受ける
	/// </summary>
	/// <param name="damage">受けるダメージ量</param>
	/// <param name="attackId">攻撃の識別番号（多段ヒット防止用）</param>
	/// <returns>ダメージを受けた場合はtrue、すでにヒット済みの場合はfalse</returns>
	bool TakeDamageFromAttack(int damage, int attackId);



	/// <summary>
	/// 円と重なっているか判定し、重なっていれば押し戻すベクトルを計算して処理もする
	/// </summary>
	/// <param name="center">円の中心</param>
	/// <param name="radius">円の半径</param>
	/// <param name="pushOut">円を押し出すベクトル（出力用）</param>
	/// <returns>円と重なっているかどうか</returns>
	bool CalcPushOut(const Vector2D& center, float radius, Vector2D& pushOut) const;


	/// <summary>
	/// 四角いと円の当たり判定を計算し、重なっていれば押し出すベクトルを計算して処理もする
	/// </summary>
	/// <param name="center">対象円の中心座標</param>
	/// <param name="radius">対象円の半径</param>
	/// <param name="pushOut">重なりを解消するための押し出しベクトル（出力）</param>
	/// <returns>重なっていれば true、そうでなければ false</returns>	
	bool CalcBoxPushOut(const Vector2D& center, float radius, Vector2D& pushOut) const;


#pragma endregion
// 内部処理
private:
	/// <summary>
	/// ステートを変更
	/// </summary>
	void ChangeState(BossPartState* nextState);


/// <summary>
/// 破壊状態に関わらず、四角と円が重なっているかだけを判定する
/// </summary>
/// <param name="center">判定対象の円の中心座標</param>
/// <param name="radius">判定対象の円の半径</param>
/// <returns>重なっていれば true、そうでなければ false</returns>
bool IsOverlappingBox(const Vector2D& center, float radius) const;

};

