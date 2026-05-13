//--------------------------------------------------------------------------------------
// File: Result.cpp
//
//--------------------------------------------------------------------------------------
#include "Result.h"
#include "Game/Game.h"

// コンストラクタ
Result::Result(Game* pGame)
	: m_score{}
	, m_resultFrameY{}
	, m_resultFrameTargetY{}
	, m_resultFrameSpeed{}
	, m_resultFrameWaitTimer{}
	, m_resultFrameStarted{}
	, m_arrowBlinkTimer{}
	, m_arrowVisible{}
	, m_ghBackSea{}
	, m_ghBackTown{}
	, m_ghresultFrame{}
	, m_ghresultLogo{}
	, m_ghNum{}
	, m_pGame{ pGame }
	, m_pPlayer{}
{
}

// デストラクタ
Result::~Result()
{
}

// 初期化処理
void Result::Initialize(Player* pPlayer, FishManager* pFishManager)
{
	// スコアの取得
	m_defeatedFish = pPlayer->GetScore();

	// 最終レベル
	m_finalLevel = pFishManager->GetLevel();

	// ボス情報
	Boss* pBoss = pFishManager->GetBoss();
	if (pBoss)
	{
		m_bossHP = pBoss->GetHP();  // 討伐済なら 0
		if (m_bossHP <= 0) m_bossHP = -1; // 討伐完了
	}
	else
	{
		m_bossHP = -1; // ボスなし＝討伐完了
	}

	// タイトルフレームの初期位置（画面外上部）
	m_resultFrameY = -600;

	// 目標位置（現在の表示位置）
	m_resultFrameTargetY = Screen::HEIGHT / 2 - 300;

	// 降下速度（適宜調整可能）
	m_resultFrameSpeed = 10.0f;

	// フォントの設定
	m_hFont = CreateFontToHandle(
		L"HGP創英角ﾎﾟｯﾌﾟ体", // フォント名
		50,               // サイズ（px単位）
		10,                // 太さ
		DX_FONTTYPE_ANTIALIASING // アンチエイリアス
	);
	// 点滅フォントの設定
	m_hFont2 = CreateFontToHandle(
		L"HGP創英角ﾎﾟｯﾌﾟ体", // フォント名
		30,               // サイズ（px単位）
		5,                // 太さ
		DX_FONTTYPE_ANTIALIASING // アンチエイリアス
	);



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

	// タイトルフレームを読み込む
	m_ghresultFrame = LoadGraph(L"Resources/Textures/TitleFrame.png");
	if (m_ghresultFrame == -1)
	{
		MessageBox(nullptr, L"resultFrame.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// タイトルロゴを読み込む
	m_ghresultLogo = LoadGraph(L"Resources/Textures/ResultLogo.png");
	if (m_ghresultLogo == -1)
	{
		MessageBox(nullptr, L"resultLogo.png の読み込みに失敗しました", L"エラー", MB_OK);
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
}

// 更新処理
void Result::Update(int keyCondition, int keyTrigger)
{
	// 降下が始まっていないなら待機タイマーを進める
	if (!m_resultFrameStarted)
	{
		m_resultFrameWaitTimer++;

		if (m_resultFrameWaitTimer >= 60)
		{
			m_resultFrameStarted = true; // 降下開始
		}
		return; // 降下処理はスキップ
	}

	// 降下処理
	if (m_resultFrameY < m_resultFrameTargetY)
	{
		float distance = static_cast<float>(m_resultFrameTargetY - m_resultFrameY);
		m_resultFrameSpeed = distance * 0.1f;

		if (m_resultFrameSpeed < 1.0f)
		{
			m_resultFrameSpeed = 1.0f;
		}

		m_resultFrameY += static_cast<int>(m_resultFrameSpeed);

		if (m_resultFrameY > m_resultFrameTargetY)
		{
			m_resultFrameY = m_resultFrameTargetY;
		}
	}

	// タイトルフレームが降りきった後のみ処理
	if (m_resultFrameY == m_resultFrameTargetY)
	{
		m_arrowBlinkTimer++;

		// 30フレームごとに表示切替
		if (m_arrowBlinkTimer >= 30)
		{
			m_arrowBlinkTimer = 0;
			m_arrowVisible = !m_arrowVisible;
		}

		// ▼ Enterキー（リターンキー）が押されたらタイトルに切り替え
		if (CheckHitKey(KEY_INPUT_SPACE))
		{
			m_pGame->Title();
		}
	}
}

// 描画処理
void Result::Render()
{
	// 背景
	DrawGraph(280, 0, m_ghBackSea, TRUE);
	DrawGraph(0, 0, m_ghBackTown, TRUE);

	// フレーム
	DrawGraph(Screen::WIDTH / 2 - 500, m_resultFrameY, m_ghresultFrame, TRUE);
	DrawGraph(Screen::WIDTH / 2 - 350, m_resultFrameY + 50, m_ghresultLogo, TRUE);

	int buttonX = Screen::WIDTH / 2 - 300;
	int buttonY = m_resultFrameY + 400;
	// 点滅文字
	if (m_arrowVisible)
	{
		DrawStringToHandle(Screen::WIDTH / 2 - 190, 570, L"SPACEを押してタイトルに戻る", GetColor(255, 255, 255), m_hFont2);
	}

	// --- 新規項目描画 ---
	int textX = buttonX;        // 表示開始X
	int textY = m_resultFrameY + 250; // 表示開始Y
	int lineHeight = 50;        // 行間

	// 最終レベル
	wchar_t levelStr[64];
	swprintf(levelStr, 64, L"最終レベル：%d", m_finalLevel);
	DrawStringToHandle(textX, textY, levelStr, GetColor(255, 255, 0), m_hFont);
	textY += lineHeight;

	// 捌いた魚の数
	wchar_t fishStr[64];
	swprintf(fishStr, 64, L"スコア：%d", m_defeatedFish);
	DrawStringToHandle(textX, textY + lineHeight, fishStr, GetColor(255, 255, 255), m_hFont);
	textY += lineHeight;

	// ボス残りHP
	wchar_t bossStr[64];
	if (m_bossHP == -1)
	{
		swprintf(bossStr, 64, L"ボス：討伐完了！");
	}
	else
	{
		swprintf(bossStr, 64, L"ボス残りHP：%d / 300", m_bossHP);
	}
	DrawStringToHandle(textX, textY + lineHeight * 2, bossStr, GetColor(255, 0, 0), m_hFont);
}


// 終了処理
void Result::Finalize()
{
	// 描画ハンドルの解放
	if (m_ghBackSea != -1) {
		DeleteGraph(m_ghBackSea);
		m_ghBackSea = -1;
	}
	if (m_ghBackTown != -1) {
		DeleteGraph(m_ghBackTown);
		m_ghBackTown = -1;
	}
	if (m_ghresultFrame != -1) {
		DeleteGraph(m_ghresultFrame);
		m_ghresultFrame = -1;
	}
	if (m_ghresultLogo != -1) {
		DeleteGraph(m_ghresultLogo);
		m_ghresultLogo = -1;
	}
	if (m_hFont != -1) {
		DeleteFontToHandle(m_hFont);
		m_hFont = -1;
	}

	// 変数のリセット
	m_resultFrameY = 0;
	m_resultFrameTargetY = 0;
	m_resultFrameSpeed = 0.0f;
	m_resultFrameWaitTimer = 0;
	m_resultFrameStarted = false;
	m_arrowBlinkTimer = 0;
	m_arrowVisible = false;
}
