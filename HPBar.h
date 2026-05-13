#pragma once

class Bar
{
private:

	const int BAR_WIDTH = 200;
	const int BAR_HEIGHT = 20;

private:

	float m_x;
	float m_y;
	float m_maxHp;
	float m_hp;

	int m_ghHPBar;

	int m_blinkTimer;

public:

	// コンストラクタ
	Bar();

	// 初期化関数
	void Initialize(float hp);

	// 更新処理
	void Update(float hp);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};