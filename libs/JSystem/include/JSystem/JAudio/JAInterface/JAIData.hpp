#ifndef JAIDATA_HPP
#define JAIDATA_HPP

#include <types.h>

enum JAISeSwBit {
	JAISeSwBit_NoDistanceVolume         = 0x00000002,
	JAISeSwBit_NoDistanceFxmix          = 0x00000004,
	JAISeSwBit_SeqMute                  = 0x00000008,
	JAISeSwBit_RandomPitchDown          = 0x00000010,
	JAISeSwBit_DistanceLimit            = 0x00000020,
	JAISeSwBit_RandomPitchWidthMask     = 0x000000C0,
	JAISeSwBit_RandomPitchWidthSmall    = 0x00000040,
	JAISeSwBit_RandomPitchWidthMiddle   = 0x00000080,
	JAISeSwBit_RandomPitchWidthLarge    = 0x000000C0,
	JAISeSwBit_DopplarLevelMask         = 0x00000300,
	JAISeSwBit_DopplarLevelShift        = 8,
	JAISeSwBit_NoMapFxmix               = 0x00000400,
	JAISeSwBit_GroundVariant            = 0x00000800,
	JAISeSwBit_DistanceWait             = 0x00001000,
	JAISeSwBit_Mono                     = 0x00004000,
	JAISeSwBit_DistanceVolumeCurveMask  = 0x00070000,
	JAISeSwBit_DistanceVolumeCurveShift = 16,
	JAISeSwBit_Multi                    = 0x00080000,
};

enum JAISeqSwBit {
	JAISeqSwBit_PauseOthers      = 0x00000001,
	JAISeqSwBit_NoPause          = 0x00000002,
	JAISeqSwBit_NoSeqMute        = 0x00000008,
	JAISeqSwBit_StayHeap         = 0x00000010,
	JAISeqSwBit_AutoHeap         = 0x00000020,
	JAISeqSwBit_SyncLoad         = 0x00000040,
	JAISeqSwBit_OuterEnableMask  = 0x00001F00,
	JAISeqSwBit_OuterEnableShift = 8,
};

// Fabricated ig
struct JAISoundInfo {
	/* 0x0 */ u32 mSwBit;
	/* 0x4 */ u8 mPriority;
	/* 0x5 */ u8 mTrackNumber;
	/* 0x6 */ u16 mOffsetNo;
	/* 0x8 */ f32 mPitch;
	/* 0xC */ u8 mVolume;
	/* 0xD */ u8 mFxmix;
};

struct JAISoundTable {
	/* 0x0 */ u8 unk0;
	/* 0x1 */ u8 mCategoryMax;
	/* 0x2 */ u16 mSoundMax[18];
	/* 0x28 */ u32 mDataSize;
	/* 0x2C */ void* unk2C;
	/* 0x30 */ JAISoundInfo* mCategorySoundInfos[18];
	/* 0x78 */ u8* mData;
};

class JAIData {
public:
    JAIData();

public:
    /* 0x000 */ u8 _0[0xC];
	/* 0x00C */ JAISoundTable mSeqTable;
	/* 0x088 */ JAISoundTable mSeTable;
	/* 0x104 */ JAISoundTable mStreamTable;
};

#endif
