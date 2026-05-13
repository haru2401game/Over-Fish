//--------------------------------------------------------------------------------------
// File: GamePlayScene.h
//
//--------------------------------------------------------------------------------------
#pragma once

#include "Game/Screen.h"
#include "Player.h"
#include "FishManager.h"
#include "HPBar.h"
#include "EventManager.h"

// クラスの前方宣言
class Game;

// タイトルシーン
class GamePlayScene
{
	// データメンバの宣言 -----------------------------------------------
private:

	int m_ghBackSea;
	int m_ghBackTown;

	// プレイヤーHP
	int m_hp;

	// チュートリアルフラグ
	bool m_tutorial;

	// このシーンを含むゲームオブジェクトへのポインタ
	Game* m_pGame;

	Player* m_pPlayer;	// プレイヤーのメンバ変数

	FishManager* m_pFishManager;	// 魚のメンバ変数

	EventManager* m_pEventManager;

	Bar m_bar;

	int m_ghNum[10];
	int m_ghSlash;

	int m_instructionTimer; // 操作説明表示用タイマー（フレーム単位）


	// メンバ関数の宣言 -------------------------------------------------
public:

	// コンストラクタ
	GamePlayScene(Game* pGame);

	// デストラクタ
	~GamePlayScene();

	// 初期化処理
	void Initialize(Player* pPlayer, FishManager* pFishManager, EventManager* pEventManager);

	// 更新処理
	void Update(int keyCondition, int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

private:

	// 当たり判定
	bool IsColliding(RECT a, RECT b);

	// プレイヤーと魚との衝突判定
	void CheckPlayerColliedWithEnemy();

	// スコア表示
	void DrawNumber(int value, int x, int y);

};
