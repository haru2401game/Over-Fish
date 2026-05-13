#include "Boss.h"
#include "Game/Screen.h"

// コンストラクタ
Boss::Boss()
	: m_x{ 0.0f }
	, m_y{ 0.0f }
	, m_size{ 300.0f }
	, m_speed{ 3.0f }
	, m_hp{ 500 }
	, m_invincibleTimer{ 0 }
	, m_invincibleDuration{ 60 }
	, m_isActive{ false }
	, m_isAlive{ false }
	, m_seHit{}
	, m_ghBoss{}
	, m_currentFrame{ 0 }
	, m_animationTimer{ 0 }
	, m_animationInterval{ 10 } // 10フレームごとに切り替え
	, m_isDamageAnimating{ false }
	, m_damageAnimFrame{ 0 }
	, m_deathTimer{ 0 }
	, m_deathDuration{ 30 }     // 30フレーム点滅
	, m_isVisible{ true }
    , m_state{}                 // 現在の状態
    , m_spawnScale{}            // 登場時の拡大縮小
    , m_spawnAlpha{}            // 登場時の透明度
    , m_spawnSpeed{}            // 演出用速度
    , m_spawnParticles{}        // 登場演出用パーティクル
    , m_pendingDamage{ 0 }      // 保留ダメージ
    , m_pPlayer{ nullptr }
{
    for (int i = 0; i < BLOOD_MAX; i++)
    {
        m_spawnParticles[i].active = false;
    }

}

// 初期化関数
void Boss::Initialize(Player* pPlayer)
{
	m_x = Screen::WIDTH - m_size;
	m_y = Screen::HEIGHT / 2 - m_size / 2;
	m_hp = 500;

    m_pPlayer = pPlayer;

	// 切られたSEを読み込む
	m_seHit = LoadSoundMem(L"Resources/Sounds/Hit.mp3");
	if (m_seHit == -1)
	{
		MessageBox(nullptr, L"Hit.mp3 の読み込みに失敗しました", L"エラー", MB_OK);
	}

	// ボス画像の読み込み（0～5）
	for (int i = 0; i < 6; i++)
	{
		wchar_t filePath[64];
		swprintf(filePath, 64, L"Resources/Textures/Boss%d.png", i);

		m_ghBoss[i] = LoadGraph(filePath);
		if (m_ghBoss[i] == -1)
		{
			wchar_t errorMsg[128];
			swprintf(errorMsg, 128, L"Boss%d.png の読み込みに失敗しました", i);
			MessageBox(nullptr, errorMsg, L"エラー", MB_OK);
		}
	}
}

// 更新処理
void Boss::Update()
{
    if (!m_isAlive) return;

    if (m_isAlive)
    {
        m_animationTimer++;
        if (m_animationTimer >= m_animationInterval)
        {
            m_animationTimer = 0;

            if (m_isDamageAnimating)
            {
                m_damageAnimFrame++;

                // ダメージアニメーションは Boss3 → Boss4 → Boss5
                if (m_damageAnimFrame < 3)
                {
                    m_currentFrame = 3 + m_damageAnimFrame;
                }
                else
                {
                    // 終了したら通常アニメーションに戻す
                    m_isDamageAnimating = false;
                    m_damageAnimFrame = 0;
                    m_currentFrame = 0;

                    // HPを減算
                    m_hp -= m_pendingDamage;
                    m_pendingDamage = 0;

                    // HPがゼロ以下なら死亡
                    if (m_hp <= 0)
                    {
                        m_isAlive = false;
                    }
                }
            }
            else
            {
                // 通常アニメーション (Boss0～2)
                m_currentFrame = (m_currentFrame + 1) % 3;
            }
        }

        // 点滅中の処理
        if (m_deathTimer > 0)
        {
            m_deathTimer--;

            // 点滅させる → 5フレームごとにON/OFF
            if ((m_deathTimer / 5) % 2 == 0)
            {
                m_isVisible = true;
            }
            else
            {
                m_isVisible = false;
            }

            if (m_deathTimer <= 0)
            {
                m_isVisible = true; // 終了後は表示に戻す
            }
        }
    }

    // 無敵時間カウントダウン
    if (m_invincibleTimer > 0)
    {
        m_invincibleTimer--;
    }

    // HPがゼロ以下なら死亡
    if (m_hp <= 0)
    {
        m_isAlive = false;
    }

    // 血しぶきエフェクトを動かす
    for (int i = 0; i < BLOOD_MAX; i++)
    {
        if (m_blood[i].active)
        {
            m_blood[i].x += m_blood[i].vx;
            m_blood[i].y += m_blood[i].vy;
            m_blood[i].vy += 0.5f;       // 重力
            m_blood[i].alpha -= 5;       // 徐々に透明に
            if (m_blood[i].alpha <= 0) m_blood[i].active = false;
        }
    }

    // 登場時エフェクトを動かす
    if (m_state == BossState::Spawning)
    {
        // パーティクル更新
        for (int i = 0; i < BLOOD_MAX; i++)
        {
            if (m_spawnParticles[i].active)
            {
                m_spawnParticles[i].x += m_spawnParticles[i].vx;
                m_spawnParticles[i].y += m_spawnParticles[i].vy;
                m_spawnParticles[i].vy += 0.2f;
                m_spawnParticles[i].alpha -= 4;
                if (m_spawnParticles[i].alpha <= 0) m_spawnParticles[i].active = false;
            }
        }

        // スケール・アルファ更新
        m_spawnScale += m_spawnSpeed;
        m_spawnAlpha += m_spawnSpeed * 2.0f;

        if (m_spawnScale >= 1.0f)
        {
            m_spawnScale = 1.0f;
            m_spawnAlpha = 1.0f;
            m_state = BossState::Alive;
        }
    }
    else if (!m_isAlive)
    {
        return;
    }

}

// 描画処理
void Boss::Render()
{
    if (!m_isActive) return;

    float drawScale = 1.0f;
    int alpha = 255;

    if (m_state == BossState::Spawning)
    {
        drawScale = m_spawnScale;
        alpha = (int)(m_spawnAlpha * 255.0f);
    }

    if (m_currentFrame >= 0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
        DrawExtendGraph(
            (int)(m_x - m_size / 2 * (drawScale - 1)),
            (int)(m_y - m_size / 2 * (drawScale - 1)),
            (int)(m_x + m_size * drawScale),
            (int)(m_y + m_size * drawScale),
            m_ghBoss[m_currentFrame],
            TRUE
        );
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    // 登場時エフェクト
    if (m_state == BossState::Spawning)
    {
        for (int i = 0; i < BLOOD_MAX; i++)
        {
            if (m_spawnParticles[i].active)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_spawnParticles[i].alpha);
                DrawBox(
                    (int)m_spawnParticles[i].x,
                    (int)m_spawnParticles[i].y,
                    (int)m_spawnParticles[i].x + 8,
                    (int)m_spawnParticles[i].y + 8,
                    GetColor(0, 0, 0),
                    TRUE
                );
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            }
        }
    }


    if (m_state == BossState::Alive && !m_pPlayer->GetUsingSpecial())
    {
        // 血しぶきエフェクトを描画
        for (int i = 0; i < BLOOD_MAX; i++)
        {
            if (m_blood[i].active)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_blood[i].alpha);
                DrawBox((int)m_blood[i].x, (int)m_blood[i].y, (int)m_blood[i].x + 8, (int)m_blood[i].y + 8, GetColor(255, 0, 0), TRUE);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            }
        }

        // ゲージ本体
        DrawBox(Screen::WIDTH - 300, Screen::HEIGHT / 2 + m_size / 2, Screen::WIDTH - 300 + (m_hp * 1), Screen::HEIGHT / 2 + m_size / 2 + 20, GetColor(255, 0, 0), TRUE);
        // ゲージ枠
        DrawBox(Screen::WIDTH - 300, Screen::HEIGHT / 2 + m_size / 2, Screen::WIDTH, Screen::HEIGHT / 2 + m_size / 2 + 20, GetColor(255, 255, 255), FALSE);
    }
}

// 終了処理
void Boss::Finalize()
{
}

// 境界ボックスを取得する関数
RECT Boss::GetBoundingBox() const
{
	RECT rect{};

	rect.left = (LONG)m_x;
	rect.right = (LONG)(m_x + m_size);
	rect.top = (LONG)m_y;
	rect.bottom = (LONG)(m_y + m_size);

	return rect;
}

// ボスを出現させる
void Boss::Spawn(Player* pPlayer)
{
    m_isActive = true;
    m_isAlive = true;
    Initialize(pPlayer);

    m_state = BossState::Spawning;
    m_spawnScale = 0.0f;
    m_spawnAlpha = 0.0f;
    m_spawnSpeed = 0.05f;

    SpawnSpawnEffect(); // 登場時パーティクル生成
}



// ダメージ処理
void Boss::OnHit()
{
    if (m_invincibleTimer <= 0 && m_isAlive)
    {
        m_pendingDamage = 10;
        m_invincibleTimer = m_invincibleDuration;

        // ダメージアニメーション開始
        m_isDamageAnimating = true;
        m_damageAnimFrame = -1;  // 最初に Boss3 から始める
        m_animationTimer = 0;

        // 点滅開始
        m_deathTimer = m_deathDuration;
        m_isVisible = true;

        // 血しぶき生成
        SpawnBlood();

        PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
    }
}

void Boss::Kill()
{
	if (m_invincibleTimer <= 0 && m_isAlive)
	{
        m_pendingDamage = 50;
		m_invincibleTimer = m_invincibleDuration;

        // ダメージアニメーション開始
        m_isDamageAnimating = true;
        m_damageAnimFrame = -1;  // 最初に Boss3 から始める
        m_animationTimer = 0;

        // 点滅開始
        m_deathTimer = m_deathDuration;
        m_isVisible = true;

        // 血しぶき生成
        SpawnBlood();

        PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
	}
}

// ダメージを受けたときに呼ぶ
void Boss::SpawnBlood()
{
    for (int i = 0; i < BLOOD_MAX; i++)
    {
        if (!m_blood[i].active)
        {
            m_blood[i].x = m_x + m_size / 2.0f + (float)(GetRand((int)m_size) - m_size / 2);
            m_blood[i].y = m_y + m_size / 2.0f + (float)(GetRand((int)m_size / 2) - m_size / 4);
            m_blood[i].vx = (float)(GetRand(30) - 20);  // 大きく飛び散る
            m_blood[i].vy = (float)(-GetRand(10));      // 上方向に飛ばす
            m_blood[i].alpha = 255;
            m_blood[i].active = true;
        }
    }
}

// 登場時エフェクト
void Boss::SpawnSpawnEffect()
{
    for (int i = 0; i < BLOOD_MAX; i++)
    {
        if (!m_spawnParticles[i].active)
        {
            m_spawnParticles[i].x = m_x + m_size / 2.0f + (float)(GetRand((int)m_size) - m_size / 2);
            m_spawnParticles[i].y = m_y + m_size / 2.0f + (float)(GetRand((int)m_size) - m_size / 2);
            m_spawnParticles[i].vx = (float)(GetRand(20) - 10); // 左右にランダム
            m_spawnParticles[i].vy = (float)(-GetRand(10));      // 上方向に飛ばす
            m_spawnParticles[i].alpha = 255;
            m_spawnParticles[i].active = true;
        }
    }
}


