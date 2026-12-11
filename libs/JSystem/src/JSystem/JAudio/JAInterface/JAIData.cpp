#include <JSystem/JAudio/JAInterface/JAIData.hpp>
#include "JSystem/JAudio/JAInterface/JAIBasic.hpp"
#include "JSystem/JAudio/JAInterface/JAIGlobalParameter.hpp"
#include "JSystem/JAudio/JAInterface/JAIParameters.hpp"
#include "JSystem/JAudio/JAInterface/JAISound.hpp"
#include "JSystem/JAudio/JAInterface/JAISystemInterface.hpp"




void JAIData::initLinkBuffer(JAILinkBuffer* linkBuffer, u32 param)
{
	int i;
	u32 thing = mInterface->mAudioCameraMax * 0x1C;

	linkBuffer->mFreeHead = linkBuffer->mStorage;
	linkBuffer->mUsedHead = nullptr;

	linkBuffer->mStorage[0].mPrevSound = nullptr;
	linkBuffer->mStorage[0].mNextSound = &linkBuffer->mStorage[1];
	linkBuffer->mStorage[0].mInterface             = &mInterface;
	linkBuffer->mStorage[0].mState     = SOUNDSTATE_Inactive;
	linkBuffer->mStorage[0].mCameraPositionInfo
	    = (JAISound::CameraPositionInfo*)mInterface->allocHeap(thing);
	for (i = 1; i < param - 1; ++i) {
		linkBuffer->mStorage[i].mPrevSound = &linkBuffer->mStorage[i - 1];
		linkBuffer->mStorage[i].mNextSound = &linkBuffer->mStorage[i + 1];
		linkBuffer->mStorage[i].mInterface             = linkBuffer->mStorage[0].mInterface;
		linkBuffer->mStorage[i].mState     = SOUNDSTATE_Inactive;
		linkBuffer->mStorage[i].mCameraPositionInfo
		    = (JAISound::CameraPositionInfo*)mInterface->allocHeap(thing);
	}
	linkBuffer->mStorage[i].mPrevSound = &linkBuffer->mStorage[i - 1];
	linkBuffer->mStorage[i].mNextSound = nullptr;
	linkBuffer->mStorage[i].mInterface             = &mInterface;
	linkBuffer->mStorage[i].mState     = SOUNDSTATE_Inactive;
	linkBuffer->mStorage[i].mCameraPositionInfo
	    = (JAISound::CameraPositionInfo*)mInterface->allocHeap(thing);
}

void JAIData::initSeqParaLinkBuffer()
{
	int i;

	mSeqParameterFreeHead = &mSeqParameterBuffer[0];
	mSeqParameterUsedHead = nullptr;

	mSeqParameterBuffer[0].mPrev = nullptr;
	mSeqParameterBuffer[0].mNext = mSeqParameterBuffer + 1;

	for (i = 1; i < JAIGlobalParameter::seqControlBufferMax - 1; ++i) {
		mSeqParameterBuffer[i].mPrev = &mSeqParameterBuffer[i - 1];
		mSeqParameterBuffer[i].mNext = &mSeqParameterBuffer[i + 1];
	}
	mSeqParameterBuffer[i].mPrev = &mSeqParameterBuffer[i - 1];
	mSeqParameterBuffer[i].mNext = nullptr;

	for (int i = 0; i < JAIGlobalParameter::seqControlBufferMax; ++i)
		initSeqParameter(&mSeqParameterBuffer[i]);
}

void JAIData::initSeqParameter(JAISeqParameter* param)
{
	param->mWaitSceneSet        = 0;
	param->mTempo.mCurrentValue = 1.0f;
	param->mTempo.mMoveCounter  = 0;
	param->mPauseMode           = 0;
	param->_1756              = 0;

	param->mPortUpdate   = 0;
	param->mVolumeUpdate = 0;
	param->mPanUpdate    = 0;
	param->mPitchUpdate  = 0;

	param->mTrackVolumeUpdate = 0;
	param->mTrackPanUpdate    = 0;
	param->mTrackPitchUpdate  = 0;
	param->mTrackFxmixUpdate  = 0;
	param->mTrackDolbyUpdate  = 0;
	param->mTrackFirUpdate    = 0;
	param->mTrackPortUpdate   = 0;

	for (u32 i = 0; i < JAIGlobalParameter::seqTrackMax; ++i) {
		param->mTrackVolume[i].mCurrentValue = 1.0f;
		param->mTrackPan[i].mCurrentValue    = 0.5f;
		param->mTrackPitch[i].mCurrentValue  = 1.0f;
		param->mTrackFxmix[i].mCurrentValue  = 0.0f;
		param->mTrackDolby[i].mCurrentValue  = 0.0f;
		param->mTrackFir[i].mCurrentValue    = 0.0f;

		param->mTrackVolume[i].mTargetValue = 1.0f;
		param->mTrackPan[i].mTargetValue    = 0.5f;
		param->mTrackPitch[i].mTargetValue  = 1.0f;
		param->mTrackFxmix[i].mTargetValue  = 0.0f;
		param->mTrackDolby[i].mTargetValue  = 0.0f;
		param->mTrackFir[i].mTargetValue    = 0.0f;

		param->mTrackVolume[i].mMoveCounter = 0;
		param->mTrackPan[i].mMoveCounter    = 0;
		param->mTrackPitch[i].mMoveCounter  = 0;
		param->mTrackFxmix[i].mMoveCounter  = 0;
		param->mTrackDolby[i].mMoveCounter  = 0;
		param->mTrackFir[i].mMoveCounter    = 0;

		param->mMuteBits[i].mCurrent    = 0;
		param->mMuteBits[i].mEnable     = 0;
		param->mTrackInterruptSwitch[i] = 0;

		for (u32 j = 0; j < 16; ++j)
			param->mTrackPortData[i][j] = 0;
	}

	for (u32 i = 0; i < 16; ++i) {
		param->mPortData[i].mCurrentValue = 0.0f;
	}

	for (u32 i = 0; i < 20; ++i) {
		param->mVolume[i].mCurrentValue = 1.0f;
		param->mPan[i].mCurrentValue    = 0.5f;
		param->mPitch[i].mCurrentValue  = 1.0f;
		param->mFxmix[i].mCurrentValue  = 0.0f;
		param->mDolby[i].mCurrentValue  = 0.0f;

		param->mVolume[i].mTargetValue = 1.0f;
		param->mPan[i].mTargetValue    = 0.5f;
		param->mPitch[i].mTargetValue  = 1.0f;
		param->mFxmix[i].mTargetValue  = 0.0f;
		param->mDolby[i].mTargetValue  = 0.0f;

		param->mVolume[i].mMoveCounter = 0;
		param->mPan[i].mMoveCounter    = 0;
		param->mPitch[i].mMoveCounter  = 0;
		param->mFxmix[i].mMoveCounter  = 0;
		param->mDolby[i].mMoveCounter  = 0;
	}
}

void JAIData::initSePara(JAISeParameter* param)
{
	//f32 dolby = JAIGlobalParameter::seDolbyCenterValue / 127.0f;
	for (int i = 0; i < 8; ++i) {
		param->mVolume[i].mCurrentValue = 1.0f;
		param->mPan[i].mCurrentValue    = 0.5f;
		param->mPitch[i].mCurrentValue  = 1.0f;
		param->mFxmix[i].mCurrentValue  = 0.0f;
		param->mFir[i].mCurrentValue    = 0.0f;
		param->mDolby[i].mCurrentValue  = 0.0f;

		param->mVolume[i].mMoveCounter = 0;
		param->mPan[i].mMoveCounter    = 0;
		param->mPitch[i].mMoveCounter  = 0;
		param->mFxmix[i].mMoveCounter  = 0;
		param->mFir[i].mMoveCounter    = 0;
		param->mDolby[i].mMoveCounter  = 0;
	}
	param->mVolume[7].mCurrentValue = -1.0f;
	param->mPan[7].mCurrentValue    = -1.0f;
	param->mPitch[7].mCurrentValue  = -1.0f;
	param->mFxmix[7].mCurrentValue  = -1.0f;
	param->mFir[7].mCurrentValue    = -1.0f;
	param->mDolby[7].mCurrentValue  = -1.0f;

	param->mVolumePointer = nullptr;
	param->mPanPointer    = nullptr;
	param->mPitchPointer  = nullptr;
	param->mFxmixPointer  = nullptr;
	param->mFirPointer    = nullptr;
	param->mDolbyPointer  = nullptr;

	param->mPortUpdate = 0;
}

void JAIData::initStreamParaLinkBuffer()
{
	int i;

	mStreamParameterFreeHead = &mStreamParameterBuffer[0];
	mStreamParameterUsedHead = nullptr;

	mStreamParameterBuffer[0].mPrev = nullptr;
	mStreamParameterBuffer[0].mNext = &mStreamParameterBuffer[1];
	for (i = 1; i < JAIGlobalParameter::streamParameterBufferMax - 1; ++i) {
		mStreamParameterBuffer[i].mPrev = &mStreamParameterBuffer[i - 1];
		mStreamParameterBuffer[i].mNext = &mStreamParameterBuffer[i + 1];
	}
	mStreamParameterBuffer[i].mPrev = &mStreamParameterBuffer[i - 1];
	mStreamParameterBuffer[i].mNext = nullptr;

	for (int i = 0; i < JAIGlobalParameter::streamParameterBufferMax; ++i)
		initStreamParameter(&mStreamParameterBuffer[i]);
}

void JAIData::initStreamParameter(JAIStreamParameter* param)
{
	param->mPauseMode    = 0;
	param->mStreamMode   = 0;
    param->mUpdateData = nullptr;
	param->mVolumeUpdate = 0;
	param->mPitchUpdate  = 0;

	for (u32 i = 0; i < 20; ++i) {
		param->mVolume[i].mCurrentValue = 1.0f;
		param->mVolume[i].mTargetValue  = 1.0f;
		param->mVolume[i].mMoveCounter  = 0;
		param->mPitch[i].mCurrentValue  = 1.0f;
		param->mPitch[i].mTargetValue   = 1.0f;
		param->mPitch[i].mMoveCounter   = 0;
	}
}

void JAIData::initSeqTrackInfoParameter(u32 param)
{
	mSeqTrackInfo[param].mSeqVolume = 1.0f;
	mSeqTrackInfo[param].mSeqPan    = 0.5f;
	mSeqTrackInfo[param].mSeqPitch  = 1.0f;
	mSeqTrackInfo[param].mSeqFxmix  = 0.0f;
	mSeqTrackInfo[param].mSeqDolby  = 0.0f;
	for (int i = 0; i < JAIGlobalParameter::seqTrackMax; ++i) {
		mSeqTrackInfo[param].mTrackVolume[i]       = 1.0f;
		mSeqTrackInfo[param].mTrackPan[i]          = 64.0f;
		mSeqTrackInfo[param].mTrackPitch[i]        = 1.0f;
		mSeqTrackInfo[param].mTrackFxmix[i]        = 0.0f;
		mSeqTrackInfo[param].mTrackDolby[i]        = 0.0f;
	}
}
