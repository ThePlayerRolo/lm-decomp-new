#include <JSystem/JAudio/JAInterface/JAISound.hpp>
#include "JSystem/JAudio/JAInterface/JAIBasic.hpp"
#include "JSystem/JAudio/JAInterface/JAIData.hpp"
#include "JSystem/JAudio/JAInterface/JAIGlobalParameter.hpp"
#include "JSystem/JAudio/JAInterface/JAIParameters.hpp"
#include "JSystem/JAudio/JAInterface/JAISystemInterface.hpp"
#include <JSystem/JAudio/JAInterface/JAIGFrameStream.hpp>
#include <jaudio/jammain_2.h>
#include <jaudio/random.h>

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
    return getInterface()->changeIDToCategory(mSoundID);
}

JAISoundTable* JAISound::getDataInfoHeader() {
	static JAISoundTable* _info;

	switch (mSoundID & JAISoundID_TypeMask) {
		case JAISoundID_Type_Se:
			_info =  &getInterface()->mData->mSeTable;
			break;
		case JAISoundID_Type_Sequence:
			_info =  &getInterface()->mData->mSeqTable;
			break;
		case JAISoundID_Type_Stream:
			_info =  &getInterface()->mData->mStreamTable;
			break;
	}

	return _info;
}

u32 JAISound::getSwBit() {
	JAISoundTable* info = getDataInfoHeader();

	return getInterface()->getSoundSwBit(mInfo);
}

u32 JAISound::checkSwBit(u32 bit) {
    return getSwBit() & bit;
}

u8 JAISound::getInfoPriority() {
	JAISoundTable* info = getDataInfoHeader();

	return getInterface()->getSoundPrioity(mInfo);
}

void JAISound::release() {
	*mMainSoundPPointer = nullptr;
	mMainSoundPPointer  = nullptr;
}

void JAISound::start(u32 param_1) {
	setPrepareFlag(0);
	_10 = param_1;
}

void JAISound::stop(u32 fadeout) {
	JAISound* trackTmp = this;

	if (trackTmp != nullptr) {
		getInterface()->stopSoundHandle(trackTmp, fadeout);
	}
}

void JAISound::setVolume(f32 param_1, u32 param_2, u8 param_3)
{
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqInterVolume(param_3, param_1, param_2);
		break;
	case JAISoundID_Type_Se:
		setSeInterVolume(param_3, param_1, param_2, 0);
		break;
	case JAISoundID_Type_Stream:
		setStreamInterVolume(param_3, param_1, param_2);
		break;
	}
}

void JAISound::setPan(f32 param_1, u32 param_2, u8 param_3)
{
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqInterPan(param_3, param_1, param_2);
		break;
	case JAISoundID_Type_Se:
		setSeInterPan(param_3, param_1, param_2, 0);
		break;
	case JAISoundID_Type_Stream:
		break;
	}
}

void JAISound::setPitch(f32 param_1, u32 param_2, u8 param_3)
{
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqInterPitch(param_3, param_1, param_2);
		break;
	case JAISoundID_Type_Se:
		setSeInterPitch(param_3, param_1, param_2, 0.0f);
		break;
	case JAISoundID_Type_Stream:
		setStreamInterPitch(param_3, param_1, param_2);
		break;
	}
}

void JAISound::setFxmix(f32 param_1, u32 param_2, u8 param_3) {
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqInterFxmix(param_3, param_1, param_2);
		break;
	case JAISoundID_Type_Se:
		setSeInterFxmix(param_3, param_1, param_2, 0.0f);
		break;
	case JAISoundID_Type_Stream:
		break;
	}
}

void JAISound::setTempoProportion(f32 param_1, u32 param_2)
{
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqTempoProportion(param_1, param_2);
		break;
	case JAISoundID_Type_Se:
		break;
	case JAISoundID_Type_Stream:
		break;
	}
}

void JAISound::setPortData(u8 param_1, u16 param_2)
{
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqPortData(param_1, param_2, 0);
		break;
	case JAISoundID_Type_Se:
		setSePortData(param_1, param_2);
		break;
	}
}

void JAISound::setPrepareFlag(u8 prepareFlag) {
	switch (mSoundID & JAISoundID_TypeMask) {
	case JAISoundID_Type_Sequence:
		setSeqPrepareFlag(prepareFlag);
		break;
	case JAISoundID_Type_Stream:
		setStreamPrepareFlag(prepareFlag);
		break;
	}
}

f32 JAISound::setDistanceVolumeCommon(f32 param_1, u8 param_2) {
    f32 var1;
    if (mCameraIdx != 4) {
        var1 = mCameraPositionInfo[mCameraIdx].mCameraDistance;
    } else {
        var1 = mCameraPositionInfo[0].mCameraDistance;
        for (u8 i = 1; i < getInterface()->mAudioCameraMax; i++)
            if (mCameraPositionInfo[i].mCameraDistance < var1)
                var1 = mCameraPositionInfo[i].mCameraDistance;
    }

    if (var1 < JAIGlobalParameter::maxVolumeDistance)
        return 1.0f;

    var1 -= JAIGlobalParameter::maxVolumeDistance;
    f32 var2 = param_1 - JAIGlobalParameter::maxVolumeDistance;

    if (param_2 > 3)
        var2 /= 1 << ((param_2 & 3) + 1);
    else if (param_2 != 0)
        var2 *= 1 << (param_2 & 3);

    if (var1 < var2) {
        if (param_2 > 3)
            return 1.0f - var1 / var2;
        else
            return JAIGlobalParameter::minDistanceVolume + (1.0f - JAIGlobalParameter::minDistanceVolume) * (1.0f - var1 / var2);
    } else {
        if (param_2 > 3)
            return 0.0f;
        else
            return JAIGlobalParameter::minDistanceVolume;
    }
}

f32 JAISound::setDistancePanCommon() {
    f32 result;
    if (getInterface()->mAudioCameraMax == 1) {
        CameraPositionInfo& info = mCameraPositionInfo[0];

        f32 distanceX = std::fabsf(info.mCamSpacePos.x);
        f32 distanceZ = std::fabsf(info.mCamSpacePos.z);

        if (distanceX < 1.0f && distanceZ < 1.0f)
            return 0.5f;

        if (500.0f < distanceX)
            distanceX = 500.0f;

        if (500.0f < distanceZ)
            distanceZ = 500.0f;

        f32 pan;
        if (info.mCamSpacePos.x == 0.0f && info.mCamSpacePos.z == 0.0f) {
            pan = 0.5f;
        } else if (info.mCamSpacePos.x > 0.0f && distanceX >= distanceZ) {
            pan = 1.0f - (1000.0f - distanceX) / (12.0f * (1000.0f - distanceZ));
        } else if (info.mCamSpacePos.x <= 0.0f && distanceX >= distanceZ) {
            pan = (1000.0f - distanceX) / (12.0f * (1000.0f - distanceZ));
        } else {
            pan = info.mCamSpacePos.x / (2.4f * distanceZ) + 0.5f;
        }

        result = pan;
    } else if (mCameraIdx != 4) {
        result = mCameraIdx & 1;
    } else {
        result = 0.5f;
    }

    return result;
}

f32 JAISound::setPositionDopplarCommon(u32 param_1) {
    VecPtr camPos = getInterface()->mAudioCameras->mPosition;
    VecPtr prevCamPos = getInterface()->mAudioCameras->mPrevPosition;

    // BUG: mixing world space positions (camera) with camera space positions
    // (the sound) so the doppler effect is not physically correct
    f32 toCam_x = camPos->x - mCameraPositionInfo->mCamSpacePos.x;
    f32 toCam_y = camPos->y - mCameraPositionInfo->mCamSpacePos.y;
    f32 toCam_z = camPos->z - mCameraPositionInfo->mCamSpacePos.z;

    f32 velDiff_x = (camPos->x - prevCamPos->x) - (mCameraPositionInfo->mCamSpacePos.x - mCameraPositionInfo->mPrevCamSpacePos.x);
    f32 velDiff_y = (camPos->y - prevCamPos->y) - (mCameraPositionInfo->mCamSpacePos.y - mCameraPositionInfo->mPrevCamSpacePos.y);
    f32 velDiff_z = (camPos->z - prevCamPos->z) - (mCameraPositionInfo->mCamSpacePos.z - mCameraPositionInfo->mPrevCamSpacePos.z);

    f32 lenSq = toCam_x * toCam_x + toCam_y * toCam_y + toCam_z * toCam_z;
    f32 len = std::sqrtf(lenSq);

    f32 diff3_x = toCam_x + velDiff_x;
    f32 diff3_y = toCam_y + velDiff_y;
    f32 diff3_z = toCam_z + velDiff_z;

    f32 lenSq2 = diff3_x * diff3_x + diff3_y * diff3_y + diff3_z * diff3_z;

    f32 result = 1.0f / (1.0f - (len - std::sqrtf(lenSq2)) / (3200.0f / ((param_1 >> JAISeSwBit_DopplarLevelShift) * (param_1 >> JAISeSwBit_DopplarLevelShift))));

    if (result < 0.1f)
        result = 0.1f;
    else if (result > 2.0f)
        result = 2.0f;

    return result;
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

	if (getInterface()->_41 != 2) {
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
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	if (!getSeqParameter()->mUpdateData)
		return;

	if (getSeqParameter()->mTrackPortData[param_1][param_2] == param_3)
		return;

	if (mState >= SOUNDSTATE_Playing) {
		Jam_WritePortApp(getSeqParameter()->mSeqHandle, getTrackPortRoute(param_1, param_2), param_3);
	} else {
		getSeqParameter()->mUpdateData->_8 |= 0x00001000;
		getSeqParameter()->mTrackPortUpdate |= 1 << param_1;
	}
	getSeqParameter()->mTrackPortData[param_1][param_2] = param_3;

}

void JAISound::setSeInterMovePara(JAIMoveParaSet* set, u32 moveTime)
{
	if (set->mCurrentValue != set->mTargetValue) {
		if (moveTime == 0) {
			set->mCurrentValue = set->mTargetValue;
		} else {
			set->mMoveCounter = moveTime;
			set->mMoveAmount
			    = (set->mTargetValue - set->mCurrentValue) / moveTime;
		}
	}
}

void JAISound::setSeInterRandomPara(f32* target, u32 random, f32 min, f32 max)
{
	f32 rnd = ((f32)((GetRandom_u32() % (random * 2)) + 1) - (f32)random) / 1000.0f;
	if (*target + rnd > max) {
		*target = max;
	} else if (*target < min - rnd) {
		*target = min;
	} else {
		*target += rnd;
	}
}

void JAISound::setSeInterVolume(u8 param, f32 volume, u32 moveTime, u8 random)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;

	JAIMoveParaSet* set = &getSeParameter()->mVolume[param];
	set->mTargetValue   = volume;
	if (random != 0) {
		u32 rnd = (random * 1000) / 127U;
		setSeInterRandomPara(&set->mTargetValue, rnd, 0.0f, 1.0f);
	}

	setSeInterMovePara(set, moveTime);
}

void JAISound::setSeInterPan(u8 param, f32 pan, u32 moveTime, u8 random)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;

	JAIMoveParaSet* set = &getSeParameter()->mPan[param];
	set->mTargetValue   = pan;
	if (random != 0) {
		u32 rnd = (random * 1000) / 127U;
		setSeInterRandomPara(&set->mTargetValue, rnd, 0.0f, 1.0f);
	}

	setSeInterMovePara(set, moveTime);
}

void JAISound::setSeInterFxmix(u8 param, f32 fxmix, u32 moveTime, u8 random)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;

	JAIMoveParaSet* set = &getSeParameter()->mFxmix[param];
	set->mTargetValue   = fxmix;
	if (random != 0) {
		u32 rnd = (random * 1000) / 127U;
		setSeInterRandomPara(&set->mTargetValue, rnd, 0.0f, 1.0f);
	}

	setSeInterMovePara(set, moveTime);
}

void JAISound::setSeInterDolby(u8 param_1, f32 param_2, u32 param_3, u8 param_4)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;

	JAIMoveParaSet* set = &getSeParameter()->mDolby[param_1];
	set->mTargetValue   = param_2;
	if (param_4 != 0) {
		u32 uVar5 = (param_4 * 1000) / 127U;
		setSeInterRandomPara(&set->mTargetValue, uVar5, 0.0f, 1.0f);
	}

	setSeInterMovePara(set, param_3);
}

void JAISound::setSeInterPitch(u8 param_1, f32 param_2, u32 param_3,
                               f32 param_4)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;

	JAIMoveParaSet* set = &getSeParameter()->mPitch[param_1];
	set->mTargetValue   = param_2;
	if (param_4 != 0) {
		u32 uVar5 = (param_4 * 1000);
		setSeInterRandomPara(&set->mTargetValue, uVar5, 0.1f, 16.0f);
	}

	setSeInterMovePara(set, param_3);
}

void JAISound::setSePortData(u8 param_1, u16 param_2) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Se)
		return;

	if (!getSeParameter())
		return;


	if (mState == SOUNDSTATE_Stored) {
		getSeParameter()->mPortData[param_1] = param_2;
		getSeParameter()->mPortUpdate |= 1 << param_1;
	} else {
		getInterface()->mSeSequence->setTrackPortData(mTrack, param_1, param_2);
	}
}

void JAISound::setSeDistanceParameters() {
	u32 uVar2 = 3;

	if (mState == SOUNDSTATE_Prepared)
		uVar2 = 0;

	for (u8 i = 0; i < getInterface()->mAudioCameraMax; i++) {
		mCameraPositionInfo[i].mCameraDistance = std::sqrtf(mCameraPositionInfo[i].mCameraDistance);
	}

	setSeDistanceVolume(uVar2);
	setSeDistancePan(uVar2);
	setSeDistancePitch(uVar2);
	setSePositionDopplar();
	setSeDistanceFxmix(uVar2);
	setSeDistanceFir(uVar2);

	if (!checkSwBit(JAISeSwBit_NoMapFxmix)) {
		setFxmix(getInterface()->getMapInfoFxParameter(mActorGroundNumber), 0, 2);
	}

	setSeDistanceDolby(uVar2);
 }

void JAISound::setSeDistanceVolume(u32 param_1) {
	f32 volume;
	if (!checkSwBit(JAISeSwBit_NoDistanceVolume)) {
		volume = setDistanceVolumeCommon(JAIGlobalParameter::distanceMax,
		    checkSwBit(JAISeSwBit_DistanceVolumeCurveMask)
		        >> JAISeSwBit_DistanceVolumeCurveShift);
	} else {
		volume = 1.0f;
	}

	setSeInterVolume(4, volume, param_1, 0);
}
void JAISound::setSeDistancePan(u32 param_1) {
	f32 pan = setDistancePanCommon();

	setSeInterPan(4, pan, param_1, 0);
}

void JAISound::setSeDistancePitch(u32 param_1) {
	f32 pitch = 1.0f;
	if (checkSwBit(JAISeSwBit_RandomPitchDown)) {
		pitch = 1.0f - (GetRandom_u32() & 0xF) / 192.0f;
	}


	if (checkSwBit(JAISeSwBit_Mono) && !checkSwBit(JAISeSwBit_NoDistanceVolume)
	    && !checkSwBit(JAISeSwBit_DopplarLevelMask)) {
		if (getInterface()->mAudioCameraMax == 1) {
			f32 dist = mCameraPositionInfo->mCameraDistance;
			if (dist >= JAIGlobalParameter::distanceMax) {
				pitch += 0.2f;
			} else {
				pitch += 0.2f * (dist / JAIGlobalParameter::distanceMax);
			}
		}
	}

	if (checkSwBit(JAISeSwBit_RandomPitchWidthMask)) {
		pitch += mRandom / 192.0f;
	}

	setSeInterPitch(4, pitch, param_1, 0);
}

void JAISound::setSePositionDopplar() {
	u32 dopplarMoveTime = 15;

	if (mState == SOUNDSTATE_Prepared)
		dopplarMoveTime = 1;


	u32 bit = getSwBit();

	if ((bit & JAISeSwBit_DopplarLevelMask) != 0 && getInterface()->mAudioCameraMax == 1)
		setSeInterPitch(1, setPositionDopplarCommon(bit), dopplarMoveTime, 0.0f);
}

void JAISound::setSeDistanceFxmix(u32 param_1)
{
	u16 fx = JAIGlobalParameter::seDefaultFx;
	if (!checkSwBit(JAISeSwBit_NoDistanceFxmix)
	    && getInterface()->mAudioCameraMax == 1) {
		// TODO: likely an inline
		f32 dist = mCameraPositionInfo->mCameraDistance;
		if (dist < JAIGlobalParameter::distanceMax) {
			fx = JAIGlobalParameter::seDistanceFxParameter
			     * (dist / JAIGlobalParameter::distanceMax);
		} else {
			fx = JAIGlobalParameter::seDistanceFxParameter;
		}
	}
	if (fx > 127)
		fx = 127;
	setSeInterFxmixU7(4, fx, param_1, 0);
}

void JAISound::setSeDistanceFir(u32 param_1) { }

void JAISound::setSeDistanceDolby(u32 moveTime) {
	CameraPositionInfo* pi = mCameraPositionInfo;
	f32 fVar1;
	if (pi->mCamSpacePos.z < -300.0f) {
		fVar1 = 0.0f;
	} else {
		if (pi->mCamSpacePos.z < 0.0f) {
			fVar1 = 30.0f
			        * (-300.0f
			           - pi->mCamSpacePos.z)
			        / -300.0f;
		} else {
			if (pi->mCamSpacePos.z
			    < 1000.0f) {
				fVar1 = (127.0f - 30.0f)
				            * (pi->mCamSpacePos.z
				               / 1000.0f)
				        + 30.0f;
			} else {
				fVar1 = 127.0f;
			}
		}
	}
	setSeInterDolbyU7(4, fVar1, moveTime, 0);
}

void JAISound::setStreamInterVolume(u8 param_1, f32 param_2, u32 param_3)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Stream)
		return;
	if (!getStreamParameter())
		return;


	if (getStreamParameter()->mUpdateData) {
		getStreamParameter()->mUpdateData->mActiveTrackFlag |= 0x40000;
	}

	int ret = initMoveParameter(&getStreamParameter()->mVolume[param_1],
	                              param_2, param_3);
	if (ret != 0) {
		getStreamParameter()->mVolumeUpdate |= 1 << param_1;
	}
}

void JAISound::setStreamInterPitch(u8 param_1, f32 param_2, u32 param_3)
{
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Stream)
		return;
	if (!getStreamParameter())
		return;

	if (getStreamParameter()->mUpdateData) {
		getStreamParameter()->mUpdateData->mActiveTrackFlag |= 0x100000;
	}

	int ret = initMoveParameter(&getStreamParameter()->mPitch[param_1],
	                              param_2, param_3);
	if (ret != 0) {
		getStreamParameter()->mPitchUpdate |= 1 << param_1;
	}
}

void JAISound::setStreamPrepareFlag(u8 prepareFlag) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Stream)
		return;
	if (!getStreamParameter())
		return;

	getInterface()->mData->mStreamUpdate->mPrepareFlag = prepareFlag;
}

BOOL JAISound::checkStreamReady() {
	BOOL ready = FALSE;

	if ((mSoundID & JAISoundID_TypeMask) == JAISoundID_Type_Stream && getStreamParameter() != nullptr) {
		if (mState == SOUNDSTATE_Started) {
			ready = JAInter::StreamLib::getPrepareFlag();
		}
	}
	return ready;
}

void JAISound::setSeqPrepareFlag(u8 prepareFlag) {
	if ((mSoundID & JAISoundID_TypeMask) != JAISoundID_Type_Sequence)
		return;

	if (!getSeqParameter())
		return;

	getSeqParameter()->mUpdateData->mPrepareFlag = prepareFlag;
}

BOOL JAISound::checkSeqReady() {
	BOOL ready = FALSE;

	if ((mSoundID & JAISoundID_TypeMask) == JAISoundID_Type_Sequence && getSeqParameter() != nullptr) {
		if (mState == SOUNDSTATE_Prepared && getSeqParameter()->mWaitSceneSet == 0) {
			ready = TRUE;
		} else {
			ready = FALSE;
		}
	}

	return ready;
}

u16 JAISound::getPortData(u8 param_1) {

}

f32 JAISound::getSeqInterVolume(u8 param_1) {
    if (mState == SOUNDSTATE_Playing || mState == SOUNDSTATE_Stopping) {
        return getSeqParameter()->mVolume[param_1].mCurrentValue;
    }
    return -1.0f;
}

u16 JAISound::getSeqPortData(u8 port) {
	static u16 _port;

	Jam_ReadPortApp(getSeqParameter()->mSeqHandle, port << 16, &_port);

	return _port;
}

u8 JAISound::getTrackParameterU7(u8 param_1, s8 param_2) {

}

f32 JAISound::getTrackParameterF32(u8 param_1, s8 param_2) {
	if ((mSoundID & JAISoundID_TypeMask) == JAISoundID_Type_Sequence && getSeqParameter() != nullptr) {
		switch (param_1) {

		}
	}
}

u16 JAISound::getTrackPortData(u8 param_1, u8 param_2) {
	static u16 _port = -1;

	if (mState >= SOUNDSTATE_Playing) {
		Jam_ReadPortApp(getSeqParameter()->mSeqHandle, getTrackPortRoute(param_1, param_2), &_port);
	}

	return _port;
}

f32 JAISound::getSeParametermeterF32(u8 param_1, u8 param_2) {
	f32 parameter = -1.0f;

	if ((mSoundID & JAISoundID_TypeMask) == JAISoundID_Type_Se && getSeParameter() != nullptr) {
		switch (param_1) {
			case 0:
				parameter = getSeParameter()->mVolume[param_2].mCurrentValue;
				break;
			case 1:
				parameter = getSeParameter()->mPan[param_2].mCurrentValue;
				break;
			case 2:
				parameter = getSeParameter()->mPitch[param_2].mCurrentValue;
				break;
			case 3:
				parameter = getSeParameter()->mFxmix[param_2].mCurrentValue;
				break;
			case 4:
				parameter = getSeParameter()->mDolby[param_2].mCurrentValue;
				break;
		}
	}

	return parameter;
}

f32 JAISound::getStreamInterVolume(u8 param_1) {
	if ((mSoundID & JAISoundID_TypeMask) == JAISoundID_Type_Stream && getStreamParameter() != nullptr) {
		if (mState == SOUNDSTATE_Playing || mState == SOUNDSTATE_Stopping) {
			return getStreamParameter()->mVolume[param_1].mCurrentValue;
		} else {
			return -1.0f;
		}
	}

    return -1.0f;
}

JAISeqParameter* JAISound::getSeqParameter() {
	return (JAISeqParameter*)mCustomParameter;
}

JAISeParameter* JAISound::getSeParameter()
{
	return (JAISeParameter*)mCustomParameter;
}

JAIStreamParameter* JAISound::getStreamParameter()
{
	return (JAIStreamParameter*)mCustomParameter;
}

u32 JAISound::getTrackPortRoute(u8 param_1, u8 param_2)
{
	if (mSoundID & JAISoundID_SeqTwoLevelTracks)
		return (param_1 >> 4) + 0x20000000 + ((param_1 & 0xF) << 4)
		       + (param_2 << 16);
	return (param_1 & 0xf) + 0x10000000 + (param_2 << 16);
}
