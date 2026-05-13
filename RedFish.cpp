#include "RedFish.h"
#include "FishManager.h"
#include "Game/Screen.h"
#include <DxLib.h>

RedFish::RedFish()
    : m_x(0), m_y(0), m_size(64), m_speed(6),
    m_isActive(false), m_isAlive(false),
    m_currentFrame(0), m_animationTimer(0), m_animationInterval(10),
    m_deathTimer(0), m_deathDuration(30),
    m_isHitPending(false),
    m_player(nullptr), m_manager(nullptr),
    m_isMoving(true),       // 初期値を true に設定
    m_moveCycleTimer(0)     // タイマーも初期化
{
    for (int i = 0; i < BLOOD_MAX; i++)
        m_blood[i].active = false;
}

void RedFish::Initialize()
{
    m_x = Screen::WIDTH;
    m_y = static_cast<float>(GetRand(Screen::HEIGHT - 64));
    m_isAlive = true;
    m_isActive = true;
    m_currentFrame = 0;
    m_animationTimer = 0;
    m_deathTimer = 0;
    m_isHitPending = false;

    // 止まる/動く切り替え用も初期化
    m_isMoving = true;
    m_moveCycleTimer = 0;

    for (int i = 0; i < BLOOD_MAX; i++)
        m_blood[i].active = false;
}


void RedFish::Update()
{
    if (!m_isActive) return;

    if (m_isAlive)
    {
        // 移動ステート切り替え（60フレーム＝約1秒）
        m_moveCycleTimer++;
        if (m_moveCycleTimer >= 60)
        {
            m_moveCycleTimer = 0;
            m_isMoving = !m_isMoving;
        }

        if (m_isMoving)
        {
            // 動いているときのみ位置を更新
            m_x -= m_speed;

            // 通常アニメーション（0,1,2）
            m_animationTimer++;
            if (m_animationTimer >= m_animationInterval)
            {
                m_animationTimer = 0;
                m_currentFrame = (m_currentFrame + 1) % 3;
            }
        }
        else
        {
            // 停止中はフレーム固定
            m_currentFrame = 0;
            m_animationTimer = 0;
        }
    }
    else
    {
        // 死亡演出（点滅 + 3,4,5フレーム）
        m_deathTimer++;
        int deathFrame = 3 + (m_deathTimer / m_animationInterval) % 3;
        bool visible = ((m_deathTimer / 5) % 2 == 0);
        m_currentFrame = visible ? deathFrame : -1;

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

    // 画面外チェック（生存中かつ移動中のみ）
    if (m_isAlive && m_isMoving && m_x < 0)
    {
        if (m_player) m_player->TakeDamage(10);
        m_isActive = false;
        if (m_manager) m_manager->AddEnemyDefeated();
    }

    // 血しぶき更新（死亡演出中も動かす）
    for (int i = 0; i < BLOOD_MAX; i++)
    {
        if (m_blood[i].active)
        {
            m_blood[i].x += m_blood[i].vx;
            m_blood[i].y += m_blood[i].vy;
            m_blood[i].vy += 0.5f;
            m_blood[i].alpha -= 10;
            if (m_blood[i].alpha <= 0) m_blood[i].active = false;
        }
    }
}

void RedFish::Render()
{
    if (m_currentFrame >= 0)
        DrawGraph(m_x, m_y, m_ghRedFish[m_currentFrame], TRUE);

    if (!m_player->GetUsingSpecial())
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

void RedFish::Finalize()
{
    DeleteSoundMem(m_seHit);
}

void RedFish::Spawn()
{
    Initialize();
}

RECT RedFish::GetBoundingBox() const
{
    RECT rect;
    rect.left = m_x;
    rect.right = m_x + m_size;
    rect.top = m_y;
    rect.bottom = m_y + m_size;
    return rect;
}

void RedFish::OnHit()
{
    if (m_player && m_player->GetTackle() && m_isAlive)
    {
        m_isAlive = false;
        m_animationTimer = 0;
        m_deathTimer = 0;
        m_isHitPending = true;

        SpawnBlood();
        PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
    }
}

void RedFish::Kill()
{
    if (m_player && m_player->GetSpecial() && m_isAlive)
    {
        m_isAlive = false;
        m_animationTimer = 0;
        m_deathTimer = 0;
        m_isHitPending = true;

        SpawnBlood();
        PlaySoundMem(m_seHit, DX_PLAYTYPE_BACK);
    }
}

void RedFish::SetPlayer(Player* pPlayer) { m_player = pPlayer; }

void RedFish::SetImage(int* images)
{
    for (int i = 0; i < 6; i++)
        m_ghRedFish[i] = images[i];
}

void RedFish::SetHitSound(int se) { m_seHit = se; }

void RedFish::Delete() { m_isActive = false; }

void RedFish::SpawnBlood()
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
