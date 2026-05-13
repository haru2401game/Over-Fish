#pragma once

#include "Player.h"
#include "BloodParticle.h"


// 前方宣言で循環参照回避
class FishManager;

class Fish
{
private:
    float m_x;
    float m_y;
    float m_size;
    float m_speed;
    bool m_isActive;
    bool m_isAlive;

    int m_seHit;           // 魚が倒されたときの効果音
    int m_ghFish[6];       // 魚画像

    int m_currentFrame;    // 現在のフレーム番号
    int m_animationTimer;  // アニメーション切り替え用タイマー
    int m_animationInterval; // アニメーション速度

    int m_deathTimer;      // 死亡演出用タイマー
    int m_deathDuration;   // 死亡演出の長さ

    bool m_isHitPending;   // 当たり判定を受けた処理保留

    // 血しぶきエフェクト用
    static const int BLOOD_MAX = 100;
    BloodParticle m_blood[BLOOD_MAX];
    int m_bloodTimer = 0;
    int m_bloodDuration = 30; // 血しぶきが消えるまでのフレーム数

    Player* m_player;
    FishManager* m_manager;

public:
    // コンストラクタ
    Fish();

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

    // 必殺
    void Kill();

    // プレイヤー登録関数
    void SetPlayer(Player* pPlayer) { m_player = pPlayer; }

    // FishManager登録関数
    void SetManager(FishManager* manager) { m_manager = manager; }

    // 魚画像登録関数
    void SetImage(int* images);

    // 効果音登録関数
    void SetHitSound(int se) { m_seHit = se; }

    // 削除
    void Delete();

    // 血しぶき生成関数
    void SpawnBlood();
};
