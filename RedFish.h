#pragma once

#include "Player.h"
#include "BloodParticle.h"


// 前方宣言
class FishManager;

class RedFish
{
private:
    float m_x;
    float m_y;
    float m_size;
    float m_speed;
    bool m_isActive;
    int m_moveCycleTimer; // 移動と停止を切り替えるタイマー
    bool m_isMoving;      // 移動中か停止中か
    bool m_isAlive;

    int m_seHit;           // 魚が倒されたときの効果音
    int m_ghRedFish[6];    // 魚画像

    int m_currentFrame;    // 現在のフレーム番号
    int m_animationTimer;  // アニメーション切り替え用タイマー
    int m_animationInterval; // アニメーション速度（フレーム数）

    int m_deathTimer;      // 死亡演出用タイマー
    int m_deathDuration;   // 死亡演出の長さ（フレーム数）

    bool m_isHitPending;   // 当たり判定を受けた処理保留

    // 血しぶきエフェクト用
    static const int BLOOD_MAX = 100;
    BloodParticle m_blood[BLOOD_MAX];
    int m_bloodTimer = 0;
    int m_bloodDuration = 30; // 血しぶきが消えるまでのフレーム数

    Player* m_player;
    FishManager* m_manager; // ★ FishManager へのポインタ

public:
    // コンストラクタ
    RedFish();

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
    void SetPlayer(Player* pPlayer);

    // FishManager登録関数
    void SetManager(FishManager* manager) { m_manager = manager; }

    // 魚画像登録関数
    void SetImage(int* images);

    // 効果音登録関数
    void SetHitSound(int se);

    // 削除
    void Delete();

    // 血しぶき生成関数
    void SpawnBlood();
};
