#pragma once

#include "BloodParticle.h"
#include "Player.h"

enum class BossState
{
    Hidden,
    Spawning,   // 登場演出中
    Alive,
    Dead
};

struct Particle
{
    float x, y;
    float vx, vy;
    int alpha;
    bool active;
};

class Boss
{
private:

    float m_x;
    float m_y;
    float m_size;
    float m_speed;
    int m_hp;
    bool m_isActive;
    bool m_isAlive;

    int m_invincibleTimer;   // 無敵時間の残りフレーム数
    int m_invincibleDuration; // 無敵時間の長さ

    int m_seHit;           // ボスが倒されたときの効果音
    int m_ghBoss[6];       // ボス画像

    int m_currentFrame;    // 現在のフレーム番号
    int m_animationTimer;  // アニメーション切り替え用タイマー
    int m_animationInterval; // アニメーション速度（フレーム数）

    bool m_isDamageAnimating;  // ダメージアニメーション中かどうか
    int  m_damageAnimFrame;    // ダメージアニメーションの進行度 (0→1→2)
    int m_deathTimer;      // 死亡演出用タイマー
    int m_deathDuration;   // 死亡演出の長さ（フレーム数）
    bool m_isVisible;

    // 血しぶきエフェクト用
    static const int BLOOD_MAX = 150;   // 魚より多めで派手
    BloodParticle m_blood[BLOOD_MAX];
    int m_bloodDuration = 60;           // 血しぶきが消えるまでのフレーム数

    // 登場時演出用
    BossState m_state;          // 現在の状態
    float m_spawnScale;         // 登場時の拡大縮小
    float m_spawnAlpha;         // 登場時の透明度
    float m_spawnSpeed;         // 演出用速度
    Particle m_spawnParticles[BLOOD_MAX];  // 登場演出用パーティクル

    int m_pendingDamage;  // 保留中のダメージ量

    Player* m_pPlayer;

public:

    // コンストラクタ
    Boss();

    // 初期化関数
    void Initialize(Player* pPlayer);

    // 更新処理
    void Update();

    // 描画処理
    void Render();

    // 終了処理
    void Finalize();

    // 有効かどうか
    bool IsActive() const { return m_isActive; }

    // 当たり判定ボックスを取得する関数
    RECT GetBoundingBox() const;

    // ボスを出現させる
    void Spawn(Player* pPlayer);

    // 当たったら
    void OnHit();

    // 必殺
    void Kill();

    // 血しぶき生成関数
    void SpawnBlood();

    // 登場時エフェクト
    void SpawnSpawnEffect();

    int GetHP() const { return m_hp; }
};