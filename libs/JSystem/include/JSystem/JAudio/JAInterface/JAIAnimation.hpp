#ifndef JAUDIO_INTERFACE_ANIMATION_HPP
#define JAUDIO_INTERFACE_ANIMATION_HPP

#include "JSystem/JAudio/JAInterface/JAISound.hpp"

class JAIActor;

class JAIAnimeSound {
public:
    JAIAnimeSound();
public:
    /* 0x00 */ u8 _0[0x60];

    /* 0x08 */ virtual void vt_08();
    /* 0x0C */ 	virtual void startAnimSound(void* data, u32 id, JAISound** sound, JAIActor* actor, u8 flag);
public:
    // TODO: Verify
    /* 0x64 */ u8 _64[0x88 - 0x64];
};

#endif
