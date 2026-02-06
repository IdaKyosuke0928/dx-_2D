#pragma once
#include "Enhance.h"

class EnhanceRunSpeed : public Enhance
{
private:
	static constexpr Vector2 Position = Vector2(240, 45);
	static constexpr int ScoreCost = 10;

protected:
	// ボタンが有効かどうかをチェック
	virtual bool CheckCondition() override;

public:
	// コンストラクタ
	EnhanceRunSpeed(Player* const playerNode, UiScore* const scoreNode);
};
