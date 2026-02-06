#include "Enhance.h"
#include "UiScore.h"
#include "DxLib.h"

// コンストラクタ
Enhance::Enhance(
	Player::EnhanceType enhanceType,
	int scoreCost,
	const Vector2& position,
	const char* textureName,
	Player* const playerNode,
	UiScore* const scoreNode
) :
	Actor("Enhance", textureName, position),
	m_enhanceType(enhanceType),
	m_scoreCost(scoreCost),
	m_button(Size, MOUSE_INPUT_LEFT, std::bind(&Enhance::OnClick, this)),
	m_playerNode(playerNode),
	m_scoreNode(scoreNode)
{
}

// ボタンが押された時に呼ばれるコールバック関数
void Enhance::OnClick()
{
	if (!CheckCondition()) return;

	// 強化に必要なスコアを消費
	m_scoreNode->UseScore(m_scoreCost);

	// 強化
	m_playerNode->Enhance(m_enhanceType);
}

// 更新
void Enhance::Update()
{
	// 本来の更新処理
	Actor::Update();

	// ボタン
	m_button.Update(m_transform.position);
}

// 描画
void Enhance::Draw()
{
	// 条件を満たしていない場合はボタンを暗化させる
	if (!CheckCondition())
	{
		// 以降、輝度を下げて描画する
		SetDrawBright(100, 100, 100);
	}

	// 本来の描画処理
	Actor::Draw();

	// 輝度の設定を元に戻す
	SetDrawBright(255, 255, 255);

#ifdef _DEBUG
	m_button.Draw(m_transform.position);
#endif
}
