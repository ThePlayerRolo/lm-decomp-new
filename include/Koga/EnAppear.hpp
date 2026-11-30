#ifndef EN_APPEAR_HPP
#define EN_APPEAR_HPP

#include "Sato/EnemyStrategy.hpp"

class EnAppearAlpha : public EnemyStrategy {
public:
    EnAppearAlpha() { }

    /* 0x1C */ virtual void doBehavior();
    /* 0x20 */ virtual void doBehaviorInit();
};

#endif
