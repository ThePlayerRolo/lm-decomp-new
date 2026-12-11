#ifndef JAISYSTEMINTERFACE_HPP
#define JAISYSTEMINTERFACE_HPP

#include "jaudio/cmdstack.h"
#include <types.h>

struct seqp_;
class JAISound;
class JAISeqParameter;

struct JAIPlayerParameter {
	/* 0x0 */ seqp_* mTrack;
	union {
        /* 0x4 */ JPortArgs_ mArgs;
		/* 0x4 */ f32 mArgsAsF32[10];
		/* 0x4 */ u32 mArgsAsU32[10];
	};

    /* 0x2C */ JPortCmd_ mCmd;
};

struct JAISeqUpdateData {
    /* 0x00 */ u8 _0[0x2];
    /* 0x02 */ u8 mPrepareFlag;
    /* 0x03 */ u8 _3;
    /* 0x04 */ u32 mTrackInitFlags;
    /* 0x08 */ u32 _8;
    /* 0x0C */ f32 mSeqVolume;
    /* 0x10 */ f32 mSeqPitch;
    /* 0x14 */ f32 mSeqFxmix;
    /* 0x18 */ f32 mSeqPan;
    /* 0x1C */ f32 mSeqDolby;
	/* 0x20 */ f32* mTrackVolume;
	/* 0x24 */ f32* mTrackPitch;
	/* 0x28 */ f32* mTrackFxmix;
	/* 0x3C */ f32* mTrackPan;
	/* 0x40 */ f32* mTrackDolby;
    /* 0x44 */ JAISound* mSound;
	/* 0x48 */ JAIPlayerParameter* mTrackCommands;
};

namespace JAISystemInterface {
    BOOL checkFileExsistence(char*);
    BOOL checkSeqActiveFlag(u32);
    seqp_* trackToSeqp(JAISound* sound, u8 track_no);

    void setSeqPortargsF32(JAISeqUpdateData*, u32, u8, f32);
    void setSeqPortargsU32(JAISeqUpdateData*, u32, u8, u32);

    JAISeqParameter* rootInit(JAISeqUpdateData*);
    void trackInit(JAISeqUpdateData*);
    void outerInit(JAISeqUpdateData*, void*, u32, u16, u8);

    void setSePortParameter(JPortArgs_*);

    // TODO: Are these apart of the interface or an unknown tu?
    void fn_80197400(void* pPcmData, s32 numSamples, u8 mixmode);
    BOOL fn_80197448();
}

#endif
