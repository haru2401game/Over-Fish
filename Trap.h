#pragma once

#include "Player.h"
#include "BloodParticle.h"

class Trap
{
private:
    float m_x;
    float m_y;
    float m_size;
    bool m_isActive;

    int m_seHit;          // 罠に入った時の効果音
    int m_ghTrap;         // 罠画像

    Player* m_player;

public:
    // コンストラクタ
    Trap();

    // 初期化関数
    void Initialize();

    // 更新処理
    void Update();

    // 描画処理
    void Render();

    // 終了処理
    void Finalize();

    // 有効かどうか
    bool IsActive() const { return m_isActive; }

    // 魚を出現させる
    void Spawn();

    // 当たり判定ボックスを取得する関数
    RECT GetBoundingBox() const;

    // 当たったら
    void OnHit();

    // プレイヤー登録関数
    void SetPlayer(Player* pPlayer);

    // 魚画像登録関数
    void SetImage(int image);

    // 効果音登録関数
    void SetHitSound(int se);

    // 削除
    void Delete();
};

