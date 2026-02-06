#include "SceneResult.h"
#include "Actor.h"
#include "Input.h"
#include "UiScore.h"
#include "Screen.h"
#include "SceneTitle.h"
#include "ResultCharacter.h"
#include "Time.h"

// 初期化
void SceneResult::Initialize()
{
	m_rootNode = new Node();

	// 背景
	m_rootNode->AddChild(new Actor(
		"Background",
		"bg_result.png",
		Screen::Center
	));

	// リザルト
	m_rootNode->AddChild(new Actor(
		"Result",
		"result.png",
		Screen::TopCenter + Vector2(0, 70)
	));

	// ユニティちゃん
	m_rootNode->AddChild(new ResultCharacter());

	// スコア
	UiScore* score = new UiScore();
	m_rootNode->AddChild(score);
	score->AddScore(m_score);
	score->SetPosition(Screen::Center);
}

// 終了処理
void SceneResult::Finalize()
{
	m_rootNode->TreeRelease();
	delete m_rootNode;
	m_rootNode = nullptr;
}

// 更新
SceneBase* SceneResult::Update()
{
	if (m_waitTransitionTime > 0)
	{
		m_waitTransitionTime -= Time::GetInstance()->GetDeltaTime();
	}

	// いずれかのキーが押されたらタイトル画面に遷移
	if (m_waitTransitionTime <= 0 && Input::GetInstance()->IsAnyKeyDown())
	{
		return new SceneTitle();
	}

	// ノードの更新
	m_rootNode->TreeUpdate();

	return this;
}

// 描画
void SceneResult::Draw()
{
	// ノードの描画
	m_rootNode->TreeDraw();
}
