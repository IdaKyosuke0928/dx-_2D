#pragma once
#include "Actor.h"

class Gem : public Actor
{
private:
	static constexpr float Gravity = 0.1f;
	static constexpr Vector2 Size = Vector2(20, 20);
	static constexpr float AliveTime = 4.0f;	// 地面に着いてから消えるまでの時間
	static constexpr float BlinkTime = 1.0f;	// 消えるまでの時間がBlinkTimeを下回ったら点滅

	bool m_fallFlg;		// 落下中
	Vector2 m_velocity;	// 移動速度
	int m_score;		// 加点数
	float m_elapsedTime;// 経過時間

protected:
	virtual void Update() override;
	virtual void Draw() override;

public:
	// コンストラクタ
	Gem(const Vector2& position, int score);

	// 衝突イベント
	virtual void OnCollision(const Actor* other);

	// スコア取得
	int GetScore() const
	{
		return m_score;
	}
};
