// EventManager.h
#pragma once
#include <DxLib.h>
#include <string>
#include "Player.h"

class EventManager
{
private:
    Player* m_pPlayer;

    std::wstring m_message;    // 表示するセリフ
    int m_eventTimer;          // 経過フレーム
    int m_displayDuration;     // 表示時間
    int m_displayedChars;         // 現在表示している文字数
    int m_charSpeed;              // 1文字増えるまでのフレーム数
    int m_charTimer;              // 文字表示用カウンタ

    int m_boxX, m_boxY;        // テキストボックス位置
    int m_boxWidth, m_boxHeight;

    int m_playerX, m_playerY;  // プレイヤー描画位置
    int m_playerScale;          // 拡大率
    bool m_active;             // イベント中か

    int m_fontHandle;          // フォントハンドル
    int m_blinkTimer;

public:
    EventManager();
    ~EventManager();

    void Initialize(Player* player);
    void StartEvent(const std::wstring& message); // イベント開始
    void Update();
    void Render();
    bool IsEventActive() const; // イベント中か
};
