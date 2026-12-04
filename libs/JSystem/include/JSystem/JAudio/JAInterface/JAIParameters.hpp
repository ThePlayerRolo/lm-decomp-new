#ifndef JAIPARAMETERS_HPP
#define JAIPARAMETERS_HPP

#include <types.h>

struct JAISeqUpdateData;

struct JAIMoveParaSet {
	/* 0x0 */ f32 mTargetValue;
	/* 0x4 */ f32 mCurrentValue;
	/* 0x8 */ f32 mMoveAmount;
	/* 0xC */ u32 mMoveCounter;
};

class MuteBit {
public:
	u8 mCurrent : 1;
	u8 mTarget : 1;
	u8 mEnable : 1;
};

struct JAISeParameter {
	// ...
};

struct JAISeqParameter {
	/* 0x000 */ u32 mSeqHandle;
    /* 0x004 */ JAIMoveParaSet mTempo;
    /* 0x014 */ JAIMoveParaSet mPortData[16];
	/* 0x114 */ JAIMoveParaSet mVolume[20];
	/* 0x254 */ JAIMoveParaSet mPan[20];
	/* 0x394 */ JAIMoveParaSet mPitch[20];
	/* 0x4D4 */ JAIMoveParaSet mFxmix[20];
	/* 0x614 */ JAIMoveParaSet mDolby[20];
    /* 0x754 */ JAIMoveParaSet mTrackVolume[32];
    /* 0x954 */ JAIMoveParaSet mTrackPan[32];
	/* 0xB54 */ JAIMoveParaSet mTrackPitch[32];
	/* 0xD54 */ JAIMoveParaSet mTrackFxmix[32];
	/* 0xF54 */ JAIMoveParaSet mTrackDolby[32];
    /* 0x1154 */ u8 _1154[0x175C - 0x1154];
    /* 0x175C */ u32 mPortUpdate;
	/* 0x1760 */ u32 mVolumeUpdate;
	/* 0x1764 */ u32 mPanUpdate;
	/* 0x1768 */ u32 mPitchUpdate;
	/* 0x176C */ u32 mFxmixUpdate;
	/* 0x1770 */ u32 mDolbyUpdate;
	/* 0x1774 */ u32 mTrackVolumeUpdate;
	/* 0x1778 */ u32 mTrackPanUpdate;
	/* 0x177C */ u32 mTrackPitchUpdate;
	/* 0x1780 */ u32 mTrackFxmixUpdate;
	/* 0x1784 */ u32 mTrackDolbyUpdate;
	/* 0x1788 */ u32 mTrackFirUpdate;
	/* 0x178C */ u32 mTrackPortUpdate;
    /* 0x1790 */ u8 mTrackInterruptSwitch[32];
    /* 0x17B0 */ MuteBit mMuteBits[32];
    /* 0x17D0 */ JAISeqUpdateData* mUpdateData;
};

struct JAIStreamParameter {
	// ...
};

#endif
