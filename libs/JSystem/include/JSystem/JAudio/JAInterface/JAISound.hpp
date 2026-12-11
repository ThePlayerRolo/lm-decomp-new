#ifndef JAISOUND_HPP
#define JAISOUND_HPP

#include <dolphin/mtx.h>

struct JAISeqParameter;
struct JAIStreamParameter;
struct JAISeParameter;
struct JAIMoveParaSet;
class JAIBasic;
struct JAISoundTable;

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

class JAISound {
public:
    // No official symbols from other games mention this, but its structure is required for matching
	struct CameraPositionInfo {
		/* 0x00 */ Vec mCamSpacePos;
		/* 0x0C */ Vec mPrevCamSpacePos;
		/* 0x18 */ f32 mCameraDistance;
	};

    JAISound();

    BOOL initMoveParameter(JAIMoveParaSet*, f32, u32);
    u32 getSeCategoryNumber();

    JAISoundTable* getDataInfoHeader();
    u32 getSwBit();
    u32 checkSwBit(u32);
    u8 getInfoPriority();

    void release();
    void start(u32);
    void stop(u32 fadeout);

    void setPrepareFlag(u8 prepareFlag);

    f32 setDistanceVolumeCommon(f32, u8);
    f32 setDistancePanCommon();
    f32 setPositionDopplarCommon(u32);

    void setVolume(f32 param_1, u32 param_2, u8 param_3);
    void setPan(f32 param_1, u32 param_2, u8 param_3);
    void setPitch(f32 param_1, u32 param_2, u8 param_3);
    void setFxmix(f32 param_1, u32 param_2, u8 param_3);
    void setTempoProportion(f32 param_1, u32 param_2);
    void setPortData(u8 param_1, u16 param_2);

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

    void setSeInterMovePara(JAIMoveParaSet* set, u32 moveTime);
    void setSeInterRandomPara(f32* target, u32 random, f32 min, f32 max);
    void setSeInterVolume(u8 param, f32 volume, u32 moveTime, u8 random);
    void setSeInterPan(u8 param, f32 pan, u32 moveTime, u8 random);
    void setSeInterFxmix(u8 param, f32 fxmix, u32 moveTime, u8 random);
    void setSeInterDolby(u8 param_1, f32 param_2, u32 param_3, u8 param_4);
    void setSeInterPitch(u8 param_1, f32 param_2, u32 param_3, f32 param_4);
    void setSePortData(u8 param_1, u16 param_2);

    void setSeDistanceParameters();
    void setSeDistanceVolume(u32 param_1);
    void setSeDistancePan(u32 param_1);
    void setSeDistancePitch(u32 param_1);
    void setSePositionDopplar();
    void setSeDistanceFxmix(u32 param_1);
    void setSeDistanceFir(u32 param_1);
    void setSeDistanceDolby(u32 param_1);

    void setStreamInterVolume(u8 param, f32 volume, u32 moveTime);
    void setStreamInterPitch(u8 param, f32 pitch, u32 moveTime);

    void setStreamPrepareFlag(u8 prepareFlag);
    BOOL checkStreamReady();

    void setSeqPrepareFlag(u8 prepareFlag);
    BOOL checkSeqReady();
    u16 getPortData(u8 param_1);
    f32 getSeqInterVolume(u8 param_1);
    u16 getSeqPortData(u8 param_1);
    u8 getTrackParameterU7(u8 param_1, s8 param_2);
    f32 getTrackParameterF32(u8 param_1, s8 param_2);
    u16 getTrackPortData(u8 param_1, u8 param_2);

    f32 getSeParametermeterF32(u8 param_1, u8 param_2);
    f32 getStreamInterVolume(u8 param_1);

    JAISeqParameter* getSeqParameter();
    JAISeParameter* getSeParameter();
    JAIStreamParameter* getStreamParameter();

    u32 getTrackPortRoute(u8, u8);

	void setSeInterDolbyU7(u8 param, u8 value, u32 moveTime, u8 random) {
        f32 dolby = value / 127.0f;
		setSeInterDolby(param, dolby, moveTime, random);
	}

	void setSeInterFxmixU7(u8 param, u8 value, u32 moveTime, u8 random)
	{
		f32 fxmix = value / 127.0f;
		setSeInterFxmix(param, fxmix, moveTime, random);
	}

    inline JAIBasic* getInterface() const { return *mInterface; }
public:
	/* 0x00 */ u8 mTrack;
	/* 0x01 */ u8 mState;
	/* 0x02 */ u8 mWaitTimer;
    /* 0x03 */ u8 mRandom;
    /* 0x04 */ u8 mCameraIdx;
    /* 0x05 */ u8 _5[0x8 - 0x5];
    /* 0x08 */ u32 mSoundID;
    /* 0x0C */ u32 _C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 mActorGroundNumber;
    /* 0x18 */ CameraPositionInfo* mCameraPositionInfo;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ u8 _20[0x28 - 0x20];
    /* 0x28 */ JAISound* mPrevSound;
    /* 0x2C */ JAISound* mNextSound;
    /* 0x30 */ JAISound** mMainSoundPPointer;
    /* 0x34 */ JAIBasic** mInterface;
    /* 0x38 */ void* mCustomParameter;
    /* 0x3C */ void* mInfo;
};

#endif
