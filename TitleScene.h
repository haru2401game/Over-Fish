//--------------------------------------------------------------------------------------
// File: TitleScene.h
//
//--------------------------------------------------------------------------------------
#pragma once

#include "Game/Screen.h"
#include "Player.h"
#include "FishManager.h"

// クラスの前方宣言
class Game;

// タイトルシーン
class TitleScene
{
	// データメンバの宣言 -----------------------------------------------
private:

	// アニメーション用変数
	int m_titleFrameY;         // 現在のY位置
	int m_titleFrameTargetY;   // 目標Y位置
	float m_titleFrameSpeed;   // 降下速度
	int m_titleFrameWaitTimer = 0;    // 経過フレーム数
	bool m_titleFrameStarted = false; // 降下開始フラグ

	int m_arrowBlinkTimer{};  // 点滅用タイマー
	bool m_arrowVisible{};    // 表示フラグ

	int m_hFont;

	int m_ghBackSea;
	int m_ghBackTown;

	int m_ghTitleFrame;
	int m_ghTitleLogo;
	int m_ghGameStartButton;
	int m_ghSelectArrow;

	Game* m_pGame;

	// メンバ関数の宣言 -------------------------------------------------
public:

	// コンストラクタ
	TitleScene(Game* pGame);

	// デストラクタ
	~TitleScene();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int keyCondition, int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};
