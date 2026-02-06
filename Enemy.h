#pragma once
#include "Actor.h"

// 敵クラス
class Enemy : public Actor
{
private:
	static constexpr float Gravity = 0.03f;	// 重力
	static constexpr Vector2 GridSize = Vector2(32, 32);	// アニメ1コマのサイズ
	static constexpr int GridNum = 2;	// アニメコマ数
	static constexpr int HitCircleRadius = 10;
	static constexpr Vector2 HitCircleOffset = Vector2(0, 3);

	static constexpr int MinHealth = 3;		// 最低体力
	static constexpr int MaxHealth = 10;	// 最大体力
	static constexpr float MinScale = 1;
	static constexpr float MaxScale = 3;

	static constexpr int SpeedRange = 30;	// 速度の幅

	// フェーズ
	enum class Phase
	{
		Spawn,	// 出現中
		Run,	// 通常時
	};

	Phase m_phase;		// フェーズ
	int m_health;		// 体力
	Vector2 m_velocity;	// 移動量
	bool m_passWall;	// 出現時の壁抜け中かどうか

	int m_score;		// 倒された時に落とすスコア量

	int m_se;

	void ChangeScale();	// 体力に応じた拡縮

protected:
	virtual void Update() override;	// 更新

public:
	Enemy(int seExplosion);

	virtual void OnCollision(const Actor* other) override;	// 衝突イベント
};
