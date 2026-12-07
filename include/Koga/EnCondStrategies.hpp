#ifndef ENCOND_STRATEGIES_HPP
#define ENCOND_STRATEGIES_HPP

#include "Sato/EnemyStrategy.hpp"

enum CondTypes {
    /* 0x00 */ COND_TRUE,
    /* 0x01 */ COND_FIND_PLAYER_ON_RAIL,
    /* 0x02 */ COND_TRUE_2,
    /* 0x03 */ COND_ENEMY_DIE,
    /* 0x04 */ COND_CHECK_TIME,
    /* 0x05 */ COND_TRUE_5,
    /* 0x06 */ COND_FIND_PLAYER_FAR,
    /* 0x07 */ COND_FIND_PLAYER_NEAR,
    /* 0x08 */ COND_FIND_PLAYER_INF,
    /* 0x09 */ COND_CANDLE_ALL_ON,
    /* 0x0A */ COND_CANDLE_ALL_OFF,
    /* 0x0B */ COND_START_FROM_SCRIPT,
    /* 0x0C */ COND_WATER_ALL_OFF,
    /* 0x0D */ COND_LIGHT_ON,
    /* 0x0E */ COND_ENEMY_GROUP_DIE,
    /* 0x0F */ COND_IN_SAME_ROOM,
    /* 0x10 */ COND_NOT_COMPLETE,
    /* 0x11 */ COND_ACCESS,
    /* 0x12 */ COND_EVENT_FLAG_ON,
    /* 0x13 */ COND_EVENT_FLAG_OFF,
};

class CondAlwaysTrue : public EnemyStrategy {
public:
    CondAlwaysTrue() { }

    /* 0x1C */ virtual void doBehavior() { setNextState(STRAT_STATE_100); }
};

class EnCondStrategies {
public:
    EnCondStrategies() : mCurStrategy(nullptr) {
    }

    EnemyStrategy* setCurrentStategy(CondTypes condType);

    /* 0x00 */ u8 _0[0x40];
    /* 0x40 */ EnemyStrategy* mCurStrategy;

    /* 0x8 */ virtual ~EnCondStrategies();
};

#endif
