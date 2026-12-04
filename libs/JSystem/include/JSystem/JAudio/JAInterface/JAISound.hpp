#ifndef JAISOUND_HPP
#define JAISOUND_HPP

#include <types.h>

struct JAISeqParameter;
struct JAIMoveParaSet;
class JAIBasic;

#define JAISoundID_IndexMask         0x000003FF
#define JAISoundID_TypeMask          0xC0000000
#define JAISoundID_Type_Se           0x00000000
#define JAISoundID_Type_Sequence     0x80000000
#define JAISoundID_Type_Stream       0xC0000000
#define JAISoundID_CategoryMask      0x000FF000
#define JAISoundID_CategoryShift     12
#define JAISoundID_SeModeMask        0x00000C00
#define JAISoundID_SeMode_Retrigger  0x00000800
#define JAISoundID_SeqTwoLevelTracks 0x00000800

enum JAISoundState {
	SOUNDSTATE_Inactive = 0,
	SOUNDSTATE_Stored   = 1,
	SOUNDSTATE_Prepared = 2,
	SOUNDSTATE_Started  = 3,
	SOUNDSTATE_Playing  = 4,
	SOUNDSTATE_Stopping = 5,
};

// TODO: Review this
struct JAIBasic_Wrapper {
    /* 0x0 */ JAIBasic* mBasic;
};

class JAISound {
public:
    JAISound();

    BOOL initMoveParameter(JAIMoveParaSet*, f32, u32);
    u32 getSeCategoryNumber();

    void release();
    void* fn_80197D0C(); // change return type
    u32 fn_80197E38(u32);

    JAISeqParameter* getSeqParameter();
    u32 getTrackPortRoute(u8, u8);

    inline JAIBasic* getBasic() const { return mBasicWrapper->mBasic; }
private:
    void setSeqInterVolume(u8 param, f32 volume, u32 moveTime);
    void setSeqInterPan(u8 param, f32 pan, u32 moveTime);
    void setSeqInterPitch(u8 param, f32 pitch, u32 moveTime);
    void setSeqInterFxmix(u8 param, f32 fxmix, u32 moveTime);
    void setSeqInterDolby(u8 param, f32 dolby, u32 moveTime);
    void setSeqTempoProportion(f32 tempo, u32 moveTime);
    void setSeqPortData(u8, u16, u32);
    void setTrackVolume(u8 param, f32 trackVolume, u32 moveTime);
    void setTrackMuteSwitch(u8 param, u8 target);
    void setTrackMuteSwitchMulti(u8 param, u8 target);
    void setTrackInterruptSwitch(u8 param, u8 target);
    void setTrackPan(u8 param, f32 pan, u32 moveTime);
    void setTrackPitch(u8 param, f32 pitch, u32 moveTime);
    void setTrackFxmix(u8 param, f32 fxmix, u32 moveTime);
    void setTrackDolby(u8 param, f32 dolby, u32 moveTime);
    void setTrackPortData(u8, u8, u16);
public:
	/* 0x00 */ u8 mTrack;
	/* 0x01 */ u8 mState;
	/* 0x02 */ u8 mWaitTimer;
    /* 0x03 */ u8 _3[0x8 - 0x3];
    /* 0x08 */ u32 mSoundID;
    /* 0x0C */ u8 _C[0x1C - 0xC];
    /* 0x1C */ s32 _1C;
    /* 0x20 */ u8 _20[0x30 - 0x20];
    /* 0x30 */ JAISound** mMainSoundPPointer;
    /* 0x34 */ JAIBasic_Wrapper* mBasicWrapper;
    /* 0x38 */ void* mCustomParameter;
    /* 0x3C */ void* mInfo;
};

#endif
