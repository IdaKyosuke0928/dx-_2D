#include "SceneGame.h"
#include "SceneResult.h"
#include "Screen.h"
#include "Input.h"
#include "Player.h"
#include "Node.h"
#include "Actor.h"
#include "HitBox.h"
#include "EnemyFactory.h"
#include "Gem.h"
#include "UiLife.h"
#include "UiScore.h"
#include "EnhanceRunSpeed.h"
#include "EnhanceBulletCooldown.h"
#include "EnhanceHeal.h"
#include "Time.h"
#include "Fade.h"
#include "ImageLoader.h"
#include"ColByImage.h"
#include "DxLib.h"

#include"StageScroll.h"
#include"UiSpeechBubble.h"

// 初期化
void SceneGame::Initialize()
{
	// 画像の事前読み込み
	for (auto image : ImagePreload)
	{
		ImageLoader::GetInstance()->Load(image);
	}

	// ルート
	m_rootNode = new Node();

	// アクターレイヤー
	Node* actorLayer = new Node();
	m_rootNode->AddChild(actorLayer);

	// UIレイヤー
	Node* uiLayer = new Node();
	m_rootNode->AddChild(uiLayer);

	// スコア
	m_uiScore = new UiScore();
	uiLayer->AddChild(m_uiScore);

	// ステージ
	m_stageScroll = new StageScroll();
	actorLayer->AddChild(m_stageScroll);


	// プレイヤー
	m_player = new Player(m_uiScore, m_stageScroll);
	actorLayer->AddChild(m_player);

	// 吹き出し
	uiLayer->AddChild(new UiSpeechBubble(m_player));

	// 敵
	//actorLayer->AddChild(new EnemyFactory());

	// 床/壁
	actorLayer->AddChild(new HitBox(
		"Ground",
		Screen::BottomCenter + Vector2(0, -30),
		Vector2(Screen::Width, 1)
	));
	actorLayer->AddChild(new HitBox(
		"Wall",
		Screen::CenterLeft,
		Vector2(1, Screen::Height)
	));
	actorLayer->AddChild(new HitBox(
		"Wall",
		Screen::CenterRight,
		Vector2(1, Screen::Height)
	));



	// 画像から壁を作成するテスト
	ColByImage::MakeCol("game_col.png", actorLayer);


	// ライフ表示
	uiLayer->AddChild(new UiLife(m_player));

	// 強化ボタン
	uiLayer->AddChild(new EnhanceRunSpeed(m_player, m_uiScore));
	uiLayer->AddChild(new EnhanceBulletCooldown(m_player, m_uiScore));
	uiLayer->AddChild(new EnhanceHeal(m_player, m_uiScore));


	// BGM
	m_bgm = LoadSoundMem("Resource/sound/bgm_game.wav");
	ChangeVolumeSoundMem(100, m_bgm);
	PlaySoundMem(m_bgm, DX_PLAYTYPE_LOOP);
}

// 終了
void SceneGame::Finalize()
{
	// 事前読み込みした画像の破棄
	for (auto image : ImagePreload)
	{
		ImageLoader::GetInstance()->Delete(image);
	}

	// ノードの削除
	m_rootNode->TreeRelease();
	delete m_rootNode;
	m_rootNode = nullptr;

	// BGM
	DeleteSoundMem(m_bgm);
}

// 更新
SceneBase* SceneGame::Update()
{
#ifdef _DEBUG
	// デバッグ機能：スコアアイテム生成
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F1))
	{
		m_rootNode->AddChild(new Gem(Screen::TopCenter, 10));
	}

	// プレイヤーキル
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F2))
	{
		m_player->Damage(Player::MaxHealth);
	}

	// 強化
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F5))
	{
		m_player->Enhance(Player::EnhanceType::RunSpeed);
	}
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F6))
	{
		m_player->Enhance(Player::EnhanceType::BulletCooldown);
	}
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F7))
	{
		m_player->Enhance(Player::EnhanceType::Heal);
	}

	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F9))
	{
		Fade::GetInstance()->StartFadeOut();
	}
	if (Input::GetInstance()->IsKeyDown(KEY_INPUT_F10))
	{
		Fade::GetInstance()->StartFadeIn(0.1f, Fade::Color::White);
	}
#endif

	// プレイヤーが行動不能になったらリザルト画面へ遷移
	if (m_player->GetHealth() <= 0)
	{
		m_resultTransitionTime -= Time::GetInstance()->GetDeltaTime();
		if (m_resultTransitionTime <= 0)
		{
			return new SceneResult(m_uiScore->GetScore());
		}
	}

	// ノードの更新
	m_rootNode->TreeUpdate();

	return this;
}

// 描画
void SceneGame::Draw()
{
	// ノードの描画
	m_rootNode->TreeDraw();
}
