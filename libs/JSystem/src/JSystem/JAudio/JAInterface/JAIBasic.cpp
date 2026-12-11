#include <JSystem/JAudio/JAInterface/JAIBasic.hpp>
#include <JSystem/JAudio/JAInterface/JAIGlobalParameter.hpp>
#include "JSystem/JAudio/JAInterface/JAIConst.hpp"
#include "JSystem/JAudio/JAInterface/JAIData.hpp"
#include "JSystem/JAudio/JAInterface/JAISound.hpp"
#include "JSystem/JAudio/JAInterface/JAISystemInterface.hpp"
#include "jaudio/aictrl.h"
#include "jaudio/connect.h"
#include "jaudio/dummyrom.h"
#include "jaudio/dvdthread.h"
#include "jaudio/jammain_2.h"
#include "jaudio/memory.h"
#include "jaudio/virload.h"
#include <string.h>

JAIBasic::JAIBasic() {
}


void JAIBasic::startSeSequence()
{
	mSeSequence = nullptr;
	startSoundDirectID(JAISoundID_Type_Sequence | JAISoundID_SeqTwoLevelTracks,
	                   &mSeSequence, nullptr, 1, 4);
}

void JAIBasic::initInterfaceMain() {
    char archivesPath[0x60];

    mData = static_cast<JAIData*>(OSAlloc2(sizeof(JAIData)));
    mData->init();
	mData->mInterface      = this;
	mData->unk204.mInterface = this;
	mData->unk1FC.mInterface = this;
	mData->unk200.mInterface = this;
    fn_8018F394();
	setRegisterTrackCallback();
    Jac_SetMixerLevel(JAIGlobalParameter::inputGainDown, JAIGlobalParameter::outputGainUp);

    mInterfaceHeap = static_cast<ALHeap*>(OSAlloc2(sizeof(ALHeap)));
    initHeap();
    initReadFile();
    initAllocParameter();
    initNullData();
    initSeqsLoadArea();

    strcpy(archivesPath, JAIGlobalParameter::sequenceArchivesPath);
    strcat(archivesPath, JAIGlobalParameter::sequenceArchivesFileName);

    if (mSeqArchiveHeader == nullptr) {
        JV_InitHeader(archivesPath);
    } else {
        JV_InitHeader_M(archivesPath, mSeqArchiveHeader->mData, nullptr);
    }
    Jac_ConnectTableInit();
    Jam_InitRegistTrack();

    mSeqArchiveHandle = JV_GetArchiveHandle(JAIGlobalParameter::sequenceArchivesFileName);
    startSeSequence();
}


void JAIBasic::setRegisterTrackCallback() {
    Jam_RegisterTrackCallback(setParameterSeqSync);
}

struct InitListFileHeader {
    /* 0x00 */ u16 mSequenceArchivesFileNameOffset;
    /* 0x02 */ u16 mBankFileListOffset;
    /* 0x04 */ u16 mWaveBankFileListOffset;
    /* 0x06 */ u16 mSeInfoFileNameOffset;
    /* 0x08 */ u16 mSeqInfoFileNameOffset;
    /* 0x0A */ u16 mStreamInfoFileNameOffset;
};

BOOL JAIBasic::checkInitListFile() {
    if (!JAISystemInterface::checkFileExsistence("JaiInit.bld")) {
        return FALSE;
    }

    void* file = loadDVDFile("JaiInit.bld");
    InitListFileHeader* header = static_cast<InitListFileHeader*>(file);

    if (header != nullptr) {
        strcpy(JAIGlobalParameter::sequenceArchivesFileName, (char*)file + header->mSequenceArchivesFileNameOffset);
        mBankFileList = (JAIInitFileList)((char*)file + header->mBankFileListOffset);
        mWaveBankFileList = (JAIInitFileList)((char*)file + header->mWaveBankFileListOffset);
        strcpy(JAIGlobalParameter::seInfoFileName, (char*)file + header->mSeInfoFileNameOffset);

        // If seperate sound table file names exist, set them up
        if (header->mSeqInfoFileNameOffset != nullptr) {
            strcpy(JAIGlobalParameter::seqInfoFileName, (char*)file + header->mSeqInfoFileNameOffset);
            strcpy(JAIGlobalParameter::streamInfoFileName, (char*)file + header->mStreamInfoFileNameOffset);
            mData->mSeparateSoundTables = true;
        } else {
            mData->mSeparateSoundTables = false;
        }

        return TRUE;
    }
    return FALSE;
}

void JAIBasic::initNullData() {
	JAInullCamera.mPosition->x = 0.0f;
	JAInullCamera.mPosition->y = 0.0f;
	JAInullCamera.mPosition->z = -50.0f;

	JAInullCamera.mPrevPosition->x = 0.0f;
	JAInullCamera.mPrevPosition->y = 0.0f;
	JAInullCamera.mPrevPosition->z = -50.0f;

	Vec up;
	up.x       = 0.0f;
	up.y       = 1.0f;
	up.z       = 0.0f;
	Vec target = JAIConst::dummyZeroVec;
	MTXLookAt(JAIConst::camMtx, JAInullCamera.mPosition, &up, &target);
}

void JAIBasic::initAllocParameter() {
	mSeCancelSwitch = static_cast<u8*>(allocHeap(JAIGlobalParameter::paramSeCategoryMax * sizeof(*mSeCancelSwitch)));
	mSeCategoryVolume = static_cast<f32*>(allocHeap(JAIGlobalParameter::paramSeCategoryMax * sizeof(*mSeCategoryVolume)));

	for (int i = 0; i < JAIGlobalParameter::paramSeCategoryMax; ++i) {
		mSeCancelSwitch[i]   = 0;
		mSeCategoryVolume[i] = 1.0f;
	}

    mData->initData();
}

void JAIBasic::initSeqsLoadArea()
{
	for (int i = 0; i < JAIGlobalParameter::autoHeapMax; ++i) {
		mData->mAutoHeap[i].mPointer
		    = allocHeap(0xC000);
	}
	mData->mStayHeap->mPointer = allocHeap(0x13500);
}

void JAIBasic::fn_8018F394() { }

void JAIBasic::checkDummyPositionBuffer()
{
	JAIDummyVec* it = mData->mDummyVecUsedHead;
	while (it) {
		JAIDummyVec* next = it->mNext;
		--it->mLifeTime;
		if (it->mLifeTime == 0 || !it->mSound) {
			it->mSound->stop(0);
			releaseDummyVecPointer(it);
		}
		it = next;
	}
}

void JAIBasic::initHeap() {
	u8* heap = (u8*)OSAlloc2(JAIGlobalParameter::interfaceHeapSize);
	Nas_HeapInit(mInterfaceHeap, heap, JAIGlobalParameter::interfaceHeapSize);

    mMotherHeap = static_cast<jaheap_*>(allocHeap(sizeof(jaheap_)));

	if (JAIGlobalParameter::motherHeapSize != 0) {
		Jac_InitMotherHeap(mMotherHeap, (u32)ARAlloc2(JAIGlobalParameter::motherHeapSize), JAIGlobalParameter::motherHeapSize, 0);
	}
}

void* JAIBasic::allocHeap(u32 size) {
    return Nas_HeapAlloc(mInterfaceHeap, size);
}

void* JAIBasic::loadDVDFile(char* pFilename)
{
	u32 size = Jac_CheckFile(pFilename);
	if (!size) {
		return nullptr;
	} else {
		void* result = allocHeap(size);
        u8* result2 = static_cast<u8*>(result);

		Jac_LoadFile(pFilename, result2);
		return result2;
	}
}
