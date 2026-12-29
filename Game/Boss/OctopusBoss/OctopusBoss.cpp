/**
 * @file   OctopusBoss.cpp
 *
 * @brief タコ型ボスのクラス
 *
 * @author 鈴木蒼良
 *
 * @date   2026年11月24日
 */

#include "pch.h"
#include "OctopusBoss.h"
#include "Tentacle.h"
#include "OctopusFace.h"
#include "Patterns/AttackPattern.h"
#include "Patterns/SlamPattern.h"
#include "Patterns/ThrustPattern.h"
#include "Patterns/AttackContext.h"
#include "Game/Common/GameContext.h"

// このファイルでのみ使える（複数読まれるヘッダーとは違うので、1つだけになるstaticを付けなくていい）
namespace
{
	constexpr float TURN_FADE_TIME = 0.24f;    // フェード全体の時間（向きを変える時の）
	constexpr float TURN_DELAY = 0.4f;        // 振り向くまでの待ち時間
	constexpr float TURN_DEAD_ZONE = 20.0f;   // この幅以内なら左右を判定しない
	constexpr float INITIAL_FACE_X = 640;     // 初期位置X
	constexpr float INITIAL_FACE_Y = -420.0f; // 初期位置Y 
	constexpr float MOVE_SPEED = 220.0f;      // 攻撃時の移動速度
	constexpr float RETREAT_SPEED = 40.0f;    // 攻撃していないときに 離れる速さ
	constexpr float STOP_DISTANCE = 1.0f;     // この距離よりは近づかない


	// ボス基準位置のX座標の可動範囲
	constexpr float MIN_X = 400.0f;;
	constexpr float MAX_X = 880.0f;
	// ボス基準位置のY座標の可動範囲
	constexpr float MAX_Y = 650.0f;
	// 戦闘中、これより上には行かない
	constexpr float BATTLE_MIN_Y = 150.0f;


	// 触手ごとにずらす波の動きの 秒数
	constexpr float WAVE_TIME_OFFSET_STEP = 1.3f;

	// 通常触手の本数
	constexpr int TENTACLE_COUNT = 4;
	// 通常触手1つあたりの部位の数
	constexpr int TENTACLE_SEGMENT_COUNT = 16;
	// 叩きつけ触手1つあたりの部位の数
	constexpr int SLAM_SEGMENT_COUNT = 35;
	// 突き触手1つあたりの部位の数
	constexpr int THRUST_SEGMENT_COUNT = 30;

	// 最大HP
	constexpr int MAX_HP = 1000;
	// 1部位壊れるごとに減るHP量
	constexpr int DAMAGE_PER_SEGMENT = 5;
	// このHP以下になると、攻撃フェーズに追加アクションを行う（最大HPの3分の2）
	constexpr int EXTRA_ACTION_HP = MAX_HP * 2 / 3;

	// 攻撃の時間
	constexpr float ATTACK_TIME   = 3.0f;        // 攻撃フェーズの長さ
	constexpr float INTERVAL_TIME = 4.0f;        // インターバルの長さ
	constexpr float INITIAL_ATTACK_TIMEINTERVAL = 1.0f;// 初めのインターバル
	
	constexpr float CHARGE_TIME = 6.0f;   // ビームのチャージの時間
	constexpr float FIRE_TIME = 1.0f;     // ビームを撃っている時間	
	constexpr float BEAM_LENGTH = 1600.0f;// ビームの長さ
	constexpr float BEAM_WIDTH = 40.0f;	 // ビームの太さ
	constexpr float CHARGE_EFFECT_SCALE = 0.5f;// チャージエフェクトの縮小率
	constexpr float PHASE1_INTERVAL = 3.0f;    // // フェーズ１のインターバル時間          

	// チャージのキャンセルに関した定数
	constexpr float CANCEL_EFFECT_TIME = 0.4f;   // 演出の長さ（秒）
	constexpr float CANCEL_SHAKE_WIDTH = 10.0f;  // 震えの幅
	constexpr float CANCEL_SHAKE_SPEED = 60.0f;  // 震えの速さ
	constexpr float CANCEL_RING_RADIUS = 120.0f; // 輪の最大半径
	constexpr int   CANCEL_SPARK_COUNT = 8;      // 火花の本数
	constexpr int   CANCEL_DAMAGE      = 100;    // チャージ中断で受けるダメージ量

	// ビームに関する定数
	constexpr float BEAM_FRAME_TIME = 0.05f;   // 1コマの表示時間（秒）
	constexpr float BEAM_FRAME_WIDTH = 256.0f; // 素材の1コマの幅
	constexpr float BEAM_FRAME_HEIGHT = 128.0f;// 素材の1コマの高さ
	constexpr float BEAM_CORE_HEIGHT = 50.0f;  // 素材内の光線の太さ（目安）
}




 /// <summary>
 /// コンストラクタ
 /// </summary>
OctopusBoss::OctopusBoss(GameContext& gameContext)
	: Boss{ MAX_HP }
	, m_gameContext{ gameContext }
	, m_position        { INITIAL_FACE_X, 
						  INITIAL_FACE_Y }
	, m_attackPhaseTimer{ INITIAL_ATTACK_TIMEINTERVAL }
{
	//「叩きつけ攻撃を作って、フェーズ1の技リスト（m_tentaclePatterns）の末尾に追加
	m_tentaclePatterns.push_back(std::make_unique<SlamPattern>());
	// 突き攻撃...
	m_tentaclePatterns.push_back(std::make_unique<ThrustPattern>());

	// 顔のインスタンスを作る
	m_face = std::make_unique<OctopusFace>(m_gameContext, m_position);


#pragma region 触手

	const PartImageSet tentacleImages// 触手部位で使う画像
	{
		sora::GraphicsID::TentacleNormal,
		sora::GraphicsID::TentacleDamaged,
		sora::GraphicsID::TentacleAttack,
		sora::AnimationID::TentacleBroken,
	};


	// 叩きつけ触手の生成・初期配置
	m_slamTentacle = std::make_unique<Tentacle>(
		m_gameContext,
		Vector2D{ 0.0f, 720.0f },
		SLAM_SEGMENT_COUNT,
		tentacleImages
	);
	m_slamTentacle->SetObserver(this);
	m_slamTentacle->SetActive(false);

	// 突き触手の生成（位置は ThrustPattern が決めるので仮の値）
	m_thrustTentacle = std::make_unique<Tentacle>(
		m_gameContext,
		Vector2D{ 0.0f, 0.0f },
		THRUST_SEGMENT_COUNT,
		tentacleImages
	);
	m_thrustTentacle->SetObserver(this);
	m_thrustTentacle->SetActive(false);


	// 通常触手の、横の間隔
	constexpr float ROOT_INTERVAL_X = 40.0f;
	// 顔の中心から根元までの、下方向の距離
	constexpr float ROOT_OFFSET_Y = 30.0f;

	// メモリ上を事前確保
	m_tentacles.reserve(TENTACLE_COUNT);
	m_rootLocal.reserve(TENTACLE_COUNT);

	// 通常の触手が常時ゆらゆら揺れるためのパラメータ
	WaveParams wave;
	wave.bend = 0.02f;
	wave.amplitude = 0.18f;
	wave.speed = 1.2f;
	wave.phase = 0.26f;

	for (int i = 0; i < TENTACLE_COUNT; ++i)
	{
		// 顔の中心Xを基準に、左右へ均等に並べる
		const float centeredIndex = i - (TENTACLE_COUNT - 1) / 2.0f;
		const Vector2D local{ ROOT_INTERVAL_X * centeredIndex, ROOT_OFFSET_Y };

		// 初期配置の付け根座標（基準位置 + 相対位置）で触手を生成
		auto tentacle = std::make_unique<Tentacle>(
			m_gameContext,
			m_position + local,
			TENTACLE_SEGMENT_COUNT,
			tentacleImages
		);

		// 触手に「壊れたら自分(this)に連絡してね」と登録する
		tentacle->SetObserver(this);

		// 通常の触手はパターンに頼らず、常に揺れる設定を適用する
		tentacle->SetWaveShape(wave);
		tentacle->SetWaveTime(WAVE_TIME_OFFSET_STEP * i);

		// ApplyPosition() 時に同じインデックスで参照できるよう、相対位置と触手本体を同じ順で保持
		m_rootLocal.push_back(local);
		m_tentacles.push_back(std::move(tentacle));
	}

	// 顔と触手の向き（左向き）と、触手の揺れの符号を反映
	ApplyFacing();


#pragma endregion

}





///デストラクタ
OctopusBoss::~OctopusBoss() = default;// unique_ptr<Tentacle> を正しく破棄するため .cpp 側に書く


/// <summary>
/// 初期化
/// </summary>
void OctopusBoss::Initialize()
{
	ResetHp();
	m_cancelEffectTimer = 0.0f;
	m_position = Vector2D{ INITIAL_FACE_X, INITIAL_FACE_Y };
	m_attackPhase = AttackPhase::Interval;
	m_attackPhaseTimer = INTERVAL_TIME;
	m_isFacingRight = false;
	m_turnTimer = 0.0f;
	m_turnFadeTimer = 0.0f;
	m_face->SetAttacking(false);
	ApplyFacing();
	ApplyPosition();


	// 壊れた節などを元の状態に戻す
	for (auto& tentacle : m_tentacles)
	{
		if (tentacle != nullptr) {
			tentacle->Restore();
		}
	}

	// --- フェーズ1の状態を戻す ---
	m_currentTentaclePattern = nullptr;
	m_phase1Wait = PHASE1_INTERVAL; // コンストラクタの初期値と同じにする

	// 壊れた部位を戻す
	m_slamTentacle->Restore();
	m_thrustTentacle->Restore();

	// 技の途中で止まっても、状態が残らないようにする
	m_slamTentacle->SetAttacking(false);
	m_thrustTentacle->SetAttacking(false);
	m_thrustTentacle->SetActive(false);
}






/// <summary>
/// 更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::Update(float elapsedTime)
{

	AttackContext context{ *m_slamTentacle, *m_thrustTentacle, GetTargetPosition() };
	const BossPhase phase = GetPhase();

	switch (phase)
	{
		case BossPhase::Phase1:
			UpdatePhase1(elapsedTime);
			break;

		case BossPhase::Phase2:
			// やりかけのフェーズ1技があればキャンセルして縮める
			if (m_currentTentaclePattern != nullptr)
			{
				m_currentTentaclePattern->Cancel(context);
				UpdateTentaclePattern(context, elapsedTime);
			}
			break;

		case BossPhase::Phase3:
			// フェーズ2の行動と並行して、フェーズ1の触手攻撃も再開
			UpdateTentaclePattern(context, elapsedTime);
			break;
	}

	// フェーズ1・フェーズ3の触手本体更新（フェーズ2でキャンセル中も縮むように更新する）
	if ((phase == BossPhase::Phase1) ||
		(phase == BossPhase::Phase3) ||
		m_currentTentaclePattern != nullptr)
	{
		m_slamTentacle->Update(elapsedTime);
		m_thrustTentacle->Update(elapsedTime);
	}

	// フェーズ2・フェーズ3の本体（顔・ビーム・通常触手）更新
	if ((phase == BossPhase::Phase2) ||
		(phase == BossPhase::Phase3))
	{
		// 行動段階を更新
		UpdateAttackPhase(elapsedTime);

		// チャージエフェクトのアニメーションを更新
		if (m_attackPhase == AttackPhase::Charge) {
			m_chargeEffectAnimator.Update(elapsedTime);
		}
		// ビームのアニメーションを更新
		if (m_attackPhase == AttackPhase::Fire) {
			m_beamAnimator.Update(elapsedTime);
		}

		// 攻撃中のボス移動を更新
		UpdateMovement(elapsedTime);

		// プレイヤーが反対にいるかを確認し、時間が経てば向きを切り替える
		UpdateFacing(elapsedTime);

		// チャージキャンセルの演出のタイマーを進める（0未満にはならない）
		m_cancelEffectTimer = std::max(0.0f, m_cancelEffectTimer - elapsedTime);

		// ボス基準位置を、顔と全触手の付け根の基準位置に反映する
		ApplyPosition();

		// 顔の更新
		m_face->Update(elapsedTime);

		// 通常触手を更新
		for (auto& tentacle : m_tentacles)
		{
			tentacle->Update(elapsedTime);
		}
	}
}



/// <summary>
/// 描画
/// </summary>
void OctopusBoss::Render() const
{
	const BossPhase phase = GetPhase();

	// 叩きつけ・突き触手（フェーズ1と3、またはフェーズ2のキャンセル縮み中）
	if ((phase == BossPhase::Phase1) || 
		(phase == BossPhase::Phase3) ||
		m_currentTentaclePattern != nullptr)
	{
		m_slamTentacle->Render();
		m_thrustTentacle->Render();
	}

	if ((phase == BossPhase::Phase2) ||
		(phase == BossPhase::Phase3))
	{
		// 透明度を設定
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, GetBodyAlpha());

		// 触手の描画
		for (const auto& tentacle : m_tentacles)
		{
			tentacle->Render();
		}
		// 顔の描画
		m_face->Render();

		
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0); // 透明度をもとに戻す


		RenderChargeEffect();
		RenderChargeCancelEffect();
		RenderBeam();	
	}
}





/// <summary>
/// 触手および顔との当たり判定を行い、最大めり込み量から押し出しベクトルを計算する
/// </summary>
/// <param name="center">判定対象の円の中心座標</param>
/// <param name="radius">判定対象の円の半径</param>
/// <param name="pushOut">一番大きくめり込んだ部位・顔からの押し出しベクトル（出力）</param>
/// <param name="dealsDamage">接触ダメージが発生する部位に触れた場合 true、それ以外は false（出力）</param>
/// <returns>触手または顔のいずれかと衝突していれば true、していなければ false</returns>
bool OctopusBoss::IsCollidingWithCircle(const Vector2D& center, float radius, Vector2D& pushOut, bool& dealsDamage) const
{
	bool isHit = false;
	Vector2D maxPushOut{ 0.0f, 0.0f };
	float maxLenSq = 0.0f;

	// 最初は「ダメージなし」にしておき、危険な触手に触れたときだけ true にする
	dealsDamage = false;

	// 触手との判定
	for (const auto& tentacle : GetBodyTentacles())
	{
		Vector2D tempPushOut{ 0.0f, 0.0f };

		// 触手ごとの結果を一時変数で受ける（直接渡すと、前の触手の true が上書きされるため）
		bool tempDealsDamage{ false };

		if (tentacle->IsCollidingWithCircle(center, radius, tempPushOut, tempDealsDamage))
		{
			isHit = true;

			// 1本でも攻撃中の触手に触れていたら true にする（false は代入しない）
			if (tempDealsDamage)
			{
				dealsDamage = true;
			}

			// 一番大きくめり込んだ押し出し量を採用する
			const float lenSq = tempPushOut.x * tempPushOut.x + tempPushOut.y * tempPushOut.y;
			if (lenSq > maxLenSq)
			{
				maxLenSq = lenSq;
				maxPushOut = tempPushOut;
			}
		}
	}

	// 顔との判定（フェーズ２だけ）
	Vector2D facePush{ 0.0f, 0.0f };
	const BossPhase phase = GetPhase();
	if ((phase == BossPhase::Phase2 || phase == BossPhase::Phase3) &&
		m_face->IsCollidingWithCircle(center, radius, facePush))
	{
		isHit = true;
		const float lenSq = facePush.x * facePush.x + facePush.y * facePush.y;
		if (lenSq > maxLenSq)
		{
			maxLenSq = lenSq;
			maxPushOut = facePush;
		}
	}

	// ビームとの判定（当たったらダメージ。押し出しはしない）
	if (IsCollidingWithBeam(center, radius))
	{
		isHit = true;
		dealsDamage = true;
	}

	if (isHit) {
		pushOut = maxPushOut;
	}
	return isHit;
}



/// <summary>
/// プレイヤーの攻撃を受ける（当たった部位の個数を返す）
/// </summary>
/// <param name="center">円の中心</param>
/// <param name="radius">円の半径</param>
/// <param name="damage">ダメージ量</param>
/// <returns></returns>
int OctopusBoss::TakeDamageByCircle(const Vector2D& center, float radius, int damage, int attackId)
{
	int totalHitCount = 0;

	// チャージ中におでこに当たったら、チャージをキャンセルする
	if (m_attackPhase == AttackPhase::Charge
		&& m_face->IsHitForehead(center, radius))
	{
		ReduceHp(CANCEL_DAMAGE);
		CancelCharge();
		++totalHitCount;
	}


	for (auto& tentacle : GetBodyTentacles())
	{
		totalHitCount += tentacle->TakeDamageByCircle(center, radius, damage, attackId);
	}

	return totalHitCount;
}


/// <summary>
/// 部位が1つ壊れたときに呼ばれる
/// </summary>
void OctopusBoss::OnSegmentBroken()
{
	// 触手の部位が1つ壊れるたびにボスのHPを減らす
	ReduceHp(DAMAGE_PER_SEGMENT);
}

/// <summary>
/// HPが減ったときの処理
/// </summary>
void OctopusBoss::OnHpReduced()
{
	m_gameContext.m_resourceManager.PlaySe(sora::SeID::PartBreakOctopus, DX_PLAYTYPE_BACK);

}














#pragma region 内部実装
/// <summary>
/// フェードを進め、完全に消えた時点で向きを反転する
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdateTurnFade(float elapsedTime)
{
	constexpr float HALF_TIME = TURN_FADE_TIME / 2.0f;

	const float previousTimer = m_turnFadeTimer;
	m_turnFadeTimer = std::max(0.0f, m_turnFadeTimer - elapsedTime);

	// 折り返し地点を通過したフレームで、一度だけ反転する
	if (previousTimer > HALF_TIME && m_turnFadeTimer <= HALF_TIME)
	{
		m_isFacingRight = !m_isFacingRight;
		ApplyFacing();
	}
}

/// <summary>
/// 本体の不透明度を返す
/// </summary>
/// <returns>0（透明）〜 255（不透明）</returns>
int OctopusBoss::GetBodyAlpha() const
{
	if (m_turnFadeTimer <= 0.0f) return 255;

	constexpr float HALF_TIME = TURN_FADE_TIME / 2.0f;

	// 1 → 0 → 1 と変化する
	const float ratio = std::abs(m_turnFadeTimer - HALF_TIME) / HALF_TIME;
	return static_cast<int>(255 * ratio);
}

/// <summary>
/// フェーズ1の触手パターンを更新する
/// </summary>
/// <param name="context">パターンに渡すコンテキスト</param>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdateTentaclePattern(AttackContext& context, float elapsedTime)
{
	if (m_currentTentaclePattern == nullptr)
	{
		m_phase1Wait -= elapsedTime;
		if (m_phase1Wait <= 0.0f) {
			StartRandomPattern(context);
		}
		return;
	}

	m_currentTentaclePattern->Update(context, elapsedTime);
	if (m_currentTentaclePattern->IsFinished())
	{
		m_currentTentaclePattern->End(context);
		m_currentTentaclePattern = nullptr;
		m_phase1Wait = PHASE1_INTERVAL;
	}
}

/// <summary>
/// ビームの描画
/// </summary>
void OctopusBoss::RenderBeam() const
{
	// 発射中だけ描画する
	if (m_attackPhase != AttackPhase::Fire) return;

	const int handle = m_beamAnimator.GetCurrentHandle();
	if (handle == -1) return;

	const Vector2D from = m_face->GetForeheadPosition();
	const float angle = std::atan2(m_beamDirection.y, m_beamDirection.x);

	// 長さは射程に合わせ、太さは当たり判定に合わせる
	const float scaleX = BEAM_LENGTH / BEAM_FRAME_WIDTH;
	const float scaleY = static_cast<float>(BEAM_WIDTH) / BEAM_CORE_HEIGHT;

	// 画像の「左端の中央」を基準点にして、伸ばしながら回転する
	DrawRotaGraph3F(
		from.x, from.y,
		0.0f, BEAM_FRAME_HEIGHT / 2.0f,
		scaleX, scaleY,
		angle, handle, TRUE);
}

/// <summary>
/// チャージを中断して、ひるみ演出を始める
/// </summary>
void OctopusBoss::CancelCharge()
{
	m_cancelEffectTimer = CANCEL_EFFECT_TIME;
	BeginInterval();
}

/// <summary>
/// チャージのキャンセル演出の描画
/// </summary>
void OctopusBoss::RenderChargeCancelEffect() const
{
	if (m_cancelEffectTimer <= 0.0f) return;

	const float remain = m_cancelEffectTimer / CANCEL_EFFECT_TIME; // 残り時間の割合 (1 → 0)
	const float radius = CANCEL_RING_RADIUS * (1.0f - remain);     // 輪の半径を 0 から最大値へ広げる (0 → 最大)
	const Vector2D center = m_face->GetForeheadPosition();
	const unsigned int color = GetColor(255, 255, 200);

	// だんだん薄くする
	SetDrawBlendMode(DX_BLENDMODE_ADD, static_cast<int>(255 * remain));

	// 衝撃の輪を描画
	DrawCircleAA(center.x, center.y, radius, 32, color, FALSE, 6.0f);

	// 放射状の火花を描画
	for (int i = 0; i < CANCEL_SPARK_COUNT; ++i)
	{
		const float angle = DX_TWO_PI_F * i / CANCEL_SPARK_COUNT;
		const float cosA = std::cos(angle);
		const float sinA = std::sin(angle);

		DrawLineAA(
			center.x + cosA * radius, center.y + sinA * radius,
			center.x + cosA * radius * 1.4f, center.y + sinA * radius * 1.4f,
			color, 4.0f);
	}

	// ブレンドモードを元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

/// <summary>
/// チャージ演出をおでこの位置に描画する
/// </summary>
void OctopusBoss::RenderChargeEffect() const
{
	// チャージ中だけ描画する
	if (m_attackPhase != AttackPhase::Charge) return;

	const int handle = m_chargeEffectAnimator.GetCurrentHandle();
	if (handle == -1) return;

	const Vector2D center = m_face->GetForeheadPosition();
	DrawRotaGraph(
		static_cast<int>(center.x),
		static_cast<int>(center.y),
		CHARGE_EFFECT_SCALE, 0.0, handle, TRUE);
}

/// <summary>
	/// 円がビームに当たっているか
/// </summary>
/// <param name="center">円の中心</param>
/// <param name="radius">円の半径</param>
/// <returns>当たっていれば true</returns>
bool OctopusBoss::IsCollidingWithBeam(const Vector2D& center, float radius) const
{
	// 発射中だけ判定する
	if (m_attackPhase != AttackPhase::Fire) return false;

	// ビームの線分（始点 → 終点）
	const Vector2D from = m_face->GetForeheadPosition();
	const float ex = m_beamDirection.x * BEAM_LENGTH;
	const float ey = m_beamDirection.y * BEAM_LENGTH;

	// 始点から円の中心までのベクトル
	const float px = center.x - from.x;
	const float py = center.y - from.y;

	// 線分上で、円の中心に一番近い点の位置（0〜1）
	const float lenSq = ex * ex + ey * ey;
	const float t = std::clamp((px * ex + py * ey) / lenSq, 0.0f, 1.0f);

	// その点と円の中心の距離
	const float dx = px - ex * t;
	const float dy = py - ey * t;
	const float hit = radius + BEAM_WIDTH / 2.0f;

	return (dx * dx + dy * dy) <= hit * hit;
}

/// <summary>
/// ビーム発射時の初期化関数
/// </summary>
void OctopusBoss::BeginFire()
{
	m_attackPhase = AttackPhase::Fire;
	m_attackPhaseTimer = FIRE_TIME;

	// 発射した瞬間のプレイヤーの方向に、向きを固定する
	const Vector2D from = m_face->GetForeheadPosition();
	const float dx = GetTargetPosition().x - from.x;
	const float dy = GetTargetPosition().y - from.y;
	const float len = std::sqrt(dx * dx + dy * dy);

	if (len > 0.0f)
	{
		m_beamDirection = Vector2D{ dx / len, dy / len };
	}

	// ビームのアニメーション再生
	m_beamAnimator.Play(
		&m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::BeamEffect),
		BEAM_FRAME_TIME,
		true);
}

/// <summary>
/// ビームチャージ状態に入るときの初期化関数
/// </summary>
void OctopusBoss::BeginCharge()
{
	m_attackPhase = AttackPhase::Charge;
	m_attackPhaseTimer = CHARGE_TIME;

	// チャージエフェクトの、アニメーションフレームを取得
	const std::vector<int>& frames =
		m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::ChargeEffect);

	if (!frames.empty())
	{
		// チャージ時間内に全コマを1回再生するよう1コマあたりの時間を算出
		const float frameTime = CHARGE_TIME / static_cast<float>(frames.size());
		m_chargeEffectAnimator.Play(&frames, frameTime, false);
	}
}

/// <summary>
/// 攻撃が終わったあとのインターバル状態に入るときの初期化関数
/// </summary>
void OctopusBoss::BeginInterval()
{
	m_attackPhase = AttackPhase::Interval;
	m_attackPhaseTimer = INTERVAL_TIME;
}

/// <summary>
/// 今のフェーズで、当たり判定の対象になる触手を返す
/// </summary>
std::vector<Tentacle*> OctopusBoss::GetBodyTentacles() const
{
	std::vector<Tentacle*> result;
	const BossPhase phase = GetPhase();

	if (phase == BossPhase::Phase1)
	{
		result.push_back(m_slamTentacle.get());
		result.push_back(m_thrustTentacle.get());
		return result;
	}

	// Phase2 / Phase3 は通常触手が対象
	for (const auto& tentacle : m_tentacles)
	{
		result.push_back(tentacle.get());
	}

	// Phase3 は叩きつけ・突き触手も追加
	if (phase == BossPhase::Phase3)
	{
		result.push_back(m_slamTentacle.get());
		result.push_back(m_thrustTentacle.get());
	}

		return result;
}

/// <summary>
/// フェーズ１の更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdatePhase1(float elapsedTime)
{
	AttackContext context{ *m_slamTentacle, *m_thrustTentacle, GetTargetPosition() };
	UpdateTentaclePattern(context, elapsedTime);
}





/// <summary>
/// 攻撃パターンをランダムで、決めて開始する
/// </summary>
void OctopusBoss::StartRandomPattern(AttackContext& context)
{
	// 候補がなければ何もしない
	if (m_tentaclePatterns.empty()) return;

	// 0 〜 (候補数 - 1) の番号をランダムに選ぶ
	std::uniform_int_distribution<size_t> dist{ 0, m_tentaclePatterns.size() - 1 };
	const size_t index = dist(m_random);

	// 選んだ技を「実行中」にして、開始する
	m_currentTentaclePattern = m_tentaclePatterns[index].get();
	m_currentTentaclePattern->Begin(context);
}

/// <summary>
/// 今のフェーズを取得
/// </summary>
/// <returns>今のフェーズ</returns>
BossPhase OctopusBoss::GetPhase() const
{
	const int hp = GetHp();
	if (hp <= MAX_HP / 3)      return BossPhase::Phase3;
	if (hp <= EXTRA_ACTION_HP) return BossPhase::Phase2;
	return BossPhase::Phase1;
}



/// <summary>
/// 行動フェーズのタイマー更新と切り替え
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdateAttackPhase(float elapsedTime)
{
	m_attackPhaseTimer -= elapsedTime;

	// 時間が来るまでは何もしない
	if (m_attackPhaseTimer > 0.0f) return;

	// 時間が来たら、フェーズを切り替える
	switch (m_attackPhase)
	{
		case AttackPhase::Attack:   EndAttack();     break;
		case AttackPhase::Charge:   BeginFire();     break;
		case AttackPhase::Fire:     BeginInterval(); break;
		case AttackPhase::Interval: BeginAttack();   break;
	}
}





/// <summary>
/// 攻撃フェーズを始める
/// </summary>
void OctopusBoss::BeginAttack()
{
	m_attackPhase = AttackPhase::Attack;
	m_attackPhaseTimer = ATTACK_TIME;

	SetAllAttacking(true);
	m_face->SetAttacking(true);   // 顔も攻撃状態（画像とダメージ判定が変わる）
}





/// <summary>
/// 攻撃フェーズを終えて、Interval に入る
/// </summary>
void OctopusBoss::EndAttack()
{
	SetAllAttacking(false);
	m_face->SetAttacking(false);

	BeginCharge();
}





/// <summary>
/// 攻撃中か？
/// </summary>
/// <returns>攻撃中か</returns>
bool OctopusBoss::IsAttacking() const
{
	return m_attackPhase == AttackPhase::Attack;
}





/// <summary>
/// すべての通常触手の攻撃状態を一括で切り替える
/// </summary>
/// <param name="isAttacking">攻撃状態にする場合は true、解除する場合は false</param>
void OctopusBoss::SetAllAttacking(bool isAttacking)
{
	// 顔に付いた通常触手（m_tentacles）にのみ攻撃状態を反映する
	for (auto& tentacle : m_tentacles)
	{
		if (tentacle != nullptr)
		{
			tentacle->SetAttacking(isAttacking);
		}
	}
}





/// <summary>
/// 今の向きに合わせて、通常触手の根元の角度と波の向きと 顔の反転状態を 反映させる
/// </summary>
void OctopusBoss::ApplyFacing()
{
	// 根元の角度は下向き
	constexpr float ROOT_ANGLE_DOWN = DX_PI_F / 2.0f;

	// 波の向き
	const float waveSign = m_isFacingRight ? -1.0f : 1.0f;    // 条件式 ? 真のときの値 : 偽のときの値

	// セット
	for (auto& tentacle : m_tentacles)
	{
		tentacle->SetRootAngle(ROOT_ANGLE_DOWN);
		tentacle->SetWaveSign(waveSign);
	}
	m_face->SetFacingRight(m_isFacingRight);
}





/// <summary>
/// ボス基準位置を顔および全触手の付け根基準位置に反映する
/// </summary>
void OctopusBoss::ApplyPosition()
{
	// 顔の位置を、ボス全体の基準座標に合わせる
	// ひるみ中は顔だけを左右に震わせる（時間とともに弱くなる）
	const float ratio = m_cancelEffectTimer / CANCEL_EFFECT_TIME;
	const float shakeX = std::sin(m_cancelEffectTimer * CANCEL_SHAKE_SPEED) * CANCEL_SHAKE_WIDTH * ratio;
	m_face->SetHomeCenter(m_position + Vector2D{ shakeX, 0.0f });

	// 各触手の付け根基準位置に、あらかじめ保持しておいた相対位置を加算して反映
	for (size_t i = 0; i < m_tentacles.size(); ++i)
	{
		m_tentacles[i]->SetHomeRoot(m_position + m_rootLocal[i]);
	}
}





/// <summary>
/// プレイヤーが反対にいるかを確認し、時間が経てば向きを切り替える
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdateFacing(float elapsedTime)
{
	// フェード中は、フェードを進めるだけにする
	if (m_turnFadeTimer > 0.0f)
	{
		UpdateTurnFade(elapsedTime);
		return;
	}

	const float dx = GetTargetPosition().x - m_position.x;
	// 真上・真下付近では判定しない
	if (std::abs(dx) < TURN_DEAD_ZONE)
	{
		m_turnTimer = 0.0f;
		return;
	}

	const bool playerIsRight = (dx > 0.0f);

	// 向いている側にいるなら、待ち時間はリセット
	if (playerIsRight == m_isFacingRight)
	{
		m_turnTimer = 0.0f;
		return;
	}

	// 逆側にいる間だけ待ち時間を進める
	m_turnTimer += elapsedTime;
	if (m_turnTimer >= TURN_DELAY)
	{
		m_turnTimer = 0.0f;
		m_turnFadeTimer = TURN_FADE_TIME;
	}
}





/// <summary>
/// 攻撃状態中のボス移動を更新する
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void OctopusBoss::UpdateMovement(float elapsedTime)
{
	// チャージ中と、発射中は止まる
	if (m_attackPhase == AttackPhase::Charge
		|| m_attackPhase == AttackPhase::Fire) return;

	// 攻撃状態じゃなければ
	if (!IsAttacking()) {
		// Playerから離れる
		MoveAwayFromPlayer(elapsedTime);

		// 早期リターン
		return;
	}

	const Vector2D targetPos = GetTargetPosition();
	const float dx = targetPos.x - m_position.x;
	const float dy = targetPos.y - m_position.y;
	const float dist = std::sqrt(dx * dx + dy * dy);// ボスから、プレイヤーまでの距離

	// 距離が近すぎる場合は移動しない
	if (dist <= STOP_DISTANCE) return;

	// 今のフレームの最大移動量と、停止距離手前までの残り距離のうち 小さい方を採用する	
	const float step = std::min((MOVE_SPEED * elapsedTime), (dist - STOP_DISTANCE));

	// 移動する前に、今回の上限を決める
	// 登場中：今の位置より上に戻らない／到着後：戦闘ラインより上に行かない
	const float minY = std::min(m_position.y, BATTLE_MIN_Y);

	// ターゲット方向へ移動する
	m_position.x += (dx / dist) * step;
	m_position.y += (dy / dist) * step;

	// ボス基準位置を、想定範囲外に出ないように制限する
	m_position.x = std::clamp(m_position.x, MIN_X, MAX_X);
	m_position.y = std::clamp(m_position.y, minY, MAX_Y);
}





/// <summary>
/// 攻撃状態じゃない時の移動
/// </summary>
void OctopusBoss::MoveAwayFromPlayer(float elapsedTime)
{
	// X方向の位置の差
	const float dx = GetTargetPosition().x - m_position.x;

	// 真上・真下付近では、向きが定まらず震えるので動かさない
	if (std::abs(dx) < TURN_DEAD_ZONE) return;

	// プレイヤーと逆方向（左: -1.0f / 右: +1.0f）の単位方向を求める
	const float direction = (dx > 0.0f) ? -1.0f : 1.0f;

	m_position.x += direction * RETREAT_SPEED * elapsedTime;
	m_position.x = std::clamp(m_position.x, MIN_X, MAX_X);
}







#pragma endregion