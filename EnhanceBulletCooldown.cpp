#include "EnhanceBulletCooldown.h"
#include "UiScore.h"

// コンストラクタ
EnhanceBulletCooldown::EnhanceBulletCooldown(Player* const playerNode, UiScore* const scoreNode) :
	Enhance(
		Player::EnhanceType::BulletCooldown,
		ScoreCost,
		Position,
		"icon_bullet_cooldown.png",
		playerNode,
		scoreNode
	)
{
}

// ボタンが有効かどうかをチェック
bool EnhanceBulletCooldown::CheckCondition()
{
	return m_scoreNode->GetScore() >= ScoreCost;
}
