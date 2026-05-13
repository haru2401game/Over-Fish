#include "Fish.h"
#include "FishManager.h"
#include "Game/Screen.h"
#include <DxLib.h>
#include <cmath>

Fish::Fish()
	: m_x{ 0.0f }
	, m_y{ 0.0f }
	, m_size{ 64.0f }
	, m_speed{ 3.0f }
	, m_isActive{ false }
	, m_isAlive{ false }
	, m_seHit{}
	, m_ghFish{}
	, m_currentFrame{ 0 }
	, m_animationTimer{ 0 }
	, m_animationInterval{ 10 } // 10フレームごとに切り替え
	, m_deathTimer{ 0 }
	, m_deathDuration{ 30 }		// 30フレーム点滅
	, m_isHitPending{ false }   // 当たり判定を受けたが処理保留

	, m_player{}
	, m_manager{}
{
}

// 初期化関数
void Fish::Initialize()
{
	m_x = Screen::WIDTH;
	m_y = static_cast<float>(GetRand(Screen::HEIGHT - 64));

	for (int i = 0; i < BLOOD_MAX; i++)
	{
		m_blood[i].active = false;
	}
}

// 更新処理
void Fish::Update()
{
	// 生存中の処理
	if (m_isAlive)
	{
		m_x -= m_speed;

		// 通常アニメーション
		m_animationTimer++;
		if (m_animationTimer >= m_animationInterval)
		{
			m_animationTimer = 0;
			m_currentFrame = (m_currentFrame + 1) % 3;
		}
	}
	else if (!m_isAlive && m_isActive) // 死亡演出中
	{
		m_deathTimer++;

		// 死亡アニメーション（3,4,5）を順番に再生
		int deathAnimFrame = 3 + (m_deathTimer / m_animationInterval) % 3; // 3,4,5ループ

		// 点滅判定
		bool visible = ((m_deathTimer / 5) % 2 == 0); // 5フレームごとにON/OFF

		// 描画フレームを設定
		m_currentFrame = visible ? deathAnimFrame : -1;

		// アニメーション終了判定
		if (m_deathTimer >= m_deathDuration)
		{
			m_isActive = false;

			if (m_isHitPending)
			{
				if (m_manager)
				{
					m_manager->AddEnemyDefeated();
					m_manager->SpawnSlice(m_x, m_y);
				}
				m_isHitPending = false;
			}
		}
	}

	// 画面外に出たらプレイヤーにダメージ
	if (m_isAlive && m_x < 0)
	{
		m_player->TakeDamage(10);
		m_isActive = false;

		if (m_manager) {
			m_manager->AddEnemyDefeated();
		}
	}

	// 血しぶきアニメーション用
	for (int i = 0; i < BLOOD_MAX; i++)
	{
		if (m_blood[i].active)
		{
			m_blood[i].x += m_blood[i].vx;
			m_blood[i].y += m_blood[i].vy;
			m_blood[i].vy += 0.5f; // 重力
			m_blood[i].alpha -= 10;
			if (m_blood[i].alpha <= 0) m_blood[i].active = false;
		}
	}
}

// 描画処理
void Fish::Render()
{
	// 魚の描画
	if (m_currentFrame >= 0)
	{
		DrawGraph(m_x, m_y, m_ghFish[m_currentFrame], TRUE);
	}

	// 血しぶきの描画
	if (!m_player->GetUsingSpecial())
	{
		for (int i = 0; i < BLOOD_MAX; i++)
		{
			if (m_blood[i].active)
			{
				SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_blood[i].alpha);
				DrawBox((int)m_blood[i].x, (int)m_blood[i].y, (int)m_blood[i].x + 4, (int)m_blood[i].y + 4, GetColor(255, 0, 0), TRUE);
				SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			}
		}
	}
}

// 終了処理
void Fish::Finalize()
{
}


void Fish::Spawn()
{
	m_isActive = true;
	m_isAlive = true;
	Initialize();
}
// 境界ボックスを取得する関数
RECT Fish::GetBoundingBox() const
{
	RECT rect{};

	rect.left = m_x;
	rect.right = m_x + m_size;
	rect.top = m_y;
	rect.bottom = m_y + m_size;

	return rect;
}

void Fish::OnHit()
{
	if (m_player->GetTackle() && m_isAlive)
	{
		m_isAlive = false;
		m_animationTimer = 0;
		m_currentFrame = 0;
		m_deathTimer = 0;    // 死亡演出開始
		m_isHitPending = true;

		// 血しぶきエフェクト
		SpawnBlood();

		// 効果音
		PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
	}
}

void Fish::Kill()
{
	if (m_player->GetSpecial() && m_isAlive)
	{
		m_isAlive = false;
		m_animationTimer = 0;
		m_currentFrame = 0;
		m_deathTimer = 0;  // 死亡演出開始
		m_isHitPending = true;

		// 血しぶきエフェクト
		SpawnBlood();

		// 効果音
		PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
	}
}

// 魚登録関数
void Fish::SetImage(int* images)
{
	for (int i = 0; i < 6; i++)
	{
		m_ghFish[i] = images[i]; // 参照をコピー
	}
}

void Fish::Delete()
{
	m_isActive = false;
}

void Fish::SpawnBlood()
{
	for (int i = 0; i < BLOOD_MAX; i++)
	{
		if (!m_blood[i].active)
		{
			m_blood[i].x = m_x + m_size / 2.0f;
			m_blood[i].y = m_y + m_size / 2.0f;
			m_blood[i].vx = (float)(GetRand(30) - 15);
			m_blood[i].vy = (float)(-(GetRand(3) + 10));

			m_blood[i].alpha = 255;
			m_blood[i].active = true;
		}
	}
}
