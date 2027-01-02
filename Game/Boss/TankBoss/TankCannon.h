/**
 * @file   TankCannon.h
 *
 * @brief Tankの主砲クラス
 *
 * @author 鈴木蒼良
 *
 * @date   2027年1月1日
 */

#pragma once
#include <optional>

class TankCannon
{
public:
	void Reset();
	void Update(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool canTurn);
	void Render(const Vector2D& tankPosition, bool isBroken) const;
	bool IsShellHit(const Vector2D& center, float radius) const;
	void SetImages(int normalHandle, int brokenHandle)
	{
		m_handle = normalHandle;
		m_brokenHandle = brokenHandle;
	}
private:
	/// <summary>
	/// 主砲を回す
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	/// <param name="tankPosition">Tankの位置</param>
	/// <param name="targetPosition">ターゲットの位置</param>
	/// <param name="isTurningAround">旋回中か</param>
	void Turn(float elapsedTime, const Vector2D& tankPosition, const Vector2D& targetPosition, bool& isTurningAround);

	/// <summary>
	/// 撃つ
	/// </summary>
	/// <param name="tankPosition">Tankの位置</param>
	void Fire(const Vector2D& tankPosition);

	/// <summary>
	/// 弾丸を更新
	/// </summary>
	/// <param name="elapsedTime">前フレームからの経過時間</param>
	void UpdateShell(float elapsedTime);




	// 弾1発分の
	struct Shell
	{
		Vector2D position;
		Vector2D velocity;
	};
	std::optional<Shell> m_shell;  // 空なら弾はない

	enum class State { Aim, Warn, Rest };  // 発射は一瞬なので状態にしない
	State m_state{ State::Aim };
	float m_timer{ 0.0f };
	int m_handle{ -1 };     // 通常の画像（未設定時は -1）
	int m_brokenHandle{ -1 }; // 破壊後の画像
	float m_angleDegree{ 0.0f }; // 左向きが0度
};