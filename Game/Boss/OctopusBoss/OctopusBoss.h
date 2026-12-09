/**
 * @file   OctopusBoss.h
 *
 * @brief タコ型ボスのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月24日
 */

#pragma once
#include "Game/Boss/Boss.h"
#include "ITentacleObserver.h"
#include <vector>
#include <memory>
class Tentacle;
class OctopusFace;
class AttackPattern;
struct GameContext;

class OctopusBoss : public Boss, public ITentacleObserver
{
private:
	// 参照
	GameContext& m_gameContext;

	// 各段階の時間（秒）
	static constexpr float ENTER_TIME = 1.0f;		// 登場
	static constexpr float CHANCE_TIME = 3.5f;		// チャンス
	static constexpr float RETREAT_TIME = 1.0f;		// 退場

	// 画面外までの移動距離（ピクセル）
	static constexpr float OFFSCREEN_DISTANCE = 700.0f; // 触手全体を画面の右端に完全に隠すために必要な横移動の量

	/// <summary>
	/// ボスの行動段階（1サイクルの流れ）
	/// </summary>
	enum class Stage
	{
		Enter,      // 登場（画面外から定位置へ移動）
		Attack,     // 攻撃（触れるとダメージを与える）
		Chance,     // チャンス（攻撃が通り、部位を壊せる）
		Retreat     // 退場（画面外へ引っ込み、部位を復活させる）
	};
	// 現在の行動段階
	Stage m_stage{ Stage::Enter };
	// 現在の段階の残り時間（秒）
	float m_stageTimer{ ENTER_TIME };

    // ボス全体の基準位置（顔の中心）
	Vector2D m_position;     
	// 各触手の付け根の相対位置（m_tentacles と同じ順）
	std::vector<Vector2D> m_rootLocal;    


	static constexpr float FACE_HOME_X = 1280.0f;
	static constexpr float FACE_HOME_Y = 590.0f;
	static constexpr float MOVE_SPEED = 220.0f;   // px/秒
	static constexpr float STOP_DISTANCE = 1.0f;   // この距離よりは近づかない
	// ボス基準位置のX座標の可動範囲（左端の踏み込み限界〜右端の基準限界）
	static constexpr float MIN_X = 400.0f, MAX_X = 1280.0f;
	// ボス基準位置のY座標の可動範囲（上端限界〜下端限界）
	static constexpr float MIN_Y = 300.0f, MAX_Y = 650.0f;



	// 最初からある足が、攻撃状態になる時間帯
	static constexpr float ATTACK_TIME = 4.0f;

	// 片側の、触手の本数
	static constexpr int TENTACLE_COUNT = 4;
	// 触手1つあたりの部位の数
	static constexpr int TENTACLE_SEGMENT_COUNT = 18;

	// 最大HP
	static constexpr int MAX_HP = 500;
	// 1部位壊れるごとに減るHP量
	static constexpr int DAMAGE_PER_SEGMENT = 5;
	// 顔へのダメージ
	static constexpr int FACE_DAMAGE = 10;




	// 顔のインスタンス
	std::unique_ptr<OctopusFace> m_face;

	// 持っている触手のリスト
	std::vector<std::unique_ptr<Tentacle>> m_tentacles;

	// 攻撃パターンを保持するインスタンス
	std::unique_ptr<AttackPattern> m_pattern;
	// 地面から生やす触手（パターン用。非アクティブで事前生成する）
	std::vector<std::unique_ptr<Tentacle>> m_groundTentacles;

public:
#pragma region コンストラクタ・デストラクタ・コピーとムーブの禁止
	// コンストラクタ / デストラクタ
	OctopusBoss(GameContext& gameContext);
	~OctopusBoss() override;
	// 触手（Tentacle）が OctopusBoss の this を覚えるので、コピーおよびムーブを禁止する
	OctopusBoss(const OctopusBoss&) = delete;
	OctopusBoss& operator=(const OctopusBoss&) = delete;
	OctopusBoss(OctopusBoss&&) = delete;
	OctopusBoss& operator=(OctopusBoss&&) = delete;
#pragma endregion


#pragma region Boss からのオーバーライド

	void Initialize() override;
	void Update(float elapsedTime) override;
	void Render() const override;
	bool IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const override;
	bool IsAttacking() const override;
	int TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId) override;

	// ITentacleObserver からのオーバーライド（
	// 部位が1つ壊れたときに呼ばれる）
	void OnSegmentBroken() override;

#pragma endregion



	/// <summary>
	/// 攻撃状態中のボス移動を更新する
	/// </summary>
	/// <param name="elapsedTime">経過時間</param>
	void UpdateMovement(float elapsedTime);


	/// <summary>
	/// ボス基準位置を顔および全触手の付け根基準位置に反映する
	/// </summary>
	void ApplyPosition();


#pragma region 内部実装
private:
	// 行動段階（登場→攻撃→チャンス→退場）のタイマー更新と切り替え
	void UpdateStage(float elapsedTime);


	/// <summary>
	/// すべての通常触手の攻撃状態を一括で切り替える
	/// </summary>
	/// <param name="isAttacking">攻撃状態にする場合は true、解除する場合は false</param>
	void SetAllAttacking(bool isAttacking);

#pragma endregion
};

