#ifndef JAIPARAMETERS_HPP
#define JAIPARAMETERS_HPP

#include <types.h>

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

struct JAISeqParameter {
	/* 0x000 */ u32 mSeqHandle;
    /* 0x004 */ u8 _4[0x754 - 0x4];
    /* 0x754 */ JAIMoveParaSet mTrackVolume[32];
    /* 0x954 */ JAIMoveParaSet mTrackPan[32];
	/* 0xB54 */ JAIMoveParaSet mTrackPitch[32];
	/* 0xD54 */ JAIMoveParaSet mTrackFxmix[32];
	/* 0xF54 */ JAIMoveParaSet mTrackDolby[32];
    /* 0x1154 */ u8 _1154[0x17B0 - 0x1154];
    /* 0x17B0 */ MuteBit mMuteBits[32];
};

#endif
