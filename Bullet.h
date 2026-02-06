#pragma once
#include "Actor.h"
#include "Vector2.h"

// プレイヤーが撃つ弾
class Bullet : public Actor
{
private:
	static constexpr float Speed = -5.0f;	// 移動速度
	static constexpr int HitCircleRadius = 7;

	int m_se;

protected:
	virtual void Load() override;	// リソースの読み込み
	virtual void Release() override;// リソースの破棄
	virtual void Update() override;	// 更新

public:
	Bullet(const Vector2& position);	// コンストラクタ

	virtual void OnCollision(const Actor* other) override;	// 衝突イベント
};
