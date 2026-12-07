#ifndef EN_APPEAR_HPP
#define EN_APPEAR_HPP

#include "Sato/EnemyStrategy.hpp"

enum AppearTypes {
    /* 0x0 */ APPEAR_0,
    /* 0x1 */ APPEAR_1,
    /* 0x2 */ APPEAR_2,
    /* 0x3 */ APPEAR_3,
    /* 0x4 */ APPEAR_4,
};

class EnAppearAlpha : public EnemyStrategy {
public:
    EnAppearAlpha() { }

    /* 0x1C */ virtual void doBehavior();
    /* 0x20 */ virtual void doBehaviorInit();
};

#endif
