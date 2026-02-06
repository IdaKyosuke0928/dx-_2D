#pragma once
#include "Enhance.h"

class EnhanceHeal : public Enhance
{
private:
	static constexpr Vector2 Position = Vector2(380, 45);
	static constexpr int ScoreCost = 100;

protected:
	// ボタンが有効かどうかをチェック
	virtual bool CheckCondition() override;

public:
	// コンストラクタ
	EnhanceHeal(Player* const playerNode, UiScore* const scoreNode);
};
