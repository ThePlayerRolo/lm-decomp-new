#include "JSystem/JAudio/JAInterface/JAIBasic.hpp"
#include "JSystem/JAudio/JAInterface/JAIGlobalParameter.hpp"
#include "JSystem/JAudio/JAInterface/JAIParameters.hpp"
#include "JSystem/JAudio/JAInterface/JAISystemInterface.hpp"
#include "jaudio/jammain_2.h"
#include <JSystem/JAudio/JAInterface/JAISound.hpp>


JAISound::JAISound() {
    mCustomParameter = nullptr;
    mState = 0;
    mWaitTimer  = 10;
    _1C = 0;
}

BOOL JAISound::initMoveParameter(JAIMoveParaSet* pSet, f32 target, u32 moveTime)
{
	if (pSet->mMoveCounter == 0 && pSet->mCurrentValue == target)
		return FALSE;

	if (pSet->mMoveCounter != 0 && pSet->mTargetValue == target)
		return FALSE;

	pSet->mTargetValue = target;
	if (moveTime == 0) {
		pSet->mCurrentValue = target;
		return FALSE;
	}

	if (moveTime == 1)
		pSet->mMoveAmount = pSet->mCurrentValue - pSet->mTargetValue;
	else
		pSet->mMoveAmount
		    = (pSet->mCurrentValue - pSet->mTargetValue) / (f32)moveTime;
	pSet->mMoveCounter = moveTime;

	return TRUE;
}

u32 JAISound::getSeCategoryNumber() {
    return getBasic()->changeIDToCategory(mSoundID);
}

u32 JAISound::fn_80197E38(u32 bit) {
    fn_80197D0C();

	JAIBasic* basic = getBasic();

    return basic->getSoundSwBit(mInfo) & bit;
}

void JAISound::release() {
	*mMainSoundPPointer = nullptr;
	mMainSoundPPointer  = nullptr;
}

void JAISound::setSeqInterVolume(u8 param, f32 volume, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (getSeqParameter()->mUpdateData) {
		getSeqParameter()->mUpdateData->_8 |= 0x40000;
	}

	int ret = initMoveParameter(&getSeqParameter()->mVolume[param], volume,
	                            moveTime);
	if (ret != 0)
		getSeqParameter()->mVolumeUpdate |= 1 << param;
}

void JAISound::setSeqInterPan(u8 param, f32 pan, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x80000;

	int ret = initMoveParameter(&getSeqParameter()->mPan[param], pan, moveTime);
	if (ret != 0)
		getSeqParameter()->mPanUpdate |= 1 << param;

}

void JAISound::setSeqInterPitch(u8 param, f32 pitch, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x100000;

	int ret
	    = initMoveParameter(&getSeqParameter()->mPitch[param], pitch, moveTime);
	if (ret != 0)
		getSeqParameter()->mPitchUpdate |= 1 << param;

}

void JAISound::setSeqInterFxmix(u8 param, f32 fxmix, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x200000;

	int ret
	    = initMoveParameter(&getSeqParameter()->mFxmix[param], fxmix, moveTime);
	if (ret != 0)
		getSeqParameter()->mFxmixUpdate |= 1 << param;
}

void JAISound::setSeqTempoProportion(f32 tempo, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	int ret = initMoveParameter(&getSeqParameter()->mTempo, tempo, moveTime);

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x4;
}

void JAISound::setSeqPortData(u8 param_1, u16 param_2, u32 param_3)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x10;

	if (getSeqParameter()->mPortData[param_1].mCurrentValue == 0.0f
	    && mState >= SOUNDSTATE_Started) {
		u16 local_38;
		Jam_ReadPortApp(getSeqParameter()->mSeqHandle,
		                                param_1 << 16, &local_38);
		getSeqParameter()->mPortData[param_1].mCurrentValue = local_38;
	}

	// possible bug? this is missing the ret != 0 check
	int ret = initMoveParameter(&getSeqParameter()->mPortData[param_1], param_2,
	                            param_3);
	getSeqParameter()->mPortUpdate |= 1 << param_1;

}


void JAISound::setTrackVolume(u8 param, f32 volume, u32 moveTime)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

    if (moveTime == 0) {
        moveTime++;
    }

	if (getSeqParameter()->mUpdateData) {
		getSeqParameter()->mUpdateData->_8 |= 0x40;
	}

	int ret = initMoveParameter(&getSeqParameter()->mTrackVolume[param], volume,
	                            moveTime);
	if (ret != 0)
		getSeqParameter()->mTrackVolumeUpdate |= 1 << param;
}

void JAISound::setTrackMuteSwitch(u8 param, u8 target) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

    getSeqParameter()->mMuteBits[param].mTarget = target;
    getSeqParameter()->mMuteBits[param].mEnable = true;

	if (getSeqParameter()->mUpdateData) {
		getSeqParameter()->mUpdateData->_8 |= 0x20;
	}
}

void JAISound::setTrackMuteSwitchMulti(u8 param, u8 target) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	for (u8 i = 0; i < (u32)JAIGlobalParameter::seqTrackMax; i++) {

		if (((param & 1 << i) == 0))
			continue;

		if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
			continue;

		if (!getSeqParameter())
			continue;

		getSeqParameter()->mMuteBits[param].mTarget = target;
		getSeqParameter()->mMuteBits[param].mEnable = true;

		if (getSeqParameter()->mUpdateData) {
			getSeqParameter()->mUpdateData->_8 |= 0x20;
		}
	}

}


void JAISound::setTrackInterruptSwitch(u8 param, u8 target) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	getSeqParameter()->mTrackInterruptSwitch[param] = target;

	if (getSeqParameter()->mUpdateData) {
		getSeqParameter()->mUpdateData->_8 |= 0x800000;
	}
}

void JAISound::setTrackPan(u8 param, f32 pan, u32 moveTime) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (moveTime == 0)
		moveTime++;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x80;

	int ret = initMoveParameter(&getSeqParameter()->mTrackPan[param], pan, moveTime);
	if (ret != 0)
		getSeqParameter()->mTrackPanUpdate |= 1 << param;
}

void JAISound::setTrackPitch(u8 param, f32 pitch, u32 moveTime) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (moveTime == 0)
		moveTime++;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x200;

	int ret
	    = initMoveParameter(&getSeqParameter()->mTrackPitch[param], pitch, moveTime);
	if (ret != 0)
		getSeqParameter()->mTrackPitchUpdate |= 1 << param;
}

void JAISound::setTrackFxmix(u8 param, f32 fxmix, u32 moveTime) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (moveTime == 0)
		moveTime++;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x800;

	int ret
	    = initMoveParameter(&getSeqParameter()->mTrackFxmix[param], fxmix, moveTime);
	if (ret != 0)
		getSeqParameter()->mTrackFxmixUpdate |= 1 << param;
}

void JAISound::setTrackDolby(u8 param, f32 dolby, u32 moveTime) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (mBasicWrapper->mBasic->_41 != 2) {
		if (getSeqParameter()->mTrackDolby[param].mCurrentValue != 0.0f) {
			dolby = 0.0f;
		} else {
			return;
		}
	}

	if (moveTime == 0)
		moveTime++;

	if (getSeqParameter()->mUpdateData)
		getSeqParameter()->mUpdateData->_8 |= 0x100;

	int ret
		= initMoveParameter(&getSeqParameter()->mTrackDolby[param], dolby, moveTime);

	if (ret != 0)
		getSeqParameter()->mTrackDolbyUpdate |= 1 << param;
}

void JAISound::setTrackPortData(u8 param_1, u8 param_2, u16 param_3) {
}


JAISeqParameter* JAISound::getSeqParameter() {
	return (JAISeqParameter*)mCustomParameter;
}

u32 JAISound::getTrackPortRoute(u8 param_1, u8 param_2)
{
	if (mSoundID & JAISoundID_SeqTwoLevelTracks)
		return (param_1 >> 4) + 0x20000000 + ((param_1 & 0xF) << 4)
		       + (param_2 << 16);
	return (param_1 & 0xf) + 0x10000000 + (param_2 << 16);
}
