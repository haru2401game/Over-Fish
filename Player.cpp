#include "Player.h"
#include "Game/Screen.h"
#include <DxLib.h>
#include <cmath>

// コンストラクタ
Player::Player()
	: m_x{ 100.0f }
	, m_y{ Screen::HEIGHT / 2.0f }
	, m_size{ 64.0f }
	, m_speed{ 5.0f }
	, m_angle{ 0.0f }
	, m_hp{}
	, m_score{}
	, m_isTackling{ false }
	, m_tackleTimer{ 0 }
	, m_tackleDuration{ 10 }
	, m_tackleSpeed{ 40.0f }
	, m_initialTackleSpeed{ m_tackleSpeed }
	, m_friction{ 0.9f }
	, m_tackleFrame{ 0 }
	, m_tackleAnimTimer{ 0 }
	, m_tackleAnimInterval{ 2 }
	, m_tackleCooldownTimer{ 0 }
	, m_cutinNow{ false }
	, m_canUseSpecial{ false }
	, m_UsingSpecial{ false }
	, m_spBlinkTimer{ 0 }
	, m_spBlinkInterval{ 5 }
	, m_ghPlayer{}
	, m_currentFrame{ 0 }
	, m_animationTimer{ 0 }
	, m_animationInterval{ 10 }
	, m_afterImageTimer{ 0 }
	, m_afterImageInterval{ 2 } // 2フレームごとに残像生成
	, m_isFalling{ false }
	, m_fallAnimFrame{ 6 }
	, m_fallAnimTimer{ 0 }
	, m_fallAnimInterval{ 10 } // 10フレームごとに次のこけフレーム

{
	for (int i = 0; i < AFTERIMAGE_MAX; i++)
	{
		m_afterImages[i].active = false;
	}
	
	for (int i = 0; i < MAX_DUST; i++) {
		m_dusts[i].active = false;
	}

}

// 初期化
void Player::Initialize(int hp)
{
	m_x = 100.0f;
	m_y = Screen::HEIGHT / 2.0f;

	m_hp = hp;
	m_score = 0;

	m_currentFrame = 0;
	m_animationTimer = 0;

	// ダメージエフェクト
	m_isDamaged = false;
	m_damageEffectTimer = 0;

	// 必殺技
	m_specialGauge = 0;
	m_canUseSpecial = false;
	m_usedSpecialEffect = false;

	m_cutinNow = false;

	// 残像初期化
	for (int i = 0; i < AFTERIMAGE_MAX; i++)
	{
		m_afterImages[i].active = false;
	}
	m_afterImageTimer = 0;

	// SEロード（省略部分はそのまま）
	m_seDamage = LoadSoundMem(L"Resources/Sounds/Damage.mp3");
	m_seTackle = LoadSoundMem(L"Resources/Sounds/Tackle.mp3");

	// プレイヤー画像ロード（省略）
	for (int i = 0; i < 9; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/Player%d.png", i);
		m_ghPlayer[i] = LoadGraph(filePath);
	}

	// SPバー読み込み
	m_ghSPBar = LoadGraph(L"Resources/Textures/SPBar.png");
}

// 更新処理
void Player::Update(int key, int oldKey)
{
	// こけている間は操作不能
	if (m_isFalling)
	{
		m_fallAnimTimer++;
		if (m_fallAnimTimer >= m_fallAnimInterval)
		{
			m_fallAnimTimer = 0;
			m_fallAnimFrame++;
			if (m_fallAnimFrame > 8) // 6,7,8 の3枚が終わったら復帰
			{
				m_isFalling = false;
				m_fallAnimFrame = 6;
			}
		}
		// 毎フレーム更新
		UpdateDust();

		return; // 他の処理を止める
	}

	// ---------- 移動やタックルの処理 ----------
	int inputX = 0;
	int inputY = 0;
	if (CheckHitKey(KEY_INPUT_LEFT) || CheckHitKey(KEY_INPUT_A))  inputX = -1;
	if (CheckHitKey(KEY_INPUT_RIGHT) || CheckHitKey(KEY_INPUT_D)) inputX = 1;
	if (CheckHitKey(KEY_INPUT_UP) || CheckHitKey(KEY_INPUT_W))    inputY = -1;
	if (CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_S))  inputY = 1;

	// SP点滅管理
	if (m_canUseSpecial) m_spBlinkTimer++;
	else m_spBlinkTimer = 0;

	// ---------- タックル開始 ----------
	if (!m_isTackling && m_tackleCooldownTimer <= 0 && CheckHitKey(KEY_INPUT_SPACE))
	{
		if (inputX != 0 || inputY != 0)
		{
			m_isTackling = true;
			m_tackleTimer = 0;
			m_tackleSpeed = m_initialTackleSpeed;

			// 方向ベクトル
			float len = std::sqrt(static_cast<float>(inputX * inputX + inputY * inputY));
			float dirX = static_cast<float>(inputX) / len;
			float dirY = static_cast<float>(inputY) / len;

			m_angle = std::atan2(-dirY, dirX);

			m_tackleCooldownTimer = m_tackleCooldown;
			PlaySoundMem(m_seTackle, DX_PLAYTYPE_BACK);
		}
	}

	// 画面外制限
	if (m_x < 0) m_x = 0;
	if (m_x > Screen::WIDTH - m_size) m_x = Screen::WIDTH - m_size;
	if (m_y < 0) m_y = 0;
	if (m_y > Screen::HEIGHT - m_size) m_y = Screen::HEIGHT - m_size;

	// タックル中
	if (m_isTackling)
	{
		m_x += std::cos(m_angle) * m_tackleSpeed;
		m_y -= std::sin(m_angle) * m_tackleSpeed;

		// 残像生成（スピードがある間だけ）
		if (m_tackleSpeed > 10.0f) // 閾値は調整可
		{
			m_afterImageTimer++;
			if (m_afterImageTimer >= m_afterImageInterval)
			{
				m_afterImageTimer = 0;
				for (int i = 0; i < AFTERIMAGE_MAX; i++)
				{
					if (!m_afterImages[i].active)
					{
						m_afterImages[i].x = m_x;
						m_afterImages[i].y = m_y;
						m_afterImages[i].angle = m_angle;
						m_afterImages[i].alpha = 200;
						m_afterImages[i].active = true;
						break;
					}
				}
			}
		}

		// 残像の透明度を減らす
		for (int i = 0; i < AFTERIMAGE_MAX; i++)
		{
			if (m_afterImages[i].active)
			{
				m_afterImages[i].alpha -= 20;
				if (m_afterImages[i].alpha <= 0)
					m_afterImages[i].active = false;
			}
		}

		// アニメーション
		m_tackleAnimTimer++;
		if (m_tackleAnimTimer >= m_tackleAnimInterval)
		{
			m_tackleAnimTimer = 0;
			m_tackleFrame = (m_tackleFrame + 1) % 3 + 3;
		}

		// 摩擦
		m_tackleSpeed *= m_friction;
		if (m_tackleSpeed < 1.0f)
		{
			m_isTackling = false;
			m_tackleFrame = 0;
		}

		return;
	}

	// ---------- ダメージ ----------
	if (m_isDamaged)
	{
		m_damageEffectTimer--;
		if (m_damageEffectTimer <= 0) m_isDamaged = false;
	}

	// ---------- 通常移動 ----------
	if (inputX != 0 || inputY != 0)
	{
		m_angle = std::atan2(-inputY, inputX);
		m_x += std::cos(m_angle) * m_speed;
		m_y -= std::sin(m_angle) * m_speed;

		m_animationTimer++;
		if (m_animationTimer >= m_animationInterval)
		{
			m_animationTimer = 0;
			m_currentFrame = (m_currentFrame + 1) % 3;
		}
	}
	else
	{
		m_currentFrame = 0;
	}

	// クールダウン
	if (m_tackleCooldownTimer > 0) m_tackleCooldownTimer--;
}

// 描画処理
void Player::Render()
{
	// 残像を描画
	for (int i = 0; i < AFTERIMAGE_MAX; i++)
	{
		if (m_afterImages[i].active)
		{
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_afterImages[i].alpha);
			DrawGraph((int)m_afterImages[i].x, (int)m_afterImages[i].y, m_ghPlayer[m_tackleFrame], TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}

	// 必殺技ゲージ描画
	DrawGraph(670, 30, m_ghSPBar, TRUE); // 背景バー（固定）

	// 点滅色
	int barColor = GetColor(255, 255, 0); // 黄色

	// 点滅処理
	if (m_canUseSpecial)
	{
		// 点滅間隔ごとに色切替
		if ((m_spBlinkTimer / m_spBlinkInterval) % 2 == 0)
			barColor = GetColor(255, 255, 255); // 白に切り替え
	}

	// 緑バーではなく黄色バーを描画
	DrawBox(700, 30, 700 + (m_specialGauge * 2), 50, barColor, TRUE);

	// 枠は白固定
	DrawBox(700, 30, 900, 50, GetColor(255, 255, 255), FALSE);

	// ダメージ時の赤フラッシュ
	if (m_isDamaged)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);
		DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(255, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}

	// こけたときの描画
	if (m_isFalling)
	{
		DrawGraph((int)m_x, (int)m_y, m_ghPlayer[m_fallAnimFrame], TRUE);
		// 砂埃の描画
		RenderDust();
		return; // こけている間は他の描画しない
	}

	// プレイヤー本体
	if (!m_cutinNow)
	{
		if (!m_isTackling)
			DrawGraph((int)m_x, (int)m_y, m_ghPlayer[m_currentFrame], TRUE);
		else
			DrawGraph((int)m_x, (int)m_y, m_ghPlayer[m_tackleFrame], TRUE);
	}
}


// 終了処理
void Player::Finalize()
{
	DeleteSoundMem(m_seDamage);
	DeleteSoundMem(m_seTackle);
}

// 境界ボックスを取得する関数
RECT Player::GetBoundingBox() const
{
	RECT rect{};

	rect.left = m_x;
	rect.right = m_x + m_size;
	rect.top = m_y;
	rect.bottom = m_y + m_size;

	return rect;
}

// ダメージを受ける
void Player::TakeDamage(int amount)
{
	PlaySoundMem(m_seDamage, DX_PLAYTYPE_BACK);
	m_hp -= amount;

	// ダメージ演出ON（フラグとタイマーセット）
	m_isDamaged = true;
	m_damageEffectTimer = 5; // 表示フレーム数（例: 5フレームだけ表示）
}

// HPをセットする
void Player::AddHP(int hp)
{
	m_hp += hp;
	if(m_hp > 100)
	{
		m_hp = 100;
	}
}

// スコアを追加
void Player::AddScore(int amount)
{
	m_score += amount;
}

// 必殺ゲージの加算
void Player::AddSpecialGauge(int amount)
{
	if (m_specialGauge < 100)
	{
		m_specialGauge += amount;
		if (m_specialGauge >= 100)
		{
			m_specialGauge = 100;
			m_canUseSpecial = true;
		}
	}
}
// 必殺リセット
void Player::ResetSpecial()
{
	m_canUseSpecial = false;
	m_specialGauge = 0;
	m_usedSpecialEffect = true;
}

// 外部から座標をセット
void Player::SetPosition(float x, float y)
{
	m_x = x;
	m_y = y;
}

// 必殺中かどうかの変更
void Player::SetUsingSpecial(bool flg)
{
	m_UsingSpecial = flg;
}

void Player::Fall()
{
	if (m_isFalling) return; // すでに転んでいれば無視

	m_isFalling = true;
	m_fallAnimFrame = 6;
	m_fallAnimTimer = 0;

	// 砂埃を複数発生
	for (int i = 0; i < 30; i++) {
		SpawnDust(m_x + m_size / 2, m_y + m_size); // プレイヤー足元
	}

	// タックル中なら中止
	if (m_isTackling)
	{
		m_isTackling = false;

		// 残像をリセット
		for (int i = 0; i < AFTERIMAGE_MAX; i++)
			m_afterImages[i].active = false;
		m_afterImageTimer = 0;
	}
}


void Player::SpawnDust(float x, float y)
{
	for (int i = 0; i < MAX_DUST; i++) {
		if (!m_dusts[i].active) {
			m_dusts[i].active = true;
			m_dusts[i].x = x;
			m_dusts[i].y = y;

			// ランダムな速度
			m_dusts[i].vx = (GetRand(200) - 100) / 50.0f; // -2.0 ～ +2.0
			m_dusts[i].vy = (GetRand(100)) / -50.0f;     // 上方向に -2.0 くらい

			m_dusts[i].radius = 10 + GetRand(10);        // 10～20 px
			m_dusts[i].alpha = 255;
			break;
		}
	}
}

void Player::UpdateDust()
{
	for (int i = 0; i < MAX_DUST; i++) {
		if (m_dusts[i].active) {
			m_dusts[i].x += m_dusts[i].vx;
			m_dusts[i].y += m_dusts[i].vy;

			// 徐々に小さく・透明に
			m_dusts[i].radius *= 0.95f;
			m_dusts[i].alpha -= 5;

			if (m_dusts[i].alpha <= 0 || m_dusts[i].radius < 1) {
				m_dusts[i].active = false;
			}
		}
	}
}

void Player::RenderDust()
{
	for (int i = 0; i < MAX_DUST; i++) {
		if (m_dusts[i].active) {
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_dusts[i].alpha);
			int color = GetColor(200, 200, 200); // 薄いグレー
			DrawCircle((int)m_dusts[i].x, (int)m_dusts[i].y, (int)m_dusts[i].radius, color, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}
}

void Player::SetCutin(bool cutin)
{
	m_cutinNow = cutin;
}


