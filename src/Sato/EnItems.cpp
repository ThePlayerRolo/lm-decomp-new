#include <stdio.h>
#include <JSystem/JKernel/JKRMemArchive.hpp>

#include "Sato/EnItems.hpp"
#include "Koga/800E634C.hpp"
#include "Koga/CharacterEventObserver.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Sato/EnZako.hpp"
#include "System/Scenes/SceneFunctionCalls.hpp"
#include "Unsorted/InGameFlagsUtil.hpp"
#include "Unsorted/PlayerInteraction.hpp"
#include "System/MathUtils.hpp"
#include "Koga/MathUtil.hpp"
#include "System/GameArchives.hpp"

dummy_float_data()
enemies_float_data()

// TODO: Move these
void fn_80164F5C(u32, const JGeometry::TVec3f&, const JGeometry::TVec3f&); // Some Particle/Effect spawning function
void fn_8018A1E0(s32, const JGeometry::TVec3f&, s32);

// EnemyStrategy in EnItem ?
static EnemyStrategyState entityStruct[4] = {
    {
        STRAT_STATE_0,
        (EnemyStrategyStateFn)&EnItem::state_0_Init,
        (EnemyStrategyStateFn)&EnItem::state_0_Behavior
    },

    {
        STRAT_STATE_1,
        (EnemyStrategyStateFn)&EnItem::state_1_Init,
        (EnemyStrategyStateFn)&EnItem::state_1_Behavior
    },

    {
        STRAT_STATE_2,
        (EnemyStrategyStateFn)&EnItem::state_2_Init,
        (EnemyStrategyStateFn)&EnItem::state_2_Behavior
    },

    {
        STRAT_STATE_3,
        (EnemyStrategyStateFn)&EnItem::state_3_Init,
        (EnemyStrategyStateFn)&EnItem::state_3_Behavior
    }
};

EnKeyParams EnKey::sParams;
EnNegativeItemParams EnNegativeItem::sParams;

// https://decomp.me/scratch/uHUIV
EnItem::EnItem() : mAlwaysTrueCond(), mCondStrategies(), mAppearAlpha(), _90(false), _91(0), mFlags(ITEM_FLAG_1), _98(nullptr, -1) {}

EnItem::~EnItem() {}

void EnItem::doBehavior() {
    EnemyStrategyState* state = findStrategyState(entityStruct, ARRAY_COUNT(entityStruct), mCurrentState);

    if (state != nullptr) {
        (this->*state->mBehaviorFunc)();
    }
}

void EnItem::doBehaviorInit() {
    EnemyStrategyState* state = findStrategyState(entityStruct, ARRAY_COUNT(entityStruct), mCurrentState);

    if (state != nullptr) {
        (this->*state->mBehaviorInitFunc)();
    }
}

bool EnItem::onCaptureEnd(Koga::CharacterEvent* pMsg) {
    if (checkItemFlag(ITEM_FLAG_1)) {
        fn_80164F5C(70, getZako()->getCharacter()->getPosition(), CONVERT_VEC_REF(gZeroVec));
    }

    return true;
}

// https://decomp.me/scratch/GmP7U
bool EnItem::onPlayerLeftRoom(Koga::CharacterEvent* pMsg) {
    static const Koga::CharacterEvent::Message lbl_804D33C8 = Koga::CharacterEvent::MESSAGE_CAPTURE_END;

    if (!checkItemFlag(ITEM_FLAG_10)) { return false; }

    setFlagOff(ITEM_FLAG_1);

    getZako()->fn_800C0F08(lbl_804D33C8);

    return true;
}

bool EnItem::state_0_Init() {
    initItemParams();
    return true;
}

// https://decomp.me/scratch/WS0iS
bool EnItem::state_0_Behavior() {
    if (checkItemFlag(ITEM_FLAG_4)) {
        setNextState(STRAT_STATE_3);
        return true;
    }

    const ToolDataRef& dataRef = getZako()->getToolDataRef();
    Koga::ToolData* pData = dataRef.mToolData;
    s32 entryIdx = dataRef.mEntryIndex;

    u32 cond_type = COND_TRUE_2;
    u32 appear_type = APPEAR_3;

    if (dataRef.isValid()) {
        pData->getValue(entryIdx, "cond_type", &cond_type);
        pData->getValue(entryIdx, "appear_type", &appear_type);
    }

    mCondStrategy = getCondStrategy((CondTypes)cond_type);
    mAppearStrategy = getAppearStrategy((AppearTypes)appear_type);

    setNextState(STRAT_STATE_1);

    return true;
}

bool EnItem::state_1_Init() {
    mCondStrategy->setNextState(STRAT_STATE_0);
    return true;
}

bool EnItem::state_1_Behavior() {
    mCondStrategy->update();

    if (mCondStrategy->getCurrentState() == STRAT_STATE_100) {
        setNextState(STRAT_STATE_2);
        return true;
    }

    getZako()->getCharacter()->setVelocity(CONVERT_VEC_REF(gZeroVec));
    return true;
}

bool EnItem::state_2_Init() {
    mAppearStrategy->setNextState(STRAT_STATE_0);
    return true;
}

bool EnItem::state_2_Behavior() {
    mAppearStrategy->update();

    if (mAppearStrategy->getCurrentState() == STRAT_STATE_100) {
        setNextState(STRAT_STATE_3);
    }

    return true;
}

bool EnItem::state_3_Init() {
    EnItem_fn_800D00A8();
    return true;
}

bool EnItem::state_3_Behavior() {
    if (_90) {
        getZako()->getCharacter()->setVelocity(CONVERT_VEC_REF(gZeroVec));
        return true;
    }

    EnItem_fn_800D00AC();
    if (fn_800CFFDC()) {
        fn_800D00BC();
    }

    return true;
}


void EnItem::initItemParams() { }

// https://decomp.me/scratch/NGZHy
bool EnItem::fn_800CFFDC() {
    if (!fn_800D0070()) {
        return false;
    }

    Character* character = getZako()->getCharacter();
    // TODO: Relies on external functions and structs not decompiled yet.
}

bool EnItem::fn_800D0070() {
    if (getZako()->getCharacter()->getAlpha1() != 255) {
        return false;
    }

    if (getTimer() < 30) {
        return false;
    }

    return true;
}

void EnItem::EnItem_fn_800D00A8() {}

void EnItem::EnItem_fn_800D00AC() {}

void EnItem::EnItem_fn_800D00B0() {}

bool EnItem::EnItem_fn_800D00B4() { return false; }

// TODO: Relies on external functions and structs not decompiled yet.
// void EnItem::fn_800D00BC() { }

void EnItem::fn_800D01EC() {
    PlayerInteractionInfo interactionInfo;
    interactionInfo._78 = getZako()->getCharacter()->get_3C();
    sendPlayerInteraction(0, INTERACTION_UNK15, &interactionInfo);
}

EnemyStrategy* EnItem::getCondStrategy(CondTypes condType) {
    EnemyStrategy* condStrategy = mCondStrategies.setCurrentStategy(condType);

    if (condStrategy != nullptr) {
        condStrategy->mpZako = mpZako;
        condStrategy->mpUserData = mpUserData;
    }
    return condStrategy;
}

EnemyStrategy* EnItem::getAppearStrategy(AppearTypes appearType) {
    EnemyStrategy* appearStrategy;

    if (appearType != APPEAR_4) {
        appearStrategy = &mAlwaysTrueCond;
    } else {
        appearStrategy = &mAppearAlpha;
    }

    if (appearStrategy != nullptr) {
        appearStrategy->mpZako = mpZako;
        appearStrategy->mpUserData = mpUserData;
    }

    return appearStrategy;
}

///////////////////////////////

void EnItemThrowUp::EnItem_fn_800D00A8() {
    mThrowUp.mpZako = mpZako;
    mThrowUp.mpUserData = mpUserData;
    mThrowUp.setNextState(STRAT_STATE_0);
    mThrowCount = 0;
}

void EnItemThrowUp::EnItem_fn_800D00AC() {
    mThrowUp.update();

    if (mThrowUp.getCurrentState() == STRAT_STATE_2) {
        onThrowUp();
        mThrowCount++;
    }
}

void EnItemThrowUp::onThrowUp() { }

inline void EnItemThrowUp::playThrowUpSound(s32 soundID) {
    f32 absVelocity = Koga::absF(getZako()->getCharacter()->getVelocity().y);
    if (3.0f < absVelocity) {
        fn_8018A1E0(soundID, getZako()->getCharacter()->getPosition(), 0);
    }
}

///////////////////////////////

// https://decomp.me/scratch/qW4mE
EnKey::EnKey() : _210(false) {
    sParams.load(sParams.mPrmPath,getGameArc());
}

// https://decomp.me/scratch/pyGOt
bool EnKey::onCaptureEnd(Koga::CharacterEvent* pMsg) {
    EnItem::onCaptureEnd(pMsg);

    if (!_210) { return false; }

    u32 openDoorNo;

    if (ToolDataRef::getValue(&getZako()->getToolDataRef(), "OpenDoorNo", &openDoorNo)) {
            PlayerInteractionInfo info;
            info.mOpenDoorNo = openDoorNo;
            sendPlayerInteraction(0, INTERACTION_KEY_GET, &info);
    } else {
        ToolDataRef dataRef2 = _98;

        if (ToolDataRef(_98).isValid()) {
            u32 openDoorNo;
            if (dataRef2.getToolData()->getValue(dataRef2.getEntryIndex(), "OpenDoorNo", &openDoorNo)) {
                PlayerInteractionInfo info;
                info.mOpenDoorNo = openDoorNo;
                sendPlayerInteraction(0, INTERACTION_KEY_GET, &info);
            }
        }
    }

    return true;
}

// https://decomp.me/scratch/izIKR
void EnKey::initItemParams() {
    mThrowUp.loadParamsFromFile("/param/th/EnThrowupKey.prm");
    setFlagOn(ITEM_FLAG_2);

    if (!getZako()->getToolDataRef().isValid()) {
        setFlagOn(ITEM_FLAG_14);
    }

    const char* createName = "";

    const char* createNameCheck = "3_1";


    if (ToolDataRef::getValue(&getZako()->getToolDataRef(), "create_name", &createName)) {
        char** i = &createNameCheck;

        while (*i != "" && strcmp(*i, createName) != 0) {
            i++;
        }

        if (*i != "") {
            fn_8018A2A0(0x381C);
        }
    }
}

void EnKey::EnItem_fn_800D00A8() {
    EnFiniteItem::EnItem_fn_800D00A8();
    fn_800D116C(getZako(), false);
}

void EnKey::EnItem_fn_800D00AC() {
    if (getZako()->getCharacter()->getAlpha1() == 0) { return; }

    EnFiniteItem::EnItem_fn_800D00AC();

    if (sParams.getIgnoreColFrame() < getTimer()) {
        getZako()->fn_800BFB98("NORMAL", 0);
    } else {
        if (!getZako()->getToolDataRef().isValid()) {
            getZako()->fn_800BFB98("NOMAPCOL", 0);
        }
    }

    fn_800D11AC(getZako());
}

// https://decomp.me/scratch/LIfWy
void EnKey::onThrowUp() {
    playThrowUpSound(0x1829);
}

void EnKey::EnItem_fn_800D00B0() {
    _210 = true;
}

bool EnKey::EnFiniteItem_fn_800D1318() { return true; }

void EnMarioItem::initItemParams() {
    const char* name = Koga::EnTypesManager::fn_800DAAF8(getZako()->getCharacter()->get_3C());
    char paramFilename[128];
    snprintf(paramFilename, 128, "/param/th/EnItem_%s.prm", name);
    mItemParams.load(paramFilename, getGameArc());

    setFlagOn(ITEM_FLAG_6);

    if (!getZako()->getToolDataRef().isValid()) {
        setFlagOn(ITEM_FLAG_10);
    }
}

void EnMarioItem::EnItem_fn_800D00A8() {
    fn_8018A1E0(0x1875, getZako()->getCharacter()->getPosition(), 0);
    EnFiniteItem::EnItem_fn_800D00A8();
    fn_800D116C(getZako(), false);
    _210 = getZako()->getCharacter()->get_B4();
}


void EnMarioItem::EnItem_fn_800D00AC() {
    static const Koga::CharacterEvent::Message lbl_804D33E4 = Koga::CharacterEvent::MESSAGE_PLAYER_LEFT_ROOM;

    EnFiniteItem::EnItem_fn_800D00AC();
    fn_800D11AC(getZako());

    // TODO: Figure out what _B4 is
    if ((u8)(_210 >> 16) != (u8)(getZako()->getCharacter()->get_B4() >> 16)) {
        getZako()->fn_800C0F08(lbl_804D33E4); // Act as if Luigi left the room
    }
}

// https://decomp.me/scratch/Udw5a
void EnMarioItem::onThrowUp() {
    playThrowUpSound(0x18B3);
}

void EnMarioItem::EnItem_fn_800D00B0() {
    s32 flag = mItemParams.mFlagOnId.get();
    if (flag) {
        EventScript::setFlagOn(flag);
    }

    fn_80164F5C(70, getZako()->getCharacter()->getPosition(), CONVERT_VEC_REF(gZeroVec));
}

bool EnMarioItem::EnFiniteItem_fn_800D1318() { return true; }

///////////////////////////////

void EnNegativeItem::initItemParams() {
    setFlagOn(ITEM_FLAG_4);
    setFlagOff(ITEM_FLAG_2);

    sParams.load(sParams.mPrmPath, getGameArc());
    mThrowUp.loadParamsFromFile("/param/th/EnThrowUpMkinoko.prm");
    loadFiniteItemParams("/param/th/EnFiniteKinoko.prm");
}

void EnNegativeItem::EnItem_fn_800D00A8() {}
void EnNegativeItem::EnItem_fn_800D00AC() {}
void EnNegativeItem::onThrowUp() {}
void EnNegativeItem::EnItem_fn_800D00B0() {}


EnFiniteItem::EnFiniteItem() : mBlinkTimer(0),
    mFiniteParams()
{
    set_0C(false);
}


void EnFiniteItem::vt_08() {
    fn_800D00BC();
}

void EnFiniteItem::fn_800D116C(EnZako* pZako, bool param_3) {
    fn_8014308C(pZako, param_3);
    mCurrentLife = mFiniteParams.mLife.get();
    mBlinkTimer = 0;
}

void EnFiniteItem::loadFiniteItemParams(const char* pParamFilename) {
    mFiniteParams.load(pParamFilename, getGameArc());
}

void EnFiniteItem::fn_800D11AC(EnZako* pZako) {
    if (fn_800D13D4()) {
        fn_80143174(pZako, 0.0f, 25.0f);
        getZako()->getCharacter()->setScale(1.0f, 1.0f, 1.0f);
        getZako()->getCharacter()->set_84And86(0);
        getZako()->getCharacter()->set_8CAnd8E(0);
    }

    if (EnFiniteItem_fn_800D1318() || _90) return;

    mCurrentLife--;

    if (mCurrentLife < mFiniteParams.mBlinkLife.get()) {
        updateBlink();
    }

    if (mCurrentLife <= 0) {
        disappear();
    }
}

void EnFiniteItem::onNoBlink() {
    getZako()->getCharacter()->setVisible();
}

void EnFiniteItem::onBlink() {
    getZako()->getCharacter()->setInvisible();
}

bool EnFiniteItem::EnFiniteItem_fn_800D1318() { return false; }

void EnFiniteItem::updateBlink() {
    if (++mBlinkTimer == mFiniteParams.mBlinkFeq.get()) {
        mBlinkTimer = 0;
        onBlink();
    } else {
        onNoBlink();
    }

}

void EnFiniteItem::disappear() {
    static const Koga::CharacterEvent::Message lbl_804D33F0 = Koga::CharacterEvent::MESSAGE_CAPTURE_END;

    setFlagOff(ITEM_FLAG_1);
    _91 = 1;

    getZako()->fn_800C0F08(lbl_804D33F0);
}

// https://decomp.me/scratch/oj9LN
bool EnFiniteItem::fn_800D13D4() {
    bool ret = false;
    bool done = false;

    if (!fn_800E7054() && mFiniteParams.mIgnoreTime.get() < getTimer()) {
        done = true;
    }

    if (done && getZako()->getCharacter()->getAlpha1() != 0) {
        ret = true;
    }

    return ret;
}

///////////////////////////////

void EnHeartItem::init() {}
EnHeartItem::~EnHeartItem() {}
void EnHeartItem::initItemParams() {}
void EnHeartItem::EnItem_fn_800D00A8() {}
void EnHeartItem::EnItem_fn_800D00AC() {}
void EnHeartItem::onThrowUp() {}
void EnHeartItem::EnItem_fn_800D00B0() {}


///////////////////////////////

EnJewel::~EnJewel() {}
void EnJewel::initItemParams() {}
void EnJewel::EnItem_fn_800D00B0() {}
void EnJewel::EnItem_fn_800D00A8() {}
void EnJewel::EnItem_fn_800D00AC() {}
void EnJewel::onThrowUp() {}

///////////////////////////////

EnPearl::EnPearl() {}
void EnPearl::initItemParams() {}
bool EnPearl::EnItem_fn_800D00B4() { return true; }


void EnGold::initItemParams() {}
void EnGold::onThrowUp() {}


EnElementJewel::EnElementJewel() {}
EnElementJewel::~EnElementJewel() {}
bool EnElementJewel::onCaptureEnd(Koga::CharacterEvent* pMsg) { return true; }
void EnElementJewel::initItemParams() {}
void EnElementJewel::EnItem_fn_800D00B0() {}
void EnElementJewel::onThrowUp() {}
bool EnElementJewel::EnFiniteItem_fn_800D1318() { return true; }


bool EnCrown::EnFiniteItem_fn_800D1318() { return true; }
void EnCrown::onThrowUp() {}
