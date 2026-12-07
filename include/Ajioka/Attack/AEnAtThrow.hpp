#ifndef A_EN_AT_THROW_HPP
#define A_EN_AT_THROW_HPP

#include "Koga/CharacterEventObserver.hpp"
#include "Koga/EnAttackBase.hpp"

class AEnAtThrow: public EnAttackBase {
public:
    AEnAtThrow();
    virtual ~AEnAtThrow();

    // From EnAttackbase -> EnemyStrategy
    virtual bool vt_14();
    virtual void doBehavior();
    virtual void doBehaviorInit();

    // From EnAttackBase -> Koga::CharacterEventObserver
    virtual bool onCollideWithPlayer(Koga::CharacterEvent* pMsg);
    virtual bool onSprayedWithWater(Koga::CharacterEvent* pMsg);
    virtual bool onSprayedWithFire(Koga::CharacterEvent* pMsg);
    virtual bool onSprayedWithIce(Koga::CharacterEvent* pMsg);
    virtual bool vt_18(Koga::CharacterEvent* pMsg);
    virtual bool onFishingBegin(Koga::CharacterEvent* pMsg);
    virtual bool onPlayerLeftRoom(Koga::CharacterEvent* pMsg);


    // ptmf
    bool state_0_Init();
    bool state_0_Behavior();
    bool state_1_Init();
    bool state_1_Behavior();
    bool state_2_Init();
    bool state_2_Behavior();
    bool state_3_Init();
    bool state_3_Behavior();
    bool state_0x102_Init();
    bool state_0x102_Behavior();
    bool state_0x100_Init();
    bool state_0x100_Behavior();
    bool state_0x101_Init();
    bool state_0x101_Behavior();

private:
    /* 0x54 */ bool _54;
    /* 0x58 */ u8 _58[0xB];
    /* 0x60 */ u8 _60;
    /* 0x64 */ void* _64;
};


#endif
