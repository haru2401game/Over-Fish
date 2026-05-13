//--------------------------------------------------------------------------------------
// File: TitleScene.cpp
//
//--------------------------------------------------------------------------------------
#include "TitleScene.h"
#include "Game/Game.h"

// コンストラクタ
TitleScene::TitleScene(Game* pGame)
	: m_titleFrameY{}
	, m_titleFrameTargetY{}
	, m_titleFrameSpeed{}
	, m_titleFrameWaitTimer{}
	, m_titleFrameStarted{}
	, m_arrowBlinkTimer{}
	, m_arrowVisible{}
	, m_ghBackSea{}
	, m_ghBackTown{}
	, m_ghTitleFrame{}
	, m_ghTitleLogo{}
	, m_ghGameStartButton{}
	, m_ghSelectArrow{}
	, m_pGame{pGame}
{
}

// デストラクタ
TitleScene::~TitleScene()
{
}

// 初期化処理
void TitleScene::Initialize()
{
	// タイトルフレームの初期位置（画面外上部）
	m_titleFrameY = -600;

	// 目標位置（現在の表示位置）
	m_titleFrameTargetY = Screen::HEIGHT / 2 - 300;

	// 降下速度（適宜調整可能）
	m_titleFrameSpeed = 10.0f;

	m_hFont = CreateFontToHandle(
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
	m_ghTitleFrame = LoadGraph(L"Resources/Textures/TitleFrame.png");
	if (m_ghTitleFrame == -1)
	{
		MessageBox(nullptr, L"TitleFrame.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// タイトルロゴを読み込む
	m_ghTitleLogo = LoadGraph(L"Resources/Textures/TitleLogo.png");
	if (m_ghTitleLogo == -1)
	{
		MessageBox(nullptr, L"TitleLogo.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// スタートボタンを読み込む
	m_ghGameStartButton = LoadGraph(L"Resources/Textures/GameStartButton.png");
	if (m_ghGameStartButton == -1)
	{
		MessageBox(nullptr, L"GameStartButton.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 選択中矢印を読み込む
	m_ghSelectArrow = LoadGraph(L"Resources/Textures/SelectArrow.png");
	if (m_ghSelectArrow == -1)
	{
		MessageBox(nullptr, L"SelectArrow.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

}

// 更新処理
void TitleScene::Update(int keyCondition, int keyTrigger)
{
	// 降下が始まっていないなら待機タイマーを進める
	if (!m_titleFrameStarted)
	{
		m_titleFrameWaitTimer++;

		if (m_titleFrameWaitTimer >= 60)
		{
			m_titleFrameStarted = true; // 降下開始
		}
		return; // 降下処理はスキップ
	}

	// 降下処理
	if (m_titleFrameY < m_titleFrameTargetY)
	{
		float distance = static_cast<float>(m_titleFrameTargetY - m_titleFrameY);
		m_titleFrameSpeed = distance * 0.1f;

		if (m_titleFrameSpeed < 1.0f)
		{
			m_titleFrameSpeed = 1.0f;
		}

		m_titleFrameY += static_cast<int>(m_titleFrameSpeed);

		if (m_titleFrameY > m_titleFrameTargetY)
		{
			m_titleFrameY = m_titleFrameTargetY;
		}
	}

	// タイトルフレームが降りきった後のみ処理
	if (m_titleFrameY == m_titleFrameTargetY)
	{
		m_arrowBlinkTimer++;

		// 30フレームごとに表示切替
		if (m_arrowBlinkTimer >= 30)
		{
			m_arrowBlinkTimer = 0;
			m_arrowVisible = !m_arrowVisible;
		}

		// ▼ Enterキー（リターンキー）が押されたらゲームシーンに切り替え
		if (CheckHitKey(KEY_INPUT_SPACE))
		{
			m_pGame->GamePlay();
		}
	}
}

// 描画処理
void TitleScene::Render()
{
	// 海背景の描画
	DrawGraph(280, 0, m_ghBackSea, TRUE);

	// 街背景の描画
	DrawGraph(0, 0, m_ghBackTown, TRUE);

	// タイトルフレームの描画
	DrawGraph(Screen::WIDTH / 2 - 500, m_titleFrameY, m_ghTitleFrame, TRUE);

	// タイトルロゴの描画
	DrawGraph(Screen::WIDTH / 2 - 350, m_titleFrameY + 100, m_ghTitleLogo, TRUE);

	// スタートボタンの描画
	int buttonX = Screen::WIDTH / 2 - 150;
	int buttonY = m_titleFrameY + 400;
	DrawGraph(buttonX, buttonY, m_ghGameStartButton, TRUE);

	// 矢印の点滅表示
	if (m_arrowVisible)
	{
		int arrowX = buttonX - 150; // ボタンの左横に表示
		int arrowY = buttonY + 10; // ボタンの縦中央付近に調整
		DrawGraph(arrowX, arrowY, m_ghSelectArrow, TRUE);
		DrawStringToHandle(Screen::WIDTH / 2 - 190, 570, L"SPACEを押してゲームスタート", GetColor(255, 255, 255), m_hFont);
	}
}

// 終了処理
void TitleScene::Finalize()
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
	if (m_ghTitleFrame != -1) {
		DeleteGraph(m_ghTitleFrame);
		m_ghTitleFrame = -1;
	}
	if (m_ghTitleLogo != -1) {
		DeleteGraph(m_ghTitleLogo);
		m_ghTitleLogo = -1;
	}
	if (m_ghGameStartButton != -1) {
		DeleteGraph(m_ghGameStartButton);
		m_ghGameStartButton = -1;
	}
	if (m_ghSelectArrow != -1) {
		DeleteGraph(m_ghSelectArrow);
		m_ghSelectArrow = -1;
	}

	// 変数のリセット
	m_titleFrameY = 0;
	m_titleFrameTargetY = 0;
	m_titleFrameSpeed = 0.0f;
	m_titleFrameWaitTimer = 0;
	m_titleFrameStarted = false;
	m_arrowBlinkTimer = 0;
	m_arrowVisible = false;
}
