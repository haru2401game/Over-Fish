#pragma once
#include <cmath>
#include "Fish.h"
#include "RedFish.h"
#include "Boss.h"
#include "Trap.h"
#include "Slice.h"
#include "Player.h"
#include "EventManager.h"

enum class LevelFrameState
{
	Hidden,     // 表示なし
	Descending, // 降下中
	Waiting,    // 表示中（停止）
	Ascending   // 上昇中
};

enum class TutorialState
{
	Hidden,     // 表示なし
	Entering,   // 右から流入中
	Waiting,    // 中央で停止
	Exiting     // 左に流出中
};

// 魚のマネージャークラス
class FishManager
{
	// クラス定数の定義----------------------------
public:

	// 魚の出現間隔
	static constexpr int SPAWN_INTERVAL = 60;

	// データメンバの宣言--------------------------
private:

	int m_fishSpawnCounter = 0;         // フレームカウント
	int m_redFishSpawnCounter = 0;         // フレームカウント

	int m_level;                // 現在のレベル
	int m_levelEnemyNum[3];	// レベルごとの敵の数
	int m_enemyDefeatedNum[3];  // 各レベルの倒された数
	int m_spawnFishNum;

	int m_spawnIntervalFish;    // Fishの出現間隔
	int m_spawnIntervalRedFish; // RedFishの出現間隔
	int m_spawnIntervalTrap;	// 罠の出現間隔
	int m_trapSpawnCounter = 0;	// 罠のカウンタ

	// カットイン演出用
	int m_ghCutinImage = -1;
	float m_cutinX = -800.0f;          // 初期位置（画面外左）
	float m_cutinSpeed = 0.0f;         // 移動速度
	enum class CutinState { Hidden, Entering, Waiting, Exiting };
	CutinState m_cutinState = CutinState::Hidden;
	bool m_cutinNow;
	int m_cutinTimer = 0;
	float m_cutinAccel = 0.0f;     // 現在の加速度

	// アニメーション用変数
	int m_resultFrameY;         // 現在のY位置
	int m_resultFrameTargetY;   // 目標Y位置
	float m_resultFrameSpeed;   // 降下速度
	int m_resultFrameWaitTimer = 0;    // 経過フレーム数
	bool m_resultFrameStarted = false; // 降下開始フラグ
	float m_resultFrameAccel;
	LevelFrameState m_resultFrameState{};

	// チュートリアル用
	TutorialState m_tutorialState = TutorialState::Hidden;
	float m_tutorialX = 0.0f;   // 表示X座標
	float m_tutorialSpeed = 0.0f;
	float m_tutorialAccel = 0.0f;
	int m_ghTutorialImage = -1;  // ルール説明画像

	// チュートリアル画像アニメーション
	float m_tutorialFloatTimer;     // サイン波タイマー
	float m_tutorialFloatSpeed;     // サイン波の進行速度
	float m_tutorialFloatAmplitude; // 揺れの幅
	float m_tutorialYOffset;        // 計算結果


	bool m_pendingLevelFrame;  // イベント終了後にレベルフレームを開始するか

	int m_ghLevel[4];
	int m_ghFishImages[6]; // 魚の画像
	int m_ghRedFishImages[6];	// 赤魚の画像
	int m_ghTrap;			// 罠の画像
	int m_ghSlice;			// 切り身の画像

	int m_seHit;		// 命中音
	int m_seGet;		// 獲得音

	// 管理できるオブジェクトの数
	int m_FishCount;
	int m_RedFishCount;
	int m_TrapCount;
	int m_SliceCount;
	bool m_bossSpawned; // ボス出現済みか

	// カットイン演出線
	float m_raysProgress = 0.0f;

	// オブジェクトへのポインタ
	Fish* m_pFish;
	RedFish* m_pRedFish;
	Trap* m_pTrap;
	Slice* m_pSlice;
	Boss* m_pBoss;

	Player* m_pPlayer;
	EventManager* m_pEventManager;

public:

	// コンストラクタ
	FishManager();

	// デストラクタ
	~FishManager();

	// 初期化関数
	void Initialize(int FishCount, Player* pPlayer, EventManager* pEventManager);

	// 更新関数
	void Update();

	// 描画関数
	void Render();

	// 終了処理
	void Finalize();

	// オブジェクトを出現させる関数
	void SpawnFish();
	void SpawnRedFish();
	void SpawnTrap();
	void SpawnSlice(float x, float y);
	void SpawnBoss();

	// 管理している魚を取得する関数
	Fish* GetFish(int index);
	RedFish* GetRedFish(int index);
	Trap* GetTrap(int index);
	Slice* GetSlice(int index);
	Boss* GetBoss();

	// 管理しているオブジェクトの数を取得する関数
	int GetFishCount() const { return m_FishCount; }
	int GetRedFishCount() const { return m_RedFishCount; }
	int GetTrapCount() const { return m_TrapCount; }
	int GetSliceCount() const { return m_SliceCount; }

	// プレイヤーポインタをセット
	void SetPlayer(Player* pPlayer) { m_pPlayer = pPlayer; }

	// フェーズ変化
	void StartLevelFrameAnimation();

	// フェーズ状態の取得
	LevelFrameState GetFrameState() const { return m_resultFrameState; }

	// 必殺技による全範囲攻撃
	void KillAllFish();

	// カットイン演出
	void StartCutin();

	// 全魚がアクティブかどうか
	bool AllFishInactive();

	// 敵が倒された数を加算する
	void AddEnemyDefeated();

	// レベル別敵の数と倒した数を取得する関数
	int GetLevel() const { return m_level; }
	int GetLevelEnemyNum(int level) const { return m_levelEnemyNum[level - 1]; }
	int GetDefeatedEnemyNum(int level) const { return m_enemyDefeatedNum[level - 1]; }

	// チュートリアル開始関数
	void StartTutorial();

	// チュートリアルかどうかを取得する関数
	bool IsTutorialActive() const { return m_tutorialState != TutorialState::Hidden; }
};