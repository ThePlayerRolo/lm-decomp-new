#ifndef _JAUDIO_SYNCSTREAM_H
#define _JAUDIO_SYNCSTREAM_H

#include "jaudio/dspinterface.h"
#include "types.h"

BEGIN_SCOPE_EXTERN_C

typedef struct dspch_ dspch_;
typedef struct DSPchannel_ DSPchannel_;
typedef struct StreamCtrl_ StreamCtrl_;
typedef struct StreamHeader_ StreamHeader_;
typedef struct BufControl_ BufControl_;

typedef int (*StreamCallback)(u32, s32);

void Init_StreamAudio(void);
void Get_StreamAudio_Handle(int);
BOOL StreamAudio_Start(u32, int, char*, BOOL, BOOL, StreamHeader_*);
void RegisterStreamCallback(StreamCallback);
void Jac_Decode_ADPCM(u8*, s16*, s16*, u32, u8, s16*);
BOOL StreamSyncCheckReady(u32);
BOOL StreamSyncCheckReadyID(u32, u32);
BOOL StreamSyncCheckBusy(u32, u32);
int StreamSyncPlayAudio(f32, u32, int, int);
BOOL StreamSyncStopAudio(u32);
void StreamChgPitch(void);
void StreamChgVolume(u32, int, int);
int StreamGetCurrentFrame(u32, u32);
BOOL StreamSetDVDPause(u32, BOOL);
void StreamCheckRemainBuffers(void);
u8 StreamCheckAudioFormat(u32);
void StreamCheckBufferEmpty(void);
void StreamCheckBufferRemainSize(void);
void Stop_DirectPCM(dspch_* dspch);

// Functions linked into from JSystem c++
void Play_DirectPCM(dspch_* dspch, s16* baseAddr, u16 loopStart, u32 length);
u16 Get_DirectPCM_Counter(DSPchannel_* channel);
u32 Get_DirectPCM_Remain(DSPchannel_* channel);

// size 0x10
struct BufControl_ {
	/* 0x00 */ u8 state;
	/* 0x01 */ u8 maxBufCount;
	/* 0x02 */ u8 currentBufIdx;
	/* 0x03 */ u8 activeBufIdx;
	/* 0x04 */ u32 usedSize;
	/* 0x08 */ u32 pos;
	/* 0x0C */ u32 mLength;
};

enum AudioFormat {
	AUDIOFRMT_16BIT_PCM = 2, // Uncompressed 16-bit PCM audio
	AUDIOFRMT_8BIT_PCM  = 3, // Uncompressed 8-bit PCM audio
	AUDIOFRMT_ADPCM     = 4, // ADPCM compressed audio
	AUDIOFRMT_ADPCM4X   = 5, // 4x compressed ADPCM variant
};

// size 0x20
struct StreamHeader_ {
	/* 0x00 */ u32 fileSize;
	/* 0x04 */ u32 sampleCount;
	/* 0x08 */ u16 sampleRate;
	/* 0x0A */ u16 audioFormat;
	/* 0x0C */ u16 _0C;
	/* 0x0E */ u16 frameRate;
	/* 0x10 */ u32 _10[4];
};

union UNION_0x1200 {
	/* 0x00 */ StreamHeader_ header;
	/* 0x00 */ u8 data[0x1200];
};


struct StreamCtrl_ {
	/* 0x0000 */ union UNION_0x1200 data[8];
	s16 leftChanBufs[2][0x1000];
	s16 rightChanBufs[2][0x1000];
	s16 loopBufs[2][0x1000];
	BufControl_ buffCtrl[8];
	BufControl_ buffCtrlExtra[2];
	BufControl_ buffCtrlMain;
	BufControl_ buffCtrlMain2;
	BufControl_ buffCtrlMain3;
	u32 remainingBytes;
	u32 bytesRead;
	u32 chunkSize;
	u32 lastLoadSize;
	u32 samplesDecoded;
	u32 playbackState;
	StreamHeader_ header;
	BOOL autoStart;
	BOOL stopRequested;
	BOOL isPaused;
	BOOL isAtEnd;
	DVDFileInfo fileinfo;
	dspch_* dspch[2];
	u32 totalSamples;
	u32 loopSize;
	u32 _21A04;
	u32 frameCounter;
	u32 controllerId;
	u32 streamId;
	StreamCallback syncCallback;
	s16 leftAdpcmState[4];
	u16 volume[2];
	f32 pitchRatio;
	u8 isFromFile;
};

END_SCOPE_EXTERN_C

#endif
