#include "FishManager.h"
#include "Game/Screen.h"
#include <DxLib.h>
#include <string>

// コンストラクタ
FishManager::FishManager()
	: m_fishSpawnCounter{}
	, m_redFishSpawnCounter{}
	, m_level{}
	, m_levelEnemyNum{}
	, m_enemyDefeatedNum{}
	, m_spawnFishNum{}
	, m_spawnIntervalFish{}
	, m_spawnIntervalRedFish{}
	, m_spawnIntervalTrap{}
	, m_trapSpawnCounter{}
	, m_cutinNow{ false }
	, m_resultFrameY{}
	, m_resultFrameTargetY{}
	, m_resultFrameSpeed{}
	, m_resultFrameWaitTimer{}
	, m_resultFrameStarted{}
	, m_resultFrameAccel{}
	, m_pendingLevelFrame{}
	, m_ghLevel{ -1 }
	, m_ghFishImages{}
	, m_ghRedFishImages{}
	, m_ghTrap{}
	, m_ghSlice{}
	, m_FishCount{}
	, m_RedFishCount{}
	, m_TrapCount{}
	, m_bossSpawned{}
	, m_pFish{ nullptr }
	, m_pRedFish{ nullptr }
	, m_pTrap{ nullptr }
	, m_pSlice{ nullptr }
	, m_pBoss{ nullptr }
	, m_pPlayer{ nullptr }
	, m_pEventManager{ nullptr }
	, m_seHit{ -1 }
	, m_seGet{ -1 }
{
}

// デストラクタ
FishManager::~FishManager()
{
	// メモリ解放
	if (m_pFish) delete[] m_pFish;
	if (m_pRedFish) delete[] m_pRedFish;
	if (m_pBoss) delete m_pBoss;
	if (m_pTrap) delete[] m_pTrap;
	if (m_pSlice) delete[] m_pSlice;
	if (m_pPlayer) delete m_pPlayer;

	// リソース解放
	for (int i = 0; i < 6; i++)
	{
		if (m_ghFishImages[i] != -1) DeleteGraph(m_ghFishImages[i]);
	}
	for (int i = 1; i <= 3; i++)
	{
		if (m_ghLevel[i] != -1) DeleteGraph(m_ghLevel[i]);
	}
	if (m_ghTrap != -1) DeleteGraph(m_ghTrap);
	if (m_ghSlice != -1) DeleteGraph(m_ghSlice);
	if (m_ghCutinImage != -1) DeleteGraph(m_ghCutinImage);
	if (m_seHit != -1) DeleteSoundMem(m_seHit);
}

// 初期化処理
void FishManager::Initialize(int FishCount, Player* pPlayer, EventManager* pEventManager)
{
	// フェーズの初期化
	m_level = 1;
	m_spawnFishNum = 0;
	m_fishSpawnCounter = 0;
	m_redFishSpawnCounter = 0;
	m_bossSpawned = false;
	m_pendingLevelFrame = false;
	m_cutinNow = false;

	// 敵数関連
	for (int i = 0; i < 3; i++)
	{
		m_levelEnemyNum[i] = (i == 0 ? 20 : (i == 1 ? 30 : 50));
		m_enemyDefeatedNum[i] = 0;
	}

	m_spawnIntervalFish = 120;
	m_spawnIntervalRedFish = 9999;
	m_spawnIntervalTrap = 180;

	m_pPlayer = pPlayer;
	m_pEventManager = pEventManager;

	// レベル画像の読み込み
	for (int i = 1; i <= 3; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/LevelNum%d.png", i);

		m_ghLevel[i] = LoadGraph(filePath);
		if (m_ghLevel[i] == -1)
		{
			wchar_t errorMsg[128];
			swprintf(errorMsg, 128, L"LevelNum%d.png の読み込みに失敗しました", i);
			MessageBox(nullptr, errorMsg, L"エラー", MB_OK);
		}
	}

	// カットインの読み込み
	m_ghCutinImage = LoadGraph(L"Resources/Textures/SpecialAttack.png");
	if (m_ghCutinImage == -1)
	{
		MessageBox(nullptr, L"SpecialAttack.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 魚画像の読み込み
	for (int i = 0; i < 6; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/Fish%d.png", i);
		m_ghFishImages[i] = LoadGraph(filePath);
		if (m_ghFishImages[i] == -1)
		{
			wchar_t errorMsg[128];
			swprintf(errorMsg, 128, L"Fish%d.png の読み込みに失敗しました", i);
			MessageBox(nullptr, errorMsg, L"エラー", MB_OK);
		}
	}

	// 赤魚画像の読み込み
	for (int i = 0; i < 6; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/RedFish%d.png", i);
		m_ghRedFishImages[i] = LoadGraph(filePath);
		if (m_ghRedFishImages[i] == -1)
		{
			wchar_t errorMsg[128];
			swprintf(errorMsg, 128, L"RedFish%d.png の読み込みに失敗しました", i);
			MessageBox(nullptr, errorMsg, L"エラー", MB_OK);
		}
	}

	// 罠画像の読み込み
	m_ghTrap = LoadGraph(L"Resources/Textures/Trap.png");
	if (m_ghTrap == -1)
	{
		MessageBox(nullptr, L"Trap.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 切り身画像の読み込み
	m_ghSlice = LoadGraph(L"Resources/Textures/Slice.png");
	if (m_ghSlice == -1)
	{
		MessageBox(nullptr, L"Slice.png の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 命中音の読み込み
	m_seHit = LoadSoundMem(L"Resources/Sounds/Hit.mp3");
	if (m_seHit == -1)
	{
		MessageBox(nullptr, L"Hit.mp3 の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// 獲得音の読み込み
	m_seGet = LoadSoundMem(L"Resources/Sounds/GetSlice.mp3");
	if (m_seGet == -1)
	{
		MessageBox(nullptr, L"GetSlice.mp3 の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// チュートリアル画像の読み込み
	m_ghTutorialImage = LoadGraph(L"Resources/Textures/Tutorial.png");
	if (m_ghTutorialImage == -1)
	{
		MessageBox(nullptr, L"Tutorial.png の読み込みに失敗しました", L"エラー", MB_OK);
	}


	// 管理する魚の数
	m_FishCount = FishCount;
	m_RedFishCount = FishCount;
	m_TrapCount = 5;
	m_SliceCount = FishCount;

	// メモリ解放と再確保
	if (m_pFish) delete[] m_pFish;
	if (m_pRedFish) delete[] m_pRedFish;
	if (m_pTrap) delete[] m_pTrap;
	if(m_pSlice) delete[] m_pSlice;
	if (m_pBoss) delete m_pBoss;

	m_pFish = new Fish[FishCount];
	m_pRedFish = new RedFish[FishCount];
	m_pTrap = new Trap[m_TrapCount];
	m_pSlice = new Slice[m_SliceCount];
	m_pBoss = new Boss;

	// プレイヤーポインタ・画像・効果音を登録
	for (int i = 0; i < m_FishCount; i++)
	{
		m_pFish[i].SetPlayer(m_pPlayer);
		m_pFish[i].SetImage(m_ghFishImages);
		m_pFish[i].SetHitSound(m_seHit);
	}
	for (int i = 0; i < m_RedFishCount; i++)
	{
		m_pRedFish[i].SetPlayer(m_pPlayer);
		m_pRedFish[i].SetImage(m_ghRedFishImages);
		m_pRedFish[i].SetHitSound(m_seHit);
	}
	for (int i = 0; i < m_TrapCount; i++)
	{
		m_pTrap[i].SetPlayer(m_pPlayer);
		m_pTrap[i].SetImage(m_ghTrap); 
	}
	for (int i = 0; i < m_SliceCount; i++)
	{
		m_pSlice[i].SetPlayer(m_pPlayer);
		m_pSlice[i].SetImage(m_ghSlice);
		m_pSlice[i].SetGetSound(m_seGet);
	}
	// チュートリアルを開始
	StartTutorial();

}
// 更新処理
void FishManager::Update()
{
	// チュートリアル演出処理
	if (m_tutorialState != TutorialState::Hidden)
	{
		switch (m_tutorialState)
		{
		case TutorialState::Entering:
			m_tutorialX += m_tutorialSpeed;
			if (m_tutorialX <= (Screen::WIDTH - 800) / 2) // 中央で停止
			{
				m_tutorialX = (Screen::WIDTH - 800) / 2;
				m_tutorialSpeed = 0.0f;
				// ここで Timer をリセットして Waiting に移行
				m_tutorialFloatTimer = 0.0f;
				m_tutorialYOffset = 0.0f;       
				m_tutorialState = TutorialState::Waiting;
			}
			break;

		case TutorialState::Waiting:
			// --- ここで上下アニメーションを計算 ---
			m_tutorialFloatTimer += m_tutorialFloatSpeed;
			m_tutorialYOffset = sinf(m_tutorialFloatTimer) * m_tutorialFloatAmplitude;

			// SPACE キーで左に流出開始
			if (CheckHitKey(KEY_INPUT_SPACE))
			{
				m_tutorialSpeed = -20.0f;
				m_tutorialAccel = 0.0f;
				m_tutorialState = TutorialState::Exiting;
			}
			break;

		case TutorialState::Exiting:
			m_tutorialX += m_tutorialSpeed;
			// 画像幅を考慮して完全に画面外に出るまで待つ
			if (m_tutorialX + 800 < 0)  // 800px 幅の画像が左端に完全に出たら
			{
				m_tutorialState = TutorialState::Hidden;
				m_pEventManager->StartEvent(L"迫りくる魚を捌くんだ!");// イベント発生
				m_pendingLevelFrame = true;
			}
			break;

		default:
			break;
		}

		return; // 演出中は他の処理を停止
	}

	// イベント中は魚や他の処理を止める
	if (m_pEventManager->IsEventActive())
	{
		return;
	}

	// イベントが終わった直後にレベルフレームを開始
	if (m_pendingLevelFrame)
	{
		StartLevelFrameAnimation();
		m_pendingLevelFrame = false;  // 一度開始したらリセット
	}


	// レベル昇格判定
	if (m_level == 1 && m_spawnFishNum >= m_levelEnemyNum[m_level - 1] && AllFishInactive())
	{
		m_level = 2;
		m_spawnFishNum = 0;
		m_pPlayer->AddHP(20);
		m_pEventManager->StartEvent(L"魚の種類が増えたらしい、、\n全て捌いてやる！");
		m_pendingLevelFrame = true;
	}

	else if (m_level == 2 && m_spawnFishNum >= m_levelEnemyNum[m_level - 1] && AllFishInactive())
	{
		m_level = 3;
		m_spawnFishNum = 0;
		m_pPlayer->AddHP(20);
		m_pEventManager->StartEvent(L"魚の量が増えたらしい。\nどれだけ増えても捌くだけさ！");
		m_pendingLevelFrame = true;
	}

	// フレーム表示アニメーション中
	if (m_resultFrameState != LevelFrameState::Hidden)
	{
		switch (m_resultFrameState)
		{
		case LevelFrameState::Descending:
			// 速度を加速度で変化させる
			m_resultFrameSpeed += m_resultFrameAccel;
			// 最低速度の制限（0.5f以下にはしない）
			if (m_resultFrameSpeed < 0.5f) m_resultFrameSpeed = 0.5f;

			// 速度分だけ位置を更新
			m_resultFrameY += m_resultFrameSpeed;

			if (m_resultFrameY >= m_resultFrameTargetY)
			{
				m_resultFrameY = m_resultFrameTargetY;
				m_resultFrameState = LevelFrameState::Waiting;

				// 次は上昇なので速度と加速度を逆転させる
				m_resultFrameSpeed = 20.0f;  // 上昇開始時の速さ
				m_resultFrameAccel = 0.3f;   // 上昇時は加速度を正にしてだんだん遅くする
			}
			break;

		case LevelFrameState::Waiting:
			if (m_resultFrameWaitTimer > 0)
			{
				m_resultFrameWaitTimer--;
			}
			else
			{
				m_resultFrameState = LevelFrameState::Ascending;
			}
			break;

		case LevelFrameState::Ascending:
			m_resultFrameSpeed += m_resultFrameAccel;
			if (m_resultFrameSpeed < 0.5f) m_resultFrameSpeed = 0.5f;

			m_resultFrameY -= m_resultFrameSpeed;

			if (m_resultFrameY <= -500)
			{
				m_resultFrameY = -500;
				m_resultFrameState = LevelFrameState::Hidden;

				// レベルに応じた間隔更新（スポーン再開）
				if (m_level == 2)
				{
					m_spawnIntervalFish = 90;
					m_spawnIntervalRedFish = 180;
				}
				else if (m_level == 3)
				{
					m_spawnIntervalFish = 60;
					m_spawnIntervalRedFish = 120;
				}
			}
			break;

		default:
			break;
		}

		return; // アニメーション中はスポーンなど他の処理を停止
	}

	if (!m_pEventManager->IsEventActive())
	{
		// すべての魚の更新処理を行う
		if (m_cutinState == CutinState::Hidden)
		{
			for (int i = 0; i < m_FishCount; i++)
			{
				if (m_pFish[i].IsActive()) m_pFish[i].Update();
			}
			for (int i = 0; i < m_FishCount; i++)
			{
				if (m_pRedFish[i].IsActive()) m_pRedFish[i].Update();
			}
			for (int i = 0; i < m_SliceCount; i++)
			{
				if (m_pSlice[i].IsActive()) m_pSlice[i].Update();
			}
			if (m_pBoss->IsActive()) m_pBoss->Update();

			// ===== 魚の出現タイミング制御処理 =====
			// Trap 出現処理
			m_trapSpawnCounter++;
			if (m_trapSpawnCounter >= m_spawnIntervalTrap)
			{
				m_trapSpawnCounter = 0;
				SpawnTrap();
			}

			// Trap 更新
			for (int i = 0; i < m_TrapCount; i++)
			{
				if (m_pTrap[i].IsActive())
				{
					m_pTrap[i].Update();
				}
			}
			// Fishの出現
			if (!m_bossSpawned)
			{
				m_fishSpawnCounter++;
				if (m_fishSpawnCounter >= m_spawnIntervalFish)
				{
					m_fishSpawnCounter = 0;
					if (m_spawnFishNum < m_levelEnemyNum[m_level - 1])
					{
						SpawnFish();
						m_spawnFishNum++;
					}
				}

				// RedFishの出現（レベル2以上のみ）
				if (m_level >= 2)
				{
					m_redFishSpawnCounter++;
					if (m_redFishSpawnCounter >= m_spawnIntervalRedFish)
					{
						m_redFishSpawnCounter = 0;
						if (m_spawnFishNum < m_levelEnemyNum[m_level - 1])
						{
							SpawnRedFish();
							m_spawnFishNum++;
						}
					}
				}
			}
			// レベル3で全ての敵を倒したらボス出現（まだ出現していない場合のみ）
			if (m_level == 3 && m_spawnFishNum >= m_levelEnemyNum[m_level - 1] && AllFishInactive() && !m_bossSpawned)
			{
				m_pPlayer->AddHP(20);
				m_pEventManager->StartEvent(L"何か嫌な気配がする、、\nまさか、、！あいつが来たのか！？");
				SpawnBoss();
				m_bossSpawned = true; // 一度きり
			}

			if (m_bossSpawned && m_pBoss->IsActive())
			{
				// 魚の出現
				m_fishSpawnCounter++;
				if (m_fishSpawnCounter >= m_spawnIntervalFish)
				{
					m_fishSpawnCounter = 0;
					SpawnFish();
				}
				// 赤魚の出現
				m_redFishSpawnCounter++;
				if (m_redFishSpawnCounter >= m_spawnIntervalRedFish)
				{
					m_redFishSpawnCounter = 0;
					SpawnRedFish();
				}
			}

		}

		// プレイヤーの必殺技
		if (CheckHitKey(KEY_INPUT_RETURN) && m_pPlayer->GetSpecial())
		{
			m_pPlayer->SetUsingSpecial(true);
			StartCutin();           // カットイン演出開始
			KillAllFish();          // 敵全滅
			m_pPlayer->ResetSpecial();
		}

		// カットイン演出処理
		if (m_cutinState != CutinState::Hidden)
		{
			m_cutinNow = true;
			m_pPlayer->SetCutin(m_cutinNow);
			m_cutinSpeed += m_cutinAccel;
			if (m_cutinSpeed < 2.0f) { m_cutinSpeed = 2.0f; m_cutinAccel = 2.0f; }
			m_cutinX += m_cutinSpeed;

			// 集中線アニメーション用
			if (m_raysProgress < 1.0f) m_raysProgress += 0.05f; // 伸びる速度

			if (m_cutinX > Screen::WIDTH)
			{
				m_cutinState = CutinState::Hidden;
				m_cutinNow = false;
				m_pPlayer->SetCutin(m_cutinNow);
				m_pPlayer->SetUsingSpecial(false);
				m_raysProgress = 0.0f; // リセット
			}
		}

	}
}


// 描画処理
void FishManager::Render()
{
	// Trap 描画
	for (int i = 0; i < m_TrapCount; i++)
	{
		if (m_pTrap[i].IsActive())
		{
			m_pTrap[i].Render();
		}
	}
	// すべての魚の描画処理を行う
	if (m_resultFrameState == LevelFrameState::Hidden)
	{
		for (int i = 0; i < m_FishCount; i++)
		{
			if (m_pFish[i].IsActive()) m_pFish[i].Render();
		}
		for (int i = 0; i < m_FishCount; i++)
		{
			if (m_pRedFish[i].IsActive()) m_pRedFish[i].Render();
		}
		for (int i = 0; i < m_FishCount; i++)
		{
			if (!m_pSlice[i].IsActive()) continue;
			if (m_pSlice[i].IsActive()) m_pSlice[i].Render();
		}
		if (m_pBoss && m_pBoss->IsActive())
		{
			m_pBoss->Render();
		}
	}


	// レベルを描画
	if (m_resultFrameState != LevelFrameState::Hidden)
	{
		DrawGraph(150, m_resultFrameY + 100, m_ghLevel[m_level], TRUE);
	}
	// カットインの描画
	if (m_cutinState != CutinState::Hidden)
	{
		// カットイン画像
		DrawGraph(static_cast<int>(m_cutinX) + 100, 50, m_ghCutinImage, TRUE);

		// ===== 集中線エフェクト =====
		int centerX = Screen::WIDTH / 2;
		int centerY = Screen::HEIGHT / 2;
		int totalRays = 50; // 線の本数
		int t = GetNowCount() / 10; // 色変化用

		int r = (int)(127 + 127 * sin(t * 0.1));
		int g = (int)(127 + 127 * sin(t * 0.1 + 2.0));
		int b = (int)(127 + 127 * sin(t * 0.1 + 4.0));
		int rainbowColor = GetColor(r, g, b);

		float centerOffset = 500.0f; // 中心から少し離す距離

		for (int i = 0; i < totalRays; i++)
		{
			// 画面周囲から出す
			float angle = (float)i / totalRays * 2.0f * 3.1415926f; // 0～360度
			int startX = centerX + (int)(Screen::WIDTH * cos(angle));
			int startY = centerY + (int)(Screen::HEIGHT * sin(angle));

			// 終点は中心から少し離した位置
			int endX = centerX + (int)(centerOffset * cos(angle));
			int endY = centerY + (int)(centerOffset * sin(angle));

			DrawLine(startX, startY, endX, endY, rainbowColor);
		}



		// ===== 画面全体の虹色フラッシュ =====
		// 半透明を使って重ねる
		int alpha = (int)(127 + 127 * sin(t * 0.2)); // 0~254で点滅
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, rainbowColor, TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0); // ブレンドモードリセット
	}


	// チュートリアルの描画
	if (m_tutorialState != TutorialState::Hidden && m_ghTutorialImage != -1)
	{
		int baseY = (Screen::HEIGHT - 450) / 2;
		// 停止中は m_tutorialYOffset が非ゼロ。移動中は 0 に近いので問題無し
		DrawGraph((int)m_tutorialX, (int)(baseY + m_tutorialYOffset), m_ghTutorialImage, TRUE);
	}

}

// 終了処理
void FishManager::Finalize()
{
	if (m_pTrap)
	{
		delete[] m_pTrap;
		m_pTrap = nullptr;
	}
}


// 魚を出現させる関数
void FishManager::SpawnFish()
{
	for (int i = 0; i < m_FishCount; i++)
	{
		if (!m_pFish[i].IsActive())
		{
			m_pFish[i].SetManager(this);
			m_pFish[i].Spawn();
			return;
		}
	}
}


// 赤魚を出現させる
void FishManager::SpawnRedFish()
{
	for (int i = 0; i < m_RedFishCount; i++)
	{
		if (!m_pRedFish[i].IsActive())
		{
			m_pRedFish[i].SetManager(this);
			m_pRedFish[i].Spawn();
			return;
		}
	}
}

// 罠を出現させる
void FishManager::SpawnTrap()
{
	for (int i = 0; i < m_TrapCount; i++)
	{
		if (!m_pTrap[i].IsActive())
		{
			m_pTrap[i].Spawn();
			return;
		}
	}
}

// 切り身を出現させる
void FishManager::SpawnSlice(float x, float y)
{
	for (int i = 0; i < m_FishCount; i++)
	{
		if (!m_pSlice[i].IsActive())
		{
			m_pSlice[i].SetManager(this);
			m_pSlice[i].Spawn(x, y);
			return;
		}
	}
}

// ボスを出現させる
void FishManager::SpawnBoss()
{
	if (!m_pBoss->IsActive())
	{
		m_pBoss->Spawn(m_pPlayer);
		return;
	}
}

// 管理している魚を取得する関数
Fish* FishManager::GetFish(int index)
{
	// 管理している魚の配列の中にアクセスできるインデックスかチェックする
	if (index < 0 || index >= m_FishCount) return nullptr;

	// 魚のワークが使用中なら
	if (m_pFish[index].IsActive())
	{
		return &m_pFish[index];
	}

	return nullptr;
}

// 管理している赤魚を取得する関数
RedFish* FishManager::GetRedFish(int index)
{
	// 管理している赤魚の配列の中にアクセスできるインデックスかチェックする
	if (index < 0 || index >= m_RedFishCount) return nullptr;

	// 赤魚のワークが使用中なら
	if (m_pRedFish[index].IsActive())
	{
		return &m_pRedFish[index];
	}

	return nullptr;
}

// 管理している罠の数を取得する
Trap* FishManager::GetTrap(int index)
{
	// 管理している罠の配列の中にアクセスできるインデックスかチェックする
	if (index < 0 || index >= m_TrapCount) return nullptr;

	// 罠のワークが使用中なら
	if (m_pTrap[index].IsActive())
	{
		return &m_pTrap[index];
	}
	return nullptr;
}

// 管理している切り身の数を取得する
Slice* FishManager::GetSlice(int index)
{
	// 管理している切り身の配列の中にアクセスできるインデックスかチェックする
	if (index < 0 || index >= m_SliceCount) return nullptr;

	// 切り身のワークが使用中なら
	if (m_pSlice[index].IsActive())
	{
		return &m_pSlice[index];
	}
	return nullptr;
}

// 管理しているボスを取得する
Boss* FishManager::GetBoss()
{
	return m_pBoss;
}

// フェーズ開始用関数
void FishManager::StartLevelFrameAnimation()
{
	m_resultFrameState = LevelFrameState::Descending;
	m_resultFrameY = -500;         // 上から降りる開始位置
	m_resultFrameTargetY = 100;    // 表示位置

	// 下降開始時の初速（早い）
	m_resultFrameSpeed = 20.0f;
	// 下降時は速度をだんだん遅く（加速度は負）
	m_resultFrameAccel = -0.3f;

	m_resultFrameWaitTimer = 120;  // 2秒間表示

	// 出現中の魚をすべて非アクティブに
	for (int i = 0; i < m_FishCount; i++)
	{
		m_pFish[i].Delete();
		m_pRedFish[i].Delete();
		m_pSlice[i].Delete();
	}
}

// 必殺技
void FishManager::KillAllFish()
{
	for (int i = 0; i < m_FishCount; i++)
	{
		if (m_pFish[i].IsActive())
		{
			m_pFish[i].Kill();
		}
	}

	for (int i = 0; i < m_RedFishCount; i++)
	{
		if (m_pRedFish[i].IsActive())
		{
			m_pRedFish[i].Kill();
		}
	}

	if (m_pBoss && m_pBoss->IsActive())
	{
		m_pBoss->Kill();
	}

}

// 必殺技カットイン開始用関数
void FishManager::StartCutin()
{
	m_cutinX = -800.0f;        // 左からスタート
	m_cutinSpeed = 60.0f;      // 初速
	m_cutinAccel = -1.5f;      // 減速開始（中央に向けて）

	m_cutinState = CutinState::Entering;
}

// 必殺技による全魚の討伐
bool FishManager::AllFishInactive()
{
	for (int i = 0; i < m_FishCount; i++)
		if (m_pFish[i].IsActive()) return false;

	for (int i = 0; i < m_RedFishCount; i++)
		if (m_pRedFish[i].IsActive()) return false;

	return true;
}

// 敵が倒された数を加算する
void FishManager::AddEnemyDefeated()
{
	m_enemyDefeatedNum[m_level - 1]++;
}

// ゲーム説明の開始用関数
void FishManager::StartTutorial()
{
	m_tutorialX = (float)Screen::WIDTH;  // 右端からスタート
	m_tutorialSpeed = -20.0f;            // 左へ移動
	m_tutorialAccel = 0.0f;              // 今回は等速でもOK
	m_tutorialState = TutorialState::Entering;

	// アニメーション初期化
	m_tutorialFloatTimer = 0.0f;
	m_tutorialFloatSpeed = 0.06f;
	m_tutorialFloatAmplitude = 8.0f;
	m_tutorialYOffset = 0.0f;
}
