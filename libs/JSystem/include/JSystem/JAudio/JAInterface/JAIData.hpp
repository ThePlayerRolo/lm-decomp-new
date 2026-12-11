#ifndef JAIDATA_HPP
#define JAIDATA_HPP

#include "JSystem/JAudio/JAInterface/JAIEntryStream.hpp"
#include "JSystem/JAudio/JAInterface/JAIEntrySe.hpp"
#include "JSystem/JAudio/JAInterface/JAIEntrySequence.hpp"
#include <types.h>

struct JAISeqParameter;
struct JAISeParameter;
struct JAIStreamParameter;
struct JAIStreamUpdateParameter;
struct JAISeqUpdateData;

class JAISound;
class JAIBasic;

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

class JAIDummyVec {
public:
	/* 0x0 */ JAIDummyVec* mPrev;
	/* 0x4 */ JAIDummyVec* mNext;
	/* 0x8 */ JAISound* mSound;
	/* 0xC */ u32 mLifeTime;
	/* 0x10 */ char unk10[0xC];
};

// No official symbols from other games mention this, but its structure is required for matching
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

struct JAIHeapBlock {
	/* 0x0 */ u8 mLoadedFlag;
	/* 0x4 */ void* mPointer;
	/* 0x8 */ u32 mSeqNumber;
	/* 0xC */ u32 mLoadOrder;
	/* 0x10 */ u32 mUseOrder;
};

class JAILinkBuffer {
public:
	/* 0x0 */ JAISound* mFreeHead;
	/* 0x4 */ JAISound* mUsedHead;
	/* 0x8 */ JAISound* mStorage;
};

class JAIData {
public:
    JAIData();

	void init();
	void initData();
	void initLinkBuffer(JAILinkBuffer* linkBuffer, u32 param);

	void initSeqParaLinkBuffer();
	void initSeqParameter(JAISeqParameter* param);
	void initSePara(JAISeParameter* param);

	void initStreamParaLinkBuffer();
	void initStreamParameter(JAIStreamParameter* param);

	void initSeqTrackInfoParameter(u32 param);
public:
    /* 0x000 */ u8 _0[0xC];
	/* 0x00C */ JAISoundTable mSeqTable;
	/* 0x088 */ JAISoundTable mSeTable;
	/* 0x104 */ JAISoundTable mStreamTable;
	/* 0x180 */ JAISeqUpdateData* mSeqTrackInfo;
	/* 0x184 */ JAIStreamUpdateParameter* mStreamUpdate;
	/* 0x188 */ u8 _188[0x1B0 - 0x188];
	/* 0x1B0 */ bool mSeparateSoundTables;
	/* 0x1B1 */ u8 _1B1[0x1BC - 0x1B1];
	/* 0x1BC */ JAISeqParameter* mSeqParameterFreeHead;
	/* 0x1C0 */ JAISeqParameter* mSeqParameterUsedHead;
	/* 0x1C4 */ JAISeqParameter* mSeqParameterBuffer;
	/* 0x1C8 */ JAISeParameter* mSeParameterFreeHead;
	/* 0x1CC */ JAISeParameter* mSeParameterUsedHead;
	/* 0x1D0 */ JAISeParameter* mSeParameterBuffer;
	/* 0x1D4 */ JAIStreamParameter* mStreamParameterFreeHead;
	/* 0x1D8 */ JAIStreamParameter* mStreamParameterUsedHead;
	/* 0x1DC */ JAIStreamParameter* mStreamParameterBuffer;
	/* 0x1E0 */ u8 _1E0[0x1EC - 0x1E0];
	/* 0x1EC */ JAIHeapBlock* mAutoHeap;
	/* 0x1F0 */ JAIHeapBlock* mStayHeap;
	/* 0x1F4 */ JAIBasic* mInterface;
	/* 0x1F8 */ u32 _1F8;
	/* 0x1FC */ JAISeqEntry unk1FC;
	/* 0x200 */ JAISeEntry unk200;
	/* 0x204 */ JAIStreamEntry unk204;
	/* 0x208 */ u8 _208[0x268 - 0x208];
	/* 0x268 */ JAIDummyVec* mDummyVecFreeHead;
	/* 0x26C */ JAIDummyVec* mDummyVecUsedHead;
	/* 0x270 */ JAIDummyVec* mDummyVecBuffer;
};

#endif
