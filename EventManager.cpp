#include "EventManager.h"
#include "Game/Screen.h"
#include <DxLib.h>

EventManager::EventManager()
    : m_pPlayer(nullptr)
    , m_eventTimer(0)
    , m_displayDuration(180)
    , m_active(false)
    , m_fontHandle(-1)
    , m_blinkTimer(0)
{
    m_boxWidth = Screen::WIDTH;
    m_boxHeight = 200;
    m_boxX = 0;
    m_boxY = Screen::HEIGHT - m_boxHeight;

    m_playerX = 100;
    m_playerY = Screen::HEIGHT - 150;
    m_playerScale = 5.0;

    m_fontHandle = CreateFontToHandle(L"HGP創英角ﾎﾟｯﾌﾟ体", 36, 10, DX_FONTTYPE_ANTIALIASING);
}

EventManager::~EventManager()
{
    if (m_fontHandle != -1)
    {
        DeleteFontToHandle(m_fontHandle);
        m_fontHandle = -1;
    }
}

void EventManager::Initialize(Player* player)
{
    m_pPlayer = player;
}

void EventManager::StartEvent(const std::wstring& message)
{
    m_message = message;
    m_eventTimer = 0;
    m_active = true;

    m_displayedChars = 0;
    m_charSpeed = 2;
    m_charTimer = 0;

    m_blinkTimer = 0; // リセット
}

void EventManager::Update()
{
    if (!m_active) return;

    m_eventTimer++;

    // 文字表示用タイマー
    if (m_displayedChars < (int)m_message.size())
    {
        m_charTimer++;
        if (m_charTimer >= m_charSpeed)
        {
            m_charTimer = 0;
            m_displayedChars++;
        }
    }

    // ▼ 点滅用タイマー（1秒周期）
    m_blinkTimer++;

    // キー入力処理
    if (CheckHitKey(KEY_INPUT_SPACE) || CheckHitKey(KEY_INPUT_RETURN))
    {
        if (m_displayedChars < (int)m_message.size())
        {
            m_displayedChars = (int)m_message.size();
        }
        else
        {
            m_active = false;
            m_eventTimer = 0;
        }
        return;
    }

    // 自動終了判定
    if (m_eventTimer > m_displayDuration && m_displayedChars >= (int)m_message.size())
    {
        m_active = false;
    }
}

void EventManager::Render()
{
    if (!m_active) return;

    DrawBox(m_boxX, m_boxY, m_boxX + m_boxWidth, m_boxY + m_boxHeight, GetColor(0, 0, 0), TRUE);
    DrawBox(m_boxX, m_boxY, m_boxX + m_boxWidth, m_boxY + m_boxHeight, GetColor(255, 255, 255), FALSE);

    if (m_pPlayer)
    {
        int ghPlayer = m_pPlayer->GetGraphHandle();
        DrawRotaGraph(m_playerX, m_playerY, m_playerScale, 0.0, ghPlayer, TRUE);
    }

    // メッセージ描画
    std::wstring displayedText = m_message.substr(0, m_displayedChars);
    int textX = m_boxX + 250;
    int textY = m_boxY + 50;

    DrawStringToHandle(
        textX,
        textY,
        displayedText.c_str(),
        GetColor(255, 255, 255),
        m_fontHandle
    );

    // ▼を表示するのは全文表示済みのときのみ
    if (m_displayedChars >= (int)m_message.size())
    {
        // 点滅（30フレームごとに切り替え）
        if ((m_blinkTimer / 30) % 2 == 0)
        {
            int textWidth = GetDrawStringWidthToHandle(displayedText.c_str(), (int)displayedText.size(), m_fontHandle);
            DrawStringToHandle(
                textX + textWidth + 10, // 文字のすぐ右にオフセットして描画
                textY,
                L"▼",
                GetColor(255, 255, 255),
                m_fontHandle
            );
        }
    }
}

bool EventManager::IsEventActive() const
{
    return m_active;
}
