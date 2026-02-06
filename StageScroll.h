#pragma once
#include"Vector2.h"
#include"Actor.h"

// ステージのスクロールに関して管理する
class StageScroll : public Actor
{
private:
	static constexpr int Width = 2649;
	static constexpr int Height = 400;
	static constexpr float Speed = 3.0f;
	static constexpr Vector2 HomePos = Vector2(Width / 2, Height / 2 + 40);
	
	bool m_isLeft;		// 背景が左端に到達したかどうか
	bool m_isRight;		// 背景が右端に到達したかどうか

protected:
	virtual void Load() override;	// リソースの読み込み
	virtual void Release() override;// リソースの破棄
	virtual void Update() override;	// 更新
	virtual void Draw() override;	// 描画

public:
	StageScroll();

	// 背景の状態を取得
	bool IsLeft() { return m_isLeft; }
	bool IsRight() { return m_isRight; }

	// プレイヤーが画面の中心にいるとき、スクロールできるようにする
	void CanScroll()
	{
		m_isLeft = false;
		m_isRight = false;
	}
};