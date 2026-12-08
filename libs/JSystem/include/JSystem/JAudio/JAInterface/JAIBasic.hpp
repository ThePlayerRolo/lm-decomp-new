#ifndef JAIBASIC_HPP
#define JAIBASIC_HPP

#include <types.h>

class JAISound;
class JAIData;

class JAIBasic_unkStructC {
public:
    JAIBasic_unkStructC() : _0(0), _4(0), _8(0) { }

    /* 0x00 */ s32 _0;
    /* 0x04 */ s32 _4;
    /* 0x08 */ s32 _8;
};

class JAIBasic {
public:
	JAIBasic();
	~JAIBasic();

public:
    /* 0x00 */ JAIData* mData;
    /* 0x04 */ u8 _4[0x4];
public:
    virtual void vt_08();
    virtual void vt_0C();
    virtual void vt_10();
	virtual void setSeExtParameter(JAISound* sound);
	virtual void setRegisterTrackCallback();

    u32 changeIDToCategory(u32 id);
    u32 getSoundSwBit(void* param);
    void stopSoundHandle(JAISound* sound, u32 fadeout);
public:
    static JAIBasic* basic;

public:
    /* 0x00C */ JAIBasic_unkStructC _C[4];
    /* 0x03C */ u8 mAudioCameraMax;
    /* 0x03D */ u8 _3D[0x41 - 0x3D];
    /* 0x041 */ u8 _41;
    /* 0x042 */ u8 _42[0x64 - 0x42];
    /* 0x064 */ JAISound* mSeSequence;
};

#endif
