//--------------------------------------------------------------------------------------
// File: Result.h
//
//--------------------------------------------------------------------------------------
#pragma once

#include "Game/Screen.h"
#include "Player.h"
#include "FishManager.h"

// クラスの前方宣言
class Game;

// タイトルシーン
class Result
{
	// データメンバの宣言 -----------------------------------------------
private:

	// スコア保持
	int m_score;

	// アニメーション用変数
	int m_resultFrameY;         // 現在のY位置
	int m_resultFrameTargetY;   // 目標Y位置
	float m_resultFrameSpeed;   // 降下速度
	int m_resultFrameWaitTimer = 0;    // 経過フレーム数
	bool m_resultFrameStarted = false; // 降下開始フラグ

	int m_arrowBlinkTimer{};  // 点滅用タイマー
	bool m_arrowVisible{};    // 表示フラグ


	int m_ghBackSea;
	int m_ghBackTown;

	int m_ghresultFrame;
	int m_ghresultLogo;
	int m_hFont;
	int m_hFont2;

	int m_ghNum[10];

	int m_finalLevel;    // 最終レベル
	int m_defeatedFish;  // 撃破数
	int m_bossHP;        // ボスの残りHP（討伐済なら -1 など）

	Game* m_pGame;
	Player* m_pPlayer;
	FishManager* m_pfishManager;

	// メンバ関数の宣言 -------------------------------------------------
public:

	// コンストラクタ
	Result(Game* pGame);

	// デストラクタ
	~Result();

	// 初期化処理
	void Initialize(Player* pPlayer, FishManager* pFishManager);

	// 更新処理
	void Update(int keyCondition, int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};
