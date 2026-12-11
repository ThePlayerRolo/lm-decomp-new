#ifndef JAIBASIC_HPP
#define JAIBASIC_HPP

#include <JSystem/JAudio/JAInterface/JAICamera.hpp>

class JAISound;
class JAIActor;
class JAIData;
class JAIDummyVec;
struct seqp_;
struct ALHeap;
struct jaheap_;

#define AUDIO_CAMERA_MAX 4
#define INIT_FILE_LIST_ENTRY_MAX_SIZE 48

// Name based on functions its used in
typedef char JAIInitFileListEntry[INIT_FILE_LIST_ENTRY_MAX_SIZE];
typedef JAIInitFileListEntry* JAIInitFileList;

extern JAICamera JAInullCamera;

// No official symbols from other games mention this, but its structure is required for matching
struct JAISeqArchiveHeader {
    /* 0x0 */ u8* mData;
    /* 0x4 */ u32 mSize;
};

class JAIBasic {
public:
	JAIBasic();
	~JAIBasic();

public:
    /* 0x00 */ JAIData* mData;
    /* 0x04 */ u32 _4;
public:
    virtual void vt_08();
    virtual void vt_0C();
    virtual f32 getMapInfoFxParameter(u32 param);
	virtual void setSeExtParameter(JAISound* sound);
	virtual void setRegisterTrackCallback();

    void startSeSequence();
    void initInterfaceMain();
    void initReadFile();
    BOOL checkInitListFile();

    void fn_8018F394();

    void initNullData();
    void initAllocParameter();
    void initSeqsLoadArea();
    void checkDummyPositionBuffer();

	void startSoundDirectID(u32 id, JAISound** sound, JAIActor* actor, u32 param, u8 flag);
    void stopSoundHandle(JAISound* sound, u32 fadeout);

    void releaseDummyVecPointer(JAIDummyVec* vec);

    u32 changeIDToCategory(u32 id);
    static u16 setParameterSeqSync(seqp_*, u16);
    u8 getSoundPrioity(void* param);
    u32 getSoundSwBit(void* param);
    void initHeap();
    void* allocHeap(u32 size);
    void* loadDVDFile(char*);
public:
    static JAIBasic* basic;

public:
    /* 0x008 */ JAICamera mAudioCameras[AUDIO_CAMERA_MAX];
    /* 0x03C */ u8 mAudioCameraMax;
    /* 0x03D */ u8 _3D[0x41 - 0x3D];
    /* 0x041 */ u8 _41;
    /* 0x042 */ u8 _42[0x44 - 0x42];
    /* 0x044 */ u8* mSeCancelSwitch;
    /* 0x048 */ u8 _48[0x54 - 0x48];
    /* 0x054 */ f32* mSeCategoryVolume;
    /* 0x058 */ u32 mSeqArchiveHandle;
    /* 0x05C */ u8 _5C[0x64 - 0x5C];
    /* 0x064 */ JAISound* mSeSequence;
    /* 0x068 */ JAIInitFileList mBankFileList;
    /* 0x06C */ JAIInitFileList mWaveBankFileList;
    /* 0x070 */ u8 _70[0x84 - 0x70];
    /* 0x084 */ JAISeqArchiveHeader* mSeqArchiveHeader;
    /* 0x088 */ u8 _88[0x9C - 0x88];
    /* 0x09C */ ALHeap* mInterfaceHeap;
    /* 0x0A0 */ jaheap_* mMotherHeap;
};

#endif
