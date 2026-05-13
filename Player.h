#pragma once

// タックル残像用
struct AfterImage {
	float x;
	float y;
	float angle;
	int alpha;   // 透明度
	bool active;
};

// 砂埃パーティクル
struct DustParticle {
	float x, y;
	float vx, vy;
	float radius;
	int alpha;
	bool active;
};

class Player
{
private:

	static const int MAX_DUST = 50;

	float m_x;
	float m_y;
	float m_size;
	float m_speed;
	float m_angle;

	int m_hp;
	int m_score;

	bool m_isTackling;				   // タックル中かどうか
	int m_tackleTimer;			       // タックル中のフレーム数カウント
	int m_tackleDuration;			   // タックル持続時間
	float m_tackleSpeed;			   // 現在のタックル速度
	float m_initialTackleSpeed;		   // タックル開始時の初速
	float m_friction;				   // 摩擦係数
	int m_tackleFrame;
	int m_tackleAnimTimer;
	int m_tackleAnimInterval;
	int m_tackleCooldownTimer;		   // クールタイム経過時間
	const int m_tackleCooldown = 30;   // クールタイム

	bool m_cutinNow;

	// ダメージエフェクト
	bool m_isDamaged{};
	int m_damageEffectTimer{};

	// 必殺技
	int m_specialGauge{};			 // 必殺技ゲージ
	bool m_canUseSpecial;			 // 必殺技が使えるかどうか
	bool m_usedSpecialEffect{};		 // 演出が一度きりになるように
	bool m_UsingSpecial{};			 // 必殺技中か？

	int m_spBlinkTimer;				 // 点滅用タイマー
	int m_spBlinkInterval;			 // 何フレームごとに切り替えるか

	int m_seDamage{};
	int m_seTackle{};

	int m_ghPlayer[9];				 // プレイヤー画像
	int m_ghSPBar{};

	int m_currentFrame;              // 現在のフレーム番号
	int m_animationTimer;            // アニメーション切り替え用タイマー
	int m_animationInterval;         // アニメーション速度

	// 残像関連
	static const int AFTERIMAGE_MAX = 10;   // 残像の数
	AfterImage m_afterImages[AFTERIMAGE_MAX];
	int m_afterImageTimer;                  // 残像更新用タイマー
	int m_afterImageInterval;               // 何フレームごとに残像を生成するか

	// こけ関連
	bool m_isFalling;
	int m_fallAnimFrame;
	int m_fallAnimTimer;
	int m_fallAnimInterval;
	DustParticle m_dusts[MAX_DUST];


public:

	// コンストラクタ
	Player();

	// 初期化関数
	void Initialize(int hp);

	// 更新処理
	void Update(int key, int oldKey);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

	// 当たり判定ボックスを取得する関数
	RECT GetBoundingBox() const;

	// ダメージを受ける
	void TakeDamage(int amount);

	// HPを取得する
	int GetHP() const { return m_hp; }
	// HPをセットする
	void AddHP(int hp);

	// タックル中かどうかを取得する
	bool GetTackle() const { return m_isTackling; }

	// スコアを追加
	void AddScore(int amount);

	// スコアを取得
	int GetScore() const { return m_score; }

	// 必殺ゲージの加算
	void AddSpecialGauge(int amount);
	// 必殺のリセット
	void ResetSpecial();

	// ゲッター
	float GetX() const { return m_x; }
	float GetY() const { return m_y; }

	bool GetSpecial() const { return m_canUseSpecial; }

	void SetPosition(float x, float y);

	// プレイヤー画像取得関数
	int GetGraphHandle() const { return m_ghPlayer[0]; }

	// 必殺中かどうかの変更
	void SetUsingSpecial(bool flg);
	// 必殺中かどうかの取得
	bool GetUsingSpecial() const { return m_UsingSpecial; }

	void Fall();
	void SpawnDust(float x, float y); // 砂埃生成
	void UpdateDust();
	void RenderDust();

	void SetCutin(bool cutin);
};