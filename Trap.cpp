#include "Trap.h"
#include "Game/Screen.h"
#include <DxLib.h>
#include <cmath>

Trap::Trap()
	: m_x{ 0.0f }
	, m_y{ 0.0f }
	, m_size{ 50.0f }
	, m_isActive{ false }
	, m_seHit{}
	, m_ghTrap{}
	, m_player{}
{
}

// 初期化関数
void Trap::Initialize()
{
	m_isActive = true;
	m_x = 300.0f + static_cast<float>(GetRand(600));
	m_y = static_cast<float>(GetRand(Screen::HEIGHT - 50));
}

// 更新処理
void Trap::Update()
{
}

// 描画処理
void Trap::Render()
{
	// 罠の描画
	DrawGraph(m_x, m_y, m_ghTrap, TRUE);
}

// 終了処理
void Trap::Finalize()
{
}


void Trap::Spawn()
{
	Initialize();
}
// 境界ボックスを取得する関数
RECT Trap::GetBoundingBox() const
{
	RECT rect{};

	rect.left = m_x;
	rect.right = m_x + m_size;
	rect.top = m_y;
	rect.bottom = m_y + m_size;

	return rect;
}

void Trap::OnHit()
{
	OutputDebugString(L"Trap hit!\n"); // ← これで呼ばれたか確認
	m_player->Fall();
	m_isActive = false;
}


// プレイヤー登録関数
void Trap::SetPlayer(Player* pPlayer)
{
	m_player = pPlayer;
}

// 罠画像登録関数
void Trap::SetImage(int image)
{
	m_ghTrap = image;
}

// 効果音登録関数
void Trap::SetHitSound(int se)
{
	m_seHit = se;
}

void Trap::Delete()
{
	m_isActive = false;
}
