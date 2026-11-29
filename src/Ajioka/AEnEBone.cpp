#include "Ajioka/AEnEBone.hpp"
#include "Unsorted/Character.hpp"
#include "Sato/EnZako.hpp"
#include "System/MathUtils.hpp"
#include "dolphin/mtx.h"
#include "System/ResetGX.hpp"

void fn_800F4374(EnZako*, s32, s32);

dummy_float_data()
enemies_float_data()

static EnemyStrategyState enemiesStates[3] = {
    {
        STRAT_STATE_0,
        (EnemyStrategyStateFn)&AEnEBone::state_0_Init,
        (EnemyStrategyStateFn)&AEnEBone::state_0_Behavior
    },

    {
        STRAT_STATE_1,
        (EnemyStrategyStateFn)&AEnEBone::state_1_Init,
        (EnemyStrategyStateFn)&AEnEBone::state_1_Behavior
    },

    {
        STRAT_STATE_2,
        (EnemyStrategyStateFn)&AEnEBone::state_2_Init,
        (EnemyStrategyStateFn)&AEnEBone::state_2_Behavior
    },
};

static s32 sFlyFramesDuration = 61;
static f32 lbl_804D4AFC = 2.0f;
static f32 sFlyGravity = 0.8f;

static Vec sStartPosition = { -3300, 100, -2800 };

void AEnEBone::doBehavior() {
    EnemyStrategyState* state = findStrategyState(enemiesStates, ARRAY_COUNT(enemiesStates), mCurrentState);

    if (state != nullptr) {
        (this->*state->mBehaviorFunc)();
    }
}

void AEnEBone::doBehaviorInit() {
    EnemyStrategyState* state = findStrategyState(enemiesStates, ARRAY_COUNT(enemiesStates), mCurrentState);

    if (state != nullptr) {
        (this->*state->mBehaviorInitFunc)();
    }
}

bool AEnEBone::state_0_Init() {
    EnZako* zako = getZako();
    Character* character = zako->getCharacter();

    character->setVisible();
    zako->getCharacter()->_40 &= ~0xC400;
    zako->fn_800BF384();

    return true;
}

bool AEnEBone::state_0_Behavior() {
    setNextState(1);

    return true;
}

bool AEnEBone::state_1_Init() {
    EnZako* zako = getZako();
    JGeometry::TVec3f velocity;

    velocity.sub(CONVERT_VEC_REF(sStartPosition), zako->getCharacter()->mPosition);

    velocity.x /= sFlyFramesDuration;

    f32 vy = velocity.y / sFlyFramesDuration;
    f32 h = 0.5f * (sFlyGravity * sFlyFramesDuration);
    velocity.y = vy + h;

    velocity.z /= sFlyFramesDuration;

    zako->getCharacter()->setVelocity(velocity);
    s16 angle = atan2BAM(velocity.z, velocity.x);
    zako->getCharacter()->set_8A(angle);

    zako->fn_800BFB98("FLYC", 0);

    return true;
}

bool AEnEBone::state_1_Behavior() {
    EnZako* zako = getZako();
    JGeometry::TVec3f vel(zako->getCharacter()->getVelocity());
    vel.y -= sFlyGravity;

    zako->getCharacter()->setVelocity(vel);

    f32 scale = (lbl_804D4AFC * mTimer) / sFlyFramesDuration;

    Character* chr = zako->getCharacter();

    f32 z = scale;
    f32 y = scale;
    f32 x = scale;
    chr->mScale.z = z;
    chr->mScale.y = y;
    chr->mScale.x = x;

    if (mTimer >= sFlyFramesDuration) {
        setNextState(2);
    }

    return true;
}

bool AEnEBone::state_2_Init() {
    getZako()->getCharacter()->_D8 = 0.0f;
    getZako()->fn_800BF3E0();

    return true;
}

bool AEnEBone::state_2_Behavior() {
    getZako()->getCharacter()->setVelocity(CONVERT_VEC_REF(gZeroVec));

    return true;
}

bool AEnEBone::onPlayerLeftRoom(Koga::CharacterEvent* pMsg) {
    if (mCurrentState != 0) {
        fn_800F4374(getZako(), 0, -1);
    }

    return true;
}

AEnEBone::~AEnEBone() {}
