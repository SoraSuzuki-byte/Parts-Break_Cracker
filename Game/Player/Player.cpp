/**
 * @file   Player.cpp
 *
 * @brief  プレイヤーに関するソースファイル
 *
 * @author 鈴木蒼良
 *
 * @date   2026年10月12日
 */

// ヘッダファイルの読み込み ===================================================
#include "Player.h"
#include <algorithm>

#include "Game/Common/GameContext.h"
#include "Game/Screen.h"
#include "PlayerConstants.h"
#include "Game/GameConstants.h"
#include "Library/MyLib/MyLibCircleCollision.h"



/// <summary>
/// コンストラクタ
/// </summary>
Player::Player(GameContext& gameContext)
	: m_gameContext(gameContext)
{
}



/// <summary>
/// デストラクタ
/// </summary>
Player::~Player()
{
}



/// <summary>
/// 初期化
/// </summary>
void Player::Initialize()
{
	m_x = 100.0f + PlayerConstants::HALF_WIDTH;
	m_y = GameConstants::GROUND_Y;
	m_hp = PlayerConstants::MAX_HP;

	// 最初は IdleState
	ChangeState(&m_idle);

	m_beamBall.Deactivate();
	m_beamBall.SetAnimations(
		m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::BeamBallLaunch),
		m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::BeamBallLoop),
		m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::BeamBallHit)
	);
	m_beamBall.SetResourceManager(&m_gameContext.m_resourceManager);

}





/**
 * @brief 更新処理
 *
 * @param[in] elapsedTime 前フレームからの前フレームからの経過時間（秒）
 * @param[in] keyCondition 現在のキー情報（押している間）
 * @param[in] keyTrigger   押された瞬間のキー情報
 *
 * @return なし
 */
void Player::Update(float elapsedTime, int keyCondition, int keyTrigger)
{
	m_keyCondition = keyCondition;
	m_keyTrigger = keyTrigger;


	// std::max()は、大きい方の値を返す
	
	// 攻撃のクールダウン
	if (m_attackCooldown > 0.0f) {
		m_attackCooldown = std::max(0.0f, m_attackCooldown - elapsedTime);
	}

	// 無敵時間のクールダウン
	if (m_invincibleTimer > 0.0f) {
		m_invincibleTimer = std::max(0.0f, m_invincibleTimer - elapsedTime);
	}


	// 現在の状態に処理を任せ、遷移先があれば切り替える
	PlayerState* nextState = m_state->Update(*this, elapsedTime);
	if (nextState)
	{
		ChangeState(nextState);
	}


	// アニメーションを更新
	m_animator.Update(elapsedTime);
	m_attackEffectAnimator.Update(elapsedTime);

	// ビームボールの移動
	m_beamBall.Update(elapsedTime);

	// 重力の更新
	if (!IsGrounded())
	{
		// 重力の適応
		ApplyGravity(elapsedTime);
	}

	// 位置の更新
	m_prevY = m_y;
	UpdatePosition(elapsedTime);

	// 着地補正の処理
	if ((GetY() >= GameConstants::GROUND_Y)
		&& (IsFalling()))
	{
		m_y = GameConstants::GROUND_Y;
		SetVelocityY(0.0f);
	}

	// 次のフレームの当たり判定に備えてリセット（触手に乗り続けていれば、この直後の Game::Update で再び true になる）
	m_isOnPlatform = false;
}




/// <summary>
/// 描画
/// </summary>
void Player::Render() const
{
	// 本体の描画（被弾演出・点滅もこの中）
	RenderBody();

	// 状態固有の描画（攻撃のエフェクトなど）
	m_state->RenderEffect(*this);
	m_beamBall.Render();

	// デバッグ描画
	if (m_gameContext.m_isDebugDraw)
	{
		// 当たり判定の円（確認用。輪郭だけ）
		const Vector2D bodyCenter = GetBodyCenter();
		DrawCircle(static_cast<int>(bodyCenter.x),
			static_cast<int>(bodyCenter.y),
			static_cast<int>(GetBodyRadius()),
			GetColor(255, 255, 255),
			FALSE);

		DrawString(10, 10, L"State:", GetColor(255, 255, 255));
		DrawString(70, 10, m_state->GetName(), GetColor(255, 255, 255));
		DrawFormatString(10, 50, GetColor(255, 255, 255), L"VelX: %.1f", m_velocityX);
		DrawFormatString(10, 100, GetColor(255, 255, 255), L"VelY: %.1f", m_velocityY);
		DrawFormatString(10, 150, GetColor(255, 255, 255), L"HP: %d", m_hp);
	}
}

/// <summary>
/// 終了処理
/// </summary>
void Player::Finalize()
{
	m_beamBall.Deactivate();
}





/// <summary>
/// Stateの変更
/// </summary>
/// <param name="nextState">次のState</param>
void Player::ChangeState(PlayerState* nextState)
{
	if (m_state) // nullptrじゃなければ
	{
		m_state->Exit(*this);		// ①終了処理を呼ぶ
	}

	m_state = nextState;			// ②ポインタの代入

	m_state->Enter(*this);			// ③新しいStateの開始処理を呼ぶ


	m_animator.Play(
		&m_gameContext.m_resourceManager.GetAnimationHandles(m_state->GetAnimationID()),
		0.1f);
}



/// <summary>
/// X方向に移動する（画面外に出ないよう制限にもする）
/// </summary>
/// <param name="dx">移動量</param>
void Player::MoveX(float dx)
{
	m_x += dx;
	ClampToScreen(); // 画面から出ないにする
}


/// <summary>
/// 画面外に出ないように位置を制限する
/// </summary>
void Player::ClampToScreen()
{
	const float minX = PlayerConstants::HALF_WIDTH;
	const float maxX = static_cast<float>(Screen::WIDTH) - PlayerConstants::HALF_WIDTH;
	// minX ～ maxX の範囲に自動で収める
	m_x = std::clamp(m_x, minX, maxX);

	// 地面の制限
	if (m_y > GameConstants::GROUND_Y) {
		m_y = GameConstants::GROUND_Y;
	}
}



/// <summary>
/// ダメージを受ける
/// </summary>
/// <param name="damage">受けるダメージの量</param>
void Player::TakeDamage(int damage)
{
	// 無敵中は受けない
	if (m_invincibleTimer > 0.0f) return;

	m_hp -= damage;
	if (m_hp < 0) m_hp = 0;
	m_invincibleTimer = PlayerConstants::INVINCIBLE_TIME;
}


/// <summary>
/// 位置の押し戻し（障害物や 敵との重なりを解消するため）
/// </summary>
/// <param name="pushOut">押し戻すベクトル</param>
void Player::ApplyPushOut(const Vector2D& pushOut)
{
	m_x += pushOut.x;
	m_y += pushOut.y;

	// 上向きに押し戻された（足場の上に乗った）
	if (pushOut.y < 0.0f)
	{
		m_isOnPlatform = true;

		// 落下速度を0に
		if (m_velocityY > 0.0f)
		{
			m_velocityY = 0.0f;
		}
	}
	else if (pushOut.y > 0.0f && m_velocityY < 0.0f)
	{
		m_velocityY = 0.0f;
	}

	ClampToScreen(); // 画面から出ないようにする
}


/// <summary>
/// 攻撃のエフェクトの再生を始める
/// </summary>
void Player::StartAttackEffect()
{
	m_attackEffectAnimator.Play(
		&m_gameContext.m_resourceManager.GetAnimationHandles(sora::AnimationID::SlimeAttackEffect),
		0.05f,
		false);   // 1回だけ再生のためfalse
}


/// <summary>
/// 足場に着地する
/// </summary>
/// <param name="topY">足場の上面のY</param>
void Player::LandOn(float topY)
{
	m_y = topY;
	SetVelocityY(0.0f);
	m_isOnPlatform = true;
}


/// <summary>
/// すり抜け足場から下へ降りる状態にし、一時的に着地判定を無効化します。
/// </summary>
void Player::DropThrough()
{
	m_y += 1.0f; // 足場の中に入れて、着地判定から外す
	m_isOnPlatform = false;
}


/// <summary>
/// 左右入力（左:-1, なし:0, 右:1）
/// </summary>
/// <returns>X軸の移動量</returns>
int Player::GetMoveDirection() const
{
	int direction = 0;

	if (IsHeld(PAD_INPUT_RIGHT)) { direction += 1; }
	if (IsHeld(PAD_INPUT_LEFT)) { direction -= 1; }

	return direction;
}

/// <summary>
/// 画像を取得する関数
/// </summary>
/// <param name="id">画像ID</param>
/// <returns>IDに合った画像</returns>
const std::vector<int>& Player::GetAnimationHandles(sora::AnimationID id) const
{
	return m_gameContext.m_resourceManager.GetAnimationHandles(id);
}

/// <summary>
/// チャージの位置をゲット
/// </summary>
/// <returns></returns>
Vector2D Player::GetChargePosition() const
{
	const float direction = m_facingRight ? 1.0f : -1.0f;

	Vector2D position = GetBodyCenter();
	position.x += direction * PlayerConstants::CHARGE_OFFSET_X;
	return position;
}

/// <summary>
/// 発射（ビームボールを）
/// </summary>
void Player::FireBeamBall()
{
	BeginAttack();  // 新しい攻撃IDを発行
	m_beamBall.Fire(GetChargePosition(), m_facingRight, GetAttackId());
}



/// <summary>
/// ボタンが押されているか
/// </summary>
/// <param name="button">押されたボタン</param>
/// <returns>押されたボタンを返す</returns>
bool Player::IsHeld(int button) const
{
	return (m_keyCondition & button) != 0;
}


/// <summary>
/// ボタンが押された"瞬間"か
/// </summary>
/// <param name="button">押されたボタン</param>
/// <returns>押されたボタンを返す</returns>
bool Player::IsPressed(int button) const
{
	return (m_keyTrigger & button) != 0;
}


/// <summary>
/// 攻撃できるかを返す
/// </summary>
/// <returns>攻撃可能か</returns>
bool Player::CanAttack() const
{
	return m_attackCooldown <= 0.0f;
}


/// <summary>
/// 攻撃中か
/// </summary>
/// <returns>攻撃中か</returns>
bool Player::IsAttacking() const
{
	return m_state == &m_attack;
}


/// <summary>
/// いま、攻撃の判定を出していいか
/// </summary>
/// <returns>攻撃判定を処理していいかどうか</returns>
bool Player::CanDealAttackDamage() const
{
	// 攻撃中 かつ、この攻撃がまだ当たっていない
	return IsAttacking();
}


/// <summary>
/// 攻撃の中心点を取得
/// </summary>
/// <returns>攻撃の中心点</returns>
Vector2D Player::GetAttackCenter() const
{
	// 向いている方向へ、体の中心から ずらす
	float direction = -1.0f;
	if (m_facingRight) {
		direction = 1.0f;
	}

	Vector2D center = GetBodyCenter();
	center.x += direction * PlayerConstants::ATTACK_REACH;

	return center;
}


/// <summary>
/// 攻撃の円の半径を取得
/// </summary>
/// <returns>攻撃の円の半径</returns>
float Player::GetAttackRadius() const
{
	return PlayerConstants::ATTACK_RADIUS;
}


/// <summary>
/// 攻撃のクールダウンタイムのセット
/// </summary>
void Player::StartAttackCooldown()
{
	m_attackCooldown = PlayerConstants::ATTACK_COOLDOWN;
}


/// <summary>
/// 攻撃を開始し、新しい攻撃IDを発行する
/// </summary>
void Player::BeginAttack()
{
	m_attackedId++;
}


/// <summary>
/// 今の攻撃の番号
/// </summary>
/// <returns>今の攻撃の番号</returns>
int Player::GetAttackId() const
{
	return m_attackedId;
}


/// <summary>
/// 体の中心の取得
/// </summary>
/// <returns>体の中心</returns>
Vector2D Player::GetBodyCenter() const
{
	// 円の底が足元に付くように、足元から半径ぶん上に置く
	return Vector2D{ m_x, m_y - PlayerConstants::BODY_RADIUS };
}


/// <summary>
/// 体の半径を取得
/// </summary>
/// <returns>体の半径</returns>
float Player::GetBodyRadius() const
{
	return PlayerConstants::BODY_RADIUS;
}


/// <summary>
/// 位置の更新
/// </summary>
/// <param name="elapsedTime">前フレームからの経過時間</param>
void Player::UpdatePosition(float elapsedTime)
{
	// X座標の更新
	MoveX(m_velocityX * elapsedTime);

	// Y座標の更新
	m_y += m_velocityY * elapsedTime;
}


/// <summary>
/// 重力の適応
/// </summary>
void Player::ApplyGravity(float elapsedTime)
{
	SetVelocityY(GetVelocityY() + PlayerConstants::GRAVITY * elapsedTime);
}


/// <summary>
/// 本体の描画（被弾演出・無敵中の点滅を含む）
/// </summary>
void Player::RenderBody() const
{
	const int handle = m_animator.GetCurrentHandle();
	if (handle == -1) return;

	const int x = static_cast<int>(m_x);
	const int y = static_cast<int>(m_y - PlayerConstants::SPRITE_HEIGHT / 2);

	const bool isInvincible = m_invincibleTimer > 0.0f;
	// 被弾してからの経過時間
	const float damagedTime = PlayerConstants::INVINCIBLE_TIME - m_invincibleTimer;

	// 被弾直後は専用の演出
	if (isInvincible && damagedTime < PlayerConstants::DAMAGE_EFFECT_TIME)
	{
		RenderDamagedBody(x, y, handle, damagedTime);
		return;
	}

	// その後の無敵時間は点滅
	const int blinkPhase = static_cast<int>(m_invincibleTimer / PlayerConstants::BLINK_INTERVAL);
	if (isInvincible && blinkPhase % 2 != 0)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, PlayerConstants::BLINK_ALPHA);
	}

	DrawRotaGraph(x, y, 1.0, 0.0, handle, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}


/// <summary>
/// 被弾直後の描画（色ズレ・赤色化・揺れ）
/// </summary>
void Player::RenderDamagedBody(int x, int y, int handle, float damagedTime) const
{
	// 一定間隔で左右に揺らす
	const int shakePhase = static_cast<int>(damagedTime / PlayerConstants::DAMAGE_SHAKE_INTERVAL);
	const int shakenX = x + ((shakePhase % 2 == 0) ? PlayerConstants::DAMAGE_SHAKE_WIDTH
		: -PlayerConstants::DAMAGE_SHAKE_WIDTH);

	// 色ズレ：左に赤、右に水色の残像を置く
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, PlayerConstants::DAMAGE_GHOST_ALPHA);
	SetDrawBright(255, 0, 0);
	DrawRotaGraph(shakenX - PlayerConstants::DAMAGE_COLOR_SHIFT, y, 1.0, 0.0, handle, TRUE);
	SetDrawBright(0, 255, 255);
	DrawRotaGraph(shakenX + PlayerConstants::DAMAGE_COLOR_SHIFT, y, 1.0, 0.0, handle, TRUE);

	// 本体は赤みがかった色で上に重ねる
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetDrawBright(255, 80, 80);
	DrawRotaGraph(shakenX, y, 1.0, 0.0, handle, TRUE);

	SetDrawBright(255, 255, 255);  // 必ず元に戻す
}



/// <summary>
/// 着地しているかどうか を返す
/// </summary>
/// <returns>着地しているか</returns>
bool Player::IsGrounded() const
{
	 return (GetY() >= GameConstants::GROUND_Y
			|| m_isOnPlatform);
}
