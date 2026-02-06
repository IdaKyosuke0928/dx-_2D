#include "EnhanceHeal.h"
#include "UiScore.h"

// コンストラクタ
EnhanceHeal::EnhanceHeal(Player* const playerNode, UiScore* const scoreNode) :
	Enhance(
		Player::EnhanceType::Heal,
		ScoreCost,
		Position,
		"icon_heal.png",
		playerNode,
		scoreNode
	)
{
}

// ボタンが有効かどうかをチェック
bool EnhanceHeal::CheckCondition()
{
	return m_scoreNode->GetScore() >= ScoreCost
		&& m_playerNode->GetHealth() < Player::MaxHealth;
}
