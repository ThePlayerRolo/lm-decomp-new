#include "jaudio/cmdstack.h"
#include <JSystem/JAudio/JAInterface/JAISystemInterface.hpp>
#include <JSystem/JAudio/JAInterface/JAIParameters.hpp>
#include <JSystem/JAudio/JAInterface/JAISound.hpp>
#include <JSystem/JAudio/JAInterface/JAIGlobalParameter.hpp>
#include <jaudio/dvdthread.h>
#include <jaudio/jammain_2.h>
#include <jaudio/seqsetup.h>
#include <jaudio/aictrl.h>

static bool lbl_804D92EC;
static bool lbl_804D92ED;
static void* lbl_804D92F0;
static s32 lbl_804D92F4;
static s32* lbl_804D92F8;

BOOL JAISystemInterface::checkFileExsistence(char* pPath)
{
	char fullPath[64];
	DVDT_ExtendPath(fullPath, pPath);
	if (DVDConvertPathToEntrynum(fullPath) != -1)
		return true;
	else
		return false;
}

BOOL JAISystemInterface::checkSeqActiveFlag(u32 seq_handle)
{
	seqp_* rootTrack = Jaq_HandleToSeq(seq_handle);

	if (rootTrack != 0
	    && rootTrack->trackState != 0) {
		if (rootTrack->children[0] || rootTrack->children[1]
		    || rootTrack->children[2] || rootTrack->children[3]
		    || rootTrack->children[4] || rootTrack->children[5]
		    || rootTrack->children[6] || rootTrack->children[7]
		    || rootTrack->children[8] || rootTrack->children[9]
		    || rootTrack->children[10] || rootTrack->children[11]
		    || rootTrack->children[12] || rootTrack->children[13]
		    || rootTrack->children[14] || rootTrack->children[15]) {
			return rootTrack->trackState;
		} else {
			return false;
		}
	}
	return false;
}

seqp_* JAISystemInterface::trackToSeqp(JAISound* pSound, u8 track_no)
{
	seqp_* result = nullptr;
	if (pSound->mSoundID & JAISoundID_SeqTwoLevelTracks) {
		seqp_* rootTrack = Jaq_HandleToSeq(
		    pSound->getSeqParameter()->mSeqHandle);
		if (rootTrack->children[track_no >> 4])
			result
			    = rootTrack->children[track_no >> 4]->children[track_no & 0xF];
	} else {
		seqp_* rootTrack = Jaq_HandleToSeq(
		    pSound->getSeqParameter()->mSeqHandle);
		result = rootTrack->children[track_no & 0xF];
	}
	return result;
}

void JAISystemInterface::setSeqPortargsF32(JAISeqUpdateData* pUpdateData,
                                           u32 player_index, u8 arg_index,
                                           f32 value)
{
	pUpdateData->mTrackCommands[player_index].mArgsAsF32[arg_index] = value;
}

void JAISystemInterface::setSeqPortargsU32(JAISeqUpdateData* pUpdateData,
                                           u32 player_index, u8 arg_index,
                                           u32 value)
{
	pUpdateData->mTrackCommands[player_index].mArgsAsU32[arg_index] = value;
}

JAISeqParameter* JAISystemInterface::rootInit(JAISeqUpdateData* pUpdateData)
{
	JAISound* pSound = pUpdateData->mSound;
	seqp_* rootTrack
	    = Jaq_HandleToSeq(pSound->getSeqParameter()->mSeqHandle);
	outerInit(pUpdateData, rootTrack, JAIGlobalParameter::seqTrackMax,
	          0xFFFF, 0);
	return pSound->getSeqParameter();
}

void JAISystemInterface::trackInit(JAISeqUpdateData* pUpdateData)
{
	JAISound* pSound = pUpdateData->mSound;
	u32 trackCount  = 16;
	if (pSound->mSoundID & JAISoundID_SeqTwoLevelTracks)
		trackCount = JAIGlobalParameter::seqTrackMax;

	for (u32 trackNo = 0; trackNo < trackCount; ++trackNo)
		if (!(pUpdateData->mTrackInitFlags & (1 << trackNo))) {
			seqp_* track = trackToSeqp(pSound, trackNo);
			outerInit(pUpdateData, track, trackNo, 0xFFFF, 0);
		}
}

void JAISystemInterface::outerInit(JAISeqUpdateData* pUpdateData, void* pTrackPtr, u32 playerIndex, u16 outerParamMask, u8 param_5) {
    if (!pTrackPtr) return;

    JPortArgs_* args = &pUpdateData->mTrackCommands[playerIndex].mArgs;
    seqp_* track = (seqp_*)pTrackPtr;

    pUpdateData->mTrackCommands[playerIndex].mTrack = track;
    args->track = track;

    Set_Portcmd(&pUpdateData->mTrackCommands[playerIndex].mCmd, setSePortParameter, &pUpdateData->mTrackCommands[playerIndex].mArgs);

    if (playerIndex == JAIGlobalParameter::seqTrackMax) {
        args->trackVolume = pUpdateData->mSeqVolume;
        args->trackPitch = pUpdateData->mSeqPitch;
        args->trackFxmix = pUpdateData->mSeqFxmix;
        args->trackPan = pUpdateData->mSeqPan;
        args->trackDolby = pUpdateData->mSeqDolby;
        args->trackTempo = 1.0f;
        args->flags = 0xFF;
        Jam_OnExtSwitch(track, 64);
    } else {
        JAISeqParameter* parameter = pUpdateData->mSound->getSeqParameter();
        args->trackVolume = parameter->mTrackVolume[playerIndex].mCurrentValue;
        args->trackPitch = parameter->mTrackPitch[playerIndex].mCurrentValue;
        args->trackFxmix = parameter->mTrackFxmix[playerIndex].mCurrentValue;
        args->trackPan = parameter->mTrackPan[playerIndex].mCurrentValue;
        args->trackDolby = parameter->mTrackDolby[playerIndex].mCurrentValue;
        args->_20 = 0;
        args->flags = 0x7F;
        Jam_MuteTrack(track, parameter->mMuteBits[playerIndex].mCurrent);
    }

    Jam_OnExtSwitch(track, 1);
    Jam_OnExtSwitch(track, 2);
    Jam_OnExtSwitch(track, 4);
    Jam_OnExtSwitch(track, 8);
    Jam_OnExtSwitch(track, 16);

    if ((outerParamMask & 1) == 0)
        Jam_SetExtParam(0.0f, track, 1);

    if ((outerParamMask & 2) == 0)
        Jam_SetExtParam(0.0f, track, 2);

    if ((outerParamMask & 4) == 0)
        Jam_SetExtParam(0.0f, track, 4);

    if ((outerParamMask & 8) == 0)
        Jam_SetExtParam(0.0f, track, 8);

    if ((outerParamMask & 16) == 0)
        Jam_SetExtParam(0.0f, track, 16);

    if (playerIndex != JAIGlobalParameter::seqTrackMax) {
        if (param_5 == 1) {
            track->panCalcTypes[0] = 0;
            track->parentPanCalcTypes[0] = 0;
            track->parentController.panCalcTypes[0] = 18;
        } else if ((outerParamMask & 8) == 0) {
            track->panCalcTypes[0] = 0;
            track->parentPanCalcTypes[0] = 0;
            track->parentController.panCalcTypes[0] = 2;
        }
        if ((outerParamMask & 4) == 0) {
            track->panCalcTypes[1] = 0;
            track->parentPanCalcTypes[1] = 0;
            track->parentController.panCalcTypes[1] = 2;
        }
        if ((outerParamMask & 16) == 0) {
            track->panCalcTypes[2] = 0;
            track->parentPanCalcTypes[2] = 0;
            track->parentController.panCalcTypes[2] = 2;
        }
    }

    Add_PortcmdOnce(&pUpdateData->mTrackCommands[playerIndex].mCmd);
}

void JAISystemInterface::setSePortParameter(JPortArgs_* pPortArgs) {
    seqp_* track = pPortArgs->track;

    if (track != nullptr) {
        if ((pPortArgs->flags & 1) != 0) {
            Jam_SetExtParam(pPortArgs->trackVolume, track, 1);
            pPortArgs->flags ^= 1;
        }

        if ((pPortArgs->flags & 2) != 0) {
            Jam_SetExtParam(pPortArgs->trackPitch, track, 2);
            pPortArgs->flags ^= 2;
        }

        if ((pPortArgs->flags & 4) != 0) {
            Jam_SetExtParam(pPortArgs->trackPan, track, 8);
            pPortArgs->flags ^= 4;
        }

        if ((pPortArgs->flags & 8) != 0) {
            Jam_SetExtParam(pPortArgs->trackFxmix, track, 4);
            pPortArgs->flags ^= 8;
        }

        if ((pPortArgs->flags & 128) != 0) {
            Jam_SetExtParam(pPortArgs->trackTempo, track, 64);
            pPortArgs->flags ^= 128;
        }

        if ((pPortArgs->flags & 16) != 0) {
            Jam_SetExtParam(pPortArgs->trackDolby, track, 16);
            pPortArgs->flags ^= 16;
        }

        if ((pPortArgs->flags & 64) != 0 && pPortArgs->_20 != 0) {
            Jam_SetInterrupt(track, 5);
        }
    }
}

static s16* mixCallback(s32 curSample) {
    s32* tmp_1 = lbl_804D92F8;
    s16* temp_2 = (s16*)lbl_804D92F0;

    s16* max = (temp_2 + (s32)tmp_1);
    if ((s32)tmp_1 >= lbl_804D92F4 - 0x8C0 || lbl_804D92EC == true) {
        lbl_804D92ED = false;
        lbl_804D92EC = false;
        Jac_RegisterMixcallback(nullptr, 0);
        return nullptr;
    }

    lbl_804D92F8 = &tmp_1[curSample];
    return max;
}

void JAISystemInterface::fn_80197400(void* pPcmData, s32 numSamples, u8 mixmode) {
    lbl_804D92F8 = nullptr;
    lbl_804D92EC = false;
    lbl_804D92ED = true;
    lbl_804D92F0 = pPcmData;
    lbl_804D92F4 = numSamples;
    Jac_RegisterMixcallback(mixCallback, mixmode);
}

BOOL JAISystemInterface::fn_80197448() {
    return lbl_804D92ED != false;
}
