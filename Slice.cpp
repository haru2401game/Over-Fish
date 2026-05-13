#include "Slice.h"
#include <DxLib.h>

// コンストラクタ
Slice::Slice()
    : m_x{ 0.0f }
    , m_y{ 0.0f }
    , m_baseY{ 0.0f }
    , m_velY{ 0.0f }
    , m_size{ 50.0f }
    , m_isActive{ false }
    , m_ghSlice{ -1 }
    , m_seGet{ -1 }
    , m_lifetime{ 0 }
    , m_blinkTimer{ 0 }
    , m_visible{ false }
    , m_player{}
    , m_manager{}
    , m_state{ SliceState::Inactive }
    , m_effectRadius{ 0.0f }
    , m_effectAlpha{ 0 }
{
}

// 初期化処理
void Slice::Initialize(float x, float y)
{
    m_x = x;
    m_baseY = y;

    m_y = y + 1.0f;   // 少し下からふわっと
    m_velY = -6.0f;   // 初速

    m_isActive = true;
    m_lifetime = 180;
    m_blinkTimer = 0;
    m_visible = true;

    m_state = SliceState::Drop;
}

// 更新処理
void Slice::Update()
{
    if (!m_isActive) return;

    switch (m_state)
    {
    case SliceState::Drop:
        // --- ふわっと浮いて落ちる ---
        m_velY += 0.5f;
        m_y += m_velY;
        if (m_y >= m_baseY)
        {
            m_y = m_baseY;
            m_velY = 0.0f;
        }

        // --- 寿命 ---
        m_lifetime--;
        if (m_lifetime <= 0)
        {
            m_state = SliceState::Inactive;
            m_isActive = false;
            return;
        }

        // --- 点滅 ---
        if (m_lifetime < 60)
        {
            m_blinkTimer++;
            m_visible = (m_blinkTimer % 10 < 5);
        }
        else
        {
            m_visible = true;
        }
        break;

    case SliceState::Effect:
        if (m_effectAlpha == 255) {
            // 初期フレームは加速
            m_effectRadius += 20.0f;
            m_effectAlpha -= 20;
        }
        else {
            m_effectRadius += 4.0f;
            m_effectAlpha -= 5;
        }
        if (m_effectAlpha <= 0) {
            m_state = SliceState::Inactive;
            m_isActive = false;
        }
        break;


    case SliceState::Inactive:
        m_isActive = false;
        break;
    }
}

// 描画処理
void Slice::Render()
{
    if (!m_isActive) return;

    switch (m_state)
    {
    case SliceState::Drop:
        if (!m_visible) return;
        if (m_ghSlice != -1)
        {
            DrawGraph(static_cast<int>(m_x), static_cast<int>(m_y), m_ghSlice, true);
        }
        break;

    case SliceState::Effect:
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_effectAlpha);
        for (int i = 0; i < 8; i++) {
            float angle = DX_TWO_PI / 8 * i;
            int cx = static_cast<int>(m_x + m_size / 2);
            int cy = static_cast<int>(m_y + m_size / 2);
            int px = static_cast<int>(cx + cosf(angle) * m_effectRadius);
            int py = static_cast<int>(cy + sinf(angle) * m_effectRadius);
            DrawBox(px - 2, py - 2, px + 2, py + 2, GetColor(255, 255, 0), TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        break;

    default:
        break;
    }
}

// 終了処理
void Slice::Finalize()
{
    if (m_seGet != -1)
    {
        DeleteSoundMem(m_seGet);
    }
}

// ドロップ呼び出し
void Slice::Spawn(float x, float y)
{
    Initialize(x, y);
}

// 当たり判定ボックス
RECT Slice::GetBoundingBox() const
{
    RECT rect{};
    rect.left = static_cast<LONG>(m_x);
    rect.right = static_cast<LONG>(m_x + m_size);
    rect.top = static_cast<LONG>(m_y);
    rect.bottom = static_cast<LONG>(m_y + m_size);
    return rect;
}

// 切り身獲得
void Slice::GetSlice()
{
    if (m_state == SliceState::Drop)
    {
        PlaySoundMem(m_seGet, DX_PLAYTYPE_BACK);
        // --- エフェクト開始 ---
        m_effectRadius = 4.0f;
        m_effectAlpha = 255;

        m_x = static_cast<float>(m_x);
        m_y = static_cast<float>(m_y);
        m_state = SliceState::Effect;
        if (m_player)
        {
            m_player->AddScore(10);
            m_player->AddSpecialGauge(20);
        }
    }
}

// 削除
void Slice::Delete()
{
    m_isActive = false;
}
