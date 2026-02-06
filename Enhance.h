#pragma once
#include "Actor.h"
#include "Player.h"
#include "Button.h"
#include "Vector2.h"

class UiScore;

// 強化ボタンの基底クラス
class Enhance : public Actor
{
private:
	static constexpr Vector2 Size = Vector2(50, 50);

protected:
	Player::EnhanceType m_enhanceType;	// 押された時に強化するもの
	int m_scoreCost;	// 強化に必要なスコア値
	Button m_button;	// ボタン機能

	Player* const m_playerNode;	// プレイヤーへのポインタ
	UiScore* const m_scoreNode;	// スコアへのポインタ

	// ボタンが押された時に呼ばれるコールバック関数
	void OnClick();

	// ボタンが有効かどうかをチェック（例:強化に必要なスコアを持っているか）
	virtual bool CheckCondition() = 0;

	virtual void Update() override;	// 更新
	virtual void Draw() override;	// 描画

public:
	// コンストラクタ
	Enhance(
		Player::EnhanceType enhanceType,
		int scoreCost,
		const Vector2& position,
		const char* textureName,
		Player* const playerNode,
		UiScore* const scoreNode
	);
};
