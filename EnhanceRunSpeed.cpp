#include "EnhanceRunSpeed.h"
#include "UiScore.h"

// コンストラクタ
EnhanceRunSpeed::EnhanceRunSpeed(Player* const playerNode, UiScore* const scoreNode) :
	Enhance(
		Player::EnhanceType::RunSpeed,
		ScoreCost,
		Position,
		"icon_run_speed.png",
		playerNode,
		scoreNode
	)
{
}

// ボタンが有効かどうかをチェック
bool EnhanceRunSpeed::CheckCondition()
{
	return m_scoreNode->GetScore() >= ScoreCost;
}
