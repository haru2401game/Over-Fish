#pragma once

struct BloodParticle
{
    float x, y;      // 位置
    float vx, vy;    // 速度
    int alpha;       // 透明度
    bool active;     // 有効フラグ
};
