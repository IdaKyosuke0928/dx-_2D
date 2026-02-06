#pragma once
#include "Actor.h"
#include "Vector2.h"

class UiScore;
class StageScroll;

// プレイヤー
class Player : public Actor
{
private:
	static constexpr Vector2 GridSize = Vector2(48, 48);	// アニメーションのサイズ
	static constexpr Vector2 SpawnOffset = Vector2(0, -65);	// 初期位置のオフセット
	static constexpr float Speed = 1.5f;	// 移動速度
	static constexpr int ApparentWidth = 20;	// 見た目の幅
	static constexpr Vector2 HitBoxSize = Vector2(20, 40);	// 衝突判定の幅・高さ
	static constexpr Vector2 HitBoxOffset = Vector2(0, 15);	// 衝突判定のオフセット
	static constexpr float BulletCooldown = 0.3f;	// 弾を撃つ間隔
	static constexpr Vector2 BulletOffset = Vector2(1, -15);	// 弾の生成位置オフセット
	static constexpr float InvincibleTime = 1.5f;	// 無敵時間

	static constexpr float EnhanceSpeedAdd = 0.3f;	// 移動速度強化時の加算値
	static constexpr float EnhanceBulletCooldownMult = 0.96f;	// 弾発射間隔強化時の乗算値

	enum class Anime
	{
		Idle,
		Run,
		Attack,
		GetHit,

		Length,
	};

	const char* AnimeName[static_cast<int>(Anime::Length)] =
	{
		"Idle",
		"Run",
		"Attack",
		"GetHit",
	};

	const Animation AnimeData[static_cast<int>(Anime::Length)] =
	{
		Animation("player_idle_combat.png", 4, 5),
		Animation("player_run.png", 8, 10),
		Animation("player_attack.png", 8, 9, false),
		Animation("player_hit.png", 2, 1, false),
	};

	float m_enhanceSpeed;
	float m_enhanceBulletCooldown;

	int m_health;	// 体力
	float m_invincibleTime;	// 残りの無敵時間
	float m_bulletCooldown;	// 次の弾が撃てるまでの時間

	UiScore* const m_uiScore;
	StageScroll* m_stageNode;

	int m_seDamage;
	int m_seGameover;
	Anime m_anime;
	bool m_isCol;

protected:
	virtual void Load() override;	// リソースの読み込み
	virtual void Release() override;// リソースの破棄
	virtual void Update() override;	// 更新
	virtual void Draw() override;	// 描画

public:
	static constexpr int MaxHealth = 3;	// 体力の最大値

	// 強化
	enum class EnhanceType
	{
		RunSpeed,		// 移動速度
		BulletCooldown,	// 弾発射間隔
		Heal,			// 回復
	};

	Player(UiScore* uiScore, StageScroll* stageNode);	// コンストラクタ

	virtual void OnCollision(const Actor* other) override;	// 衝突イベント
	void Damage(int damage);	// ダメージを受ける

	// 体力を取得
	int GetHealth() const
	{
		return m_health;
	}

	// 死亡判定
	bool IsDeath() const
	{
		return m_health <= 0;
	}

	// 強化
	void Enhance(EnhanceType enhanceType);

	bool IsCol()
	{
		return m_isCol; 
	}
};
