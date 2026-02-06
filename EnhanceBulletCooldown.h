#pragma once
#include "Enhance.h"

class EnhanceBulletCooldown : public Enhance
{
private:
	static constexpr Vector2 Position = Vector2(310, 45);
	static constexpr int ScoreCost = 10;

protected:
	// ボタンが有効かどうかをチェック
	virtual bool CheckCondition() override;

public:
	// コンストラクタ
	EnhanceBulletCooldown(Player* const playerNode, UiScore* const scoreNode);
};
