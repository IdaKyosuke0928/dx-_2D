#pragma once
#include "SceneBase.h"
#include <list>

class Node;
class Player;
class UiScore;
class StageScroll;

// ゲームシーン
class SceneGame : public SceneBase
{
private:
	const std::list<const char*> ImagePreload =
	{
		"bullet.png",
		"bomb_loop.png",
		"diamond.png"
	};

	static constexpr float ResultTransitionTime = 2.0f;// プレイヤーが死んでからリザルト画面に遷移するまでの時間

	Node* m_rootNode;
	Player* m_player;	// プレイヤー
	UiScore* m_uiScore;
	StageScroll* m_stageScroll;

	float m_resultTransitionTime;
	int m_bgm;

public:
	// コンストラクタ
	SceneGame() :
		m_rootNode(nullptr),
		m_player(nullptr),
		m_uiScore(nullptr),
		m_stageScroll(nullptr),
		m_resultTransitionTime(ResultTransitionTime),
		m_bgm(0) {}

	virtual void Initialize() override;		// 初期化
	virtual void Finalize() override;		// 終了
	virtual SceneBase* Update() override;	// 更新
	virtual void Draw() override;			// 描画
};
