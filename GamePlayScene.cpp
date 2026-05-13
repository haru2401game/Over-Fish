//--------------------------------------------------------------------------------------
// File: GamePlayScene.cpp
//
//--------------------------------------------------------------------------------------
#include "GamePlayScene.h"
#include "Game/Game.h"

// コンストラクタ
GamePlayScene::GamePlayScene(Game* pGame)
	: m_ghBackSea{}
	, m_ghBackTown{}
	, m_hp{ 100 }
	, m_tutorial{ false }
	, m_pGame{ pGame }
	, m_pPlayer{}
	, m_pFishManager{}
	, m_pEventManager{}
	, m_bar{}
	, m_ghNum{}
	, m_ghSlash{}
	, m_instructionTimer{}
{
}

// デストラクタ
GamePlayScene::~GamePlayScene()
{
}

// 初期化処理
void GamePlayScene::Initialize(Player* pPlayer, FishManager* pFishManager, EventManager* pEventManager)
{
	m_pPlayer = pPlayer;
	m_pFishManager = pFishManager;
	m_pEventManager = pEventManager;

	// プレイヤーの初期化
	m_pPlayer->Initialize(m_hp);
	// 魚のマネージャーの初期化
	m_pFishManager->Initialize(100, pPlayer, pEventManager);
	// 魚にプレイヤーポインタを設定
	m_pFishManager->SetPlayer(m_pPlayer);
	// イベントマネージャーの初期化
	m_pEventManager->Initialize(m_pPlayer);
	// HPバーの初期化
	m_bar.Initialize(m_hp);
	// タイマー初期化
	m_instructionTimer = 0; 

	// 海の背景を読み込む
	m_ghBackSea = LoadGraph(L"Resources/Textures/BackSeaSide.png");
	if (m_ghBackSea == -1)
	{
		MessageBox(nullptr, L"BackSeaSide.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 街の背景を読み込む
	m_ghBackTown = LoadGraph(L"Resources/Textures/BackTown.png");
	if (m_ghBackTown == -1)
	{
		MessageBox(nullptr, L"BackTown.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 数字の画像を読み込む
	for (int i = 0; i < 10; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/%d.png", i);

		m_ghNum[i] = LoadGraph(filePath);
		if (m_ghNum[i] == -1)
		{
			wchar_t errorMsg[128];
			swprintf(errorMsg, 128, L"%d.png の読み込みに失敗しました", i);
			MessageBox(nullptr, errorMsg, L"エラー", MB_OK);
		}
	}

	m_ghSlash = LoadGraph(L"Resources/Textures/Slash.png");
	if (m_ghSlash == -1)
	{
		MessageBox(nullptr, L"Slash.png の読み込みに失敗しました", L"エラー", MB_OK);
	}
}

// 更新処理
void GamePlayScene::Update(int keyCondition, int keyTrigger)
{
	// チュートリアル中はゲーム処理を停止
	if (!m_pFishManager->IsTutorialActive())
	{
		// プレイヤーの更新
		m_pPlayer->Update(keyCondition, ~keyTrigger & keyCondition);

		// 魚のマネージャーの更新
		m_pFishManager->Update();

		// イベントマネージャーの更新
		m_pEventManager->Update();

		// HPバーの更新
		m_bar.Update(m_pPlayer->GetHP());

		// プレイヤーと魚の衝突判定
		CheckPlayerColliedWithEnemy();

		// ゲームオーバー判定
		if (m_pPlayer->GetHP() <= 0)
		{
			m_pGame->GameEnd();
		}

		// ボス撃破判定
		Boss* pBoss = m_pFishManager->GetBoss();
		if (pBoss && pBoss->IsActive() && pBoss->GetHP() <= 0)
		{
			m_pGame->GameEnd();
			return;
		}
	}
	else
	{
		// チュートリアル中も魚マネージャーのUpdateだけは呼ぶ（演出用）
		m_pFishManager->Update();
	}

	// タイマー進行
	if (m_instructionTimer < 60 * 5)
	{
		m_instructionTimer++;
	}
}


// 数字描画ユーティリティ（常に2桁表示）
void GamePlayScene::DrawNumber(int value, int x, int y)
{
	// 2桁で表示するために 00 ～ 99 に整形
	int tens = (value / 10) % 10;
	int ones = value % 10;

	// 数字画像の幅と高さ
	const int digitW = 50;
	const int digitH = 50;

	// 十の位
	DrawGraph(x, y, m_ghNum[tens], TRUE);
	// 一の位
	DrawGraph(x + digitW, y, m_ghNum[ones], TRUE);
}

// 描画処理
void GamePlayScene::Render()
{
	// 背景
	DrawGraph(280, 0, m_ghBackSea, TRUE);
	DrawGraph(0, 0, m_ghBackTown, TRUE);

	if (!m_pEventManager->IsEventActive())
	{
		if (!m_pFishManager->IsTutorialActive())
		{
			// HPバー
			m_bar.Render();
		}
		// 魚
		m_pFishManager->Render();
		if (!m_pFishManager->IsTutorialActive())
		{
			// プレイヤー
			m_pPlayer->Render();	
		}
	}
	// イベント表示
	m_pEventManager->Render();

	// --- ここからスコア描画 ---
	// ボスがいない、または既に倒されている場合だけ表示する
	Boss* pBoss = m_pFishManager->GetBoss();
	if (!(pBoss && pBoss->IsActive()))
	{

		int currentLevel = m_pFishManager->GetLevel();
		int defeated = m_pFishManager->GetDefeatedEnemyNum(currentLevel);
		int total = m_pFishManager->GetLevelEnemyNum(currentLevel);

		// 数字表示開始位置
		int drawX = Screen::WIDTH - 250;
		int drawY = 0;
		const int digitW = 50;

		// 撃破数（2桁固定）
		DrawNumber(total - defeated, drawX, drawY);
		drawX += digitW * 2; // 2桁分進める

		// 区切りの「/」
		DrawGraph(drawX, 0, m_ghSlash, TRUE);
		drawX += digitW * 1;

		// 総数（2桁固定）
		DrawNumber(total, drawX, drawY);
	}
}

// 終了処理
void GamePlayScene::Finalize()
{
	// 背景画像の解放
	if (m_ghBackSea != -1) {
		DeleteGraph(m_ghBackSea);
		m_ghBackSea = -1;
	}

	if (m_ghBackTown != -1) {
		DeleteGraph(m_ghBackTown);
		m_ghBackTown = -1;
	}

	// プレイヤー、魚マネージャー、HPバーの終了処理
	m_pPlayer->Finalize();
	m_pFishManager->Finalize();
	m_bar.Finalize();

	// 変数のリセット（必要なら）
	m_hp = 100;
}

// 当たり判定
bool GamePlayScene::IsColliding(RECT a, RECT b)
{
	if (a.top <= b.bottom && b.top <= a.bottom && a.left <= b.right && b.left <= a.right)
	{
		return true;
	}
	else
	{
		return false;
	}
}

// プレイヤーと魚との衝突判定
void GamePlayScene::CheckPlayerColliedWithEnemy()
{
	// 通常の魚
	for (int i = 0; i < m_pFishManager->GetFishCount(); i++)
	{
		Fish* pFish = m_pFishManager->GetFish(i);
		if (pFish == nullptr) continue;

		if (IsColliding(m_pPlayer->GetBoundingBox(), pFish->GetBoundingBox()))
		{
			pFish->OnHit();
		}
	}

	// 赤魚
	for (int i = 0; i < m_pFishManager->GetRedFishCount(); i++)
	{
		RedFish* pRedFish = m_pFishManager->GetRedFish(i);
		if (pRedFish == nullptr) continue;

		if (IsColliding(m_pPlayer->GetBoundingBox(), pRedFish->GetBoundingBox()))
		{
			pRedFish->OnHit();
		}
	}
	// 罠
	for (int i = 0; i < m_pFishManager->GetTrapCount(); i++)
	{
		Trap* pTrap = m_pFishManager->GetTrap(i);
		if (pTrap == nullptr) continue;

		if (IsColliding(m_pPlayer->GetBoundingBox(), pTrap->GetBoundingBox()))
		{
			pTrap->OnHit();
		}
	}
	// 切り身
	for (int i = 0; i < m_pFishManager->GetSliceCount(); i++)
	{
		Slice* pSlice = m_pFishManager->GetSlice(i);
		if (pSlice == nullptr) continue;

		if (IsColliding(m_pPlayer->GetBoundingBox(), pSlice->GetBoundingBox()))
		{
			pSlice->GetSlice();
		}
	}

	// ボス
	Boss* pBoss = m_pFishManager->GetBoss();
	if (pBoss && pBoss->IsActive())
	{
		if (IsColliding(m_pPlayer->GetBoundingBox(), pBoss->GetBoundingBox()))
		{
			if (m_pPlayer->GetTackle())
			{
				// タックル中ならボスにダメージ
				pBoss->OnHit();
			}
			// --- 重なり防止処理 ---
			RECT playerRect = m_pPlayer->GetBoundingBox();
			RECT bossRect = pBoss->GetBoundingBox();

			int overlapLeft = playerRect.right - bossRect.left;
			int overlapRight = bossRect.right - playerRect.left;
			int overlapTop = playerRect.bottom - bossRect.top;
			int overlapBottom = bossRect.bottom - playerRect.top;

			// X/Y の補正量を決定
			int minOverlapX = (overlapLeft < overlapRight) ? overlapLeft : -overlapRight;
			int minOverlapY = (overlapTop < overlapBottom) ? overlapTop : -overlapBottom;

			// 絶対値の小さい方を優先して補正
			if (abs(minOverlapX) < abs(minOverlapY))
			{
				// X方向に補正
				m_pPlayer->SetPosition(
					m_pPlayer->GetX() - minOverlapX,
					m_pPlayer->GetY()
				);
			}
			else
			{
				// Y方向に補正
				m_pPlayer->SetPosition(
				m_pPlayer->GetX(),
				m_pPlayer->GetY() - minOverlapY
				);
			}
		}
	}
}
