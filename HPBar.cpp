#include "HPBar.h"
#include "Game/Screen.h"

// コンストラクタ
Bar::Bar()
    : m_x{ 700.0f }
    , m_y{ 5.0f }
    , m_maxHp{}
    , m_hp{}
    , m_ghHPBar{}
    , m_blinkTimer{ 0 }   // 点滅用カウンタ
{
}

// 初期化関数
void Bar::Initialize(float hp)
{
    m_maxHp = hp;
    m_hp = m_maxHp;
    m_blinkTimer = 0;

    // HPバーアイコンを読み込む
    m_ghHPBar = LoadGraph(L"Resources/Textures/HPBar.png");
    if (m_ghHPBar == -1)
    {
        MessageBox(nullptr, L"HPBar.png の読み込みに失敗しました", L"エラー", MB_OK);
    }
}

// 更新処理
void Bar::Update(float hp)
{
    m_hp = hp;
    if (m_hp < 0) m_hp = 0;

    // 常にカウンタ進める
    m_blinkTimer++;
    if (m_blinkTimer >= 3600) m_blinkTimer = 0; // 適当にオーバーフロー防止
}

// 描画処理
void Bar::Render()
{
    // HPアイコン
    DrawGraph(static_cast<int>(m_x) - 30, 0, m_ghHPBar, TRUE);

    // バー本体
    int barColor = GetColor(0, 255, 0);
    DrawBox(
        static_cast<int>(m_x),
        static_cast<int>(m_y),
        static_cast<int>(m_x + (BAR_WIDTH * (m_hp / m_maxHp))),
        static_cast<int>(m_y + BAR_HEIGHT),
        barColor,
        TRUE
    );

    // バー枠
    DrawBox(
        static_cast<int>(m_x),
        static_cast<int>(m_y),
        static_cast<int>(m_x + BAR_WIDTH),
        static_cast<int>(m_y + BAR_HEIGHT),
        GetColor(255, 255, 255),
        FALSE
    );

    // --------------------------
    // 瀕死時の画面フェード
    // --------------------------
    if (m_hp / m_maxHp <= 0.2f)
    {
        // 1秒間隔でサイン波（60FPS想定）
        float t = (m_blinkTimer % 60) / 60.0f;
        float wave = std::sin(t * 2.0f * 3.14159f); // -1 ～ +1
        int alpha = static_cast<int>((wave + 1.0f) * 25.0f); // 0 ～ 100

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
        DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, GetColor(255, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }
}


// 終了処理
void Bar::Finalize()
{
}
