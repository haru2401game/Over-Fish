#pragma once

#include "Player.h"

// 前方宣言で循環参照回避
class FishManager;

// 状態
enum class SliceState
{
    Drop,       // 落下中
    Effect,     // 取得後のエフェクト再生中
    Inactive    // 無効
};

class Slice
{
private:

    float m_x;
    float m_y;
    float m_baseY;
    float m_velY;

    // エフェクト用
    SliceState m_state{ SliceState::Inactive };
    float m_effectRadius{ 0.0f };
    int m_effectAlpha{ 0 };

    float m_size;

    bool m_isActive;    // 有効かどうか

    int m_lifetime;     // 残り生存時間
    int m_blinkTimer;   // 点滅用のカウンタ
    bool m_visible;     // 今フレーム表示するかどうか

    int m_ghSlice;
    int m_seGet;

    Player* m_player;
    FishManager* m_manager;

public:

    // コンストラクタ
    Slice();

    // 初期化処理
    void Initialize(float x, float y);

    // 更新処理
    void Update();

    // 描画処理
    void Render();

    // 終了処理
    void Finalize();

    // ドロップ呼び出し
    void Spawn(float x, float y);

    // 当たり判定ボックスを取得する関数
    RECT GetBoundingBox() const;

    // プレイヤー登録関数
    void SetPlayer(Player* pPlayer) { m_player = pPlayer; }

    // FishManager登録関数
    void SetManager(FishManager* manager) { m_manager = manager; }

    // 切り身画像登録関数
    void SetImage(int image) { m_ghSlice = image; }

    // 効果音登録関数
    void SetGetSound(int se) { m_seGet = se; }

    // アクティブかどうか
    bool IsActive() const { return m_isActive; }

    // 切り身獲得
    void GetSlice();

    // オブジェクト削除
    void Delete();
};