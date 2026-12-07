#ifndef SA_EN_GEN_UTILITY_HPP
#define SA_EN_GEN_UTILITY_HPP

#include "JSystem/JORReflexible.hpp"
#include "Koga/Observer.hpp"
#include "Sato/EnemyStrategy.hpp"

class GeneratorEvent;

class SaEnGenUtility: public EnemyStrategy, public Koga::Observer<GeneratorEvent, void> {
public:
    SaEnGenUtility();
    virtual ~SaEnGenUtility();

    virtual void receiveMessage(GeneratorEvent* msg) = 0;

    /* 0x18 */ s32 _18;
};

class SaEnZakoUtility {
private:
    /* 0x00 */ void* _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ bool _0C;
    /* 0x0D - 0x41 */ u8 _0D[0x41-0xD];
    /* 0x41 */ u8 _41;
    /* 0x42- 0x41 */ u8 _42[0x60-0x42];

public:
    SaEnZakoUtility();

    virtual void vt_08() = 0;
    virtual ~SaEnZakoUtility();

    void set_0C(bool value) { _0C = value; }

    /* probably a setter */ void fn_80143810(s32 param1, s32 param2);

    void fn_80143174(EnZako*, f32, f32);
    void fn_8014308C(EnZako*, bool);
};


#endif
