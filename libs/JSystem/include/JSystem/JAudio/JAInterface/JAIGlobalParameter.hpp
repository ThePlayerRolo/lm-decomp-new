#ifndef JAI_GLOBAL_PARAMETER_HPP
#define JAI_GLOBAL_PARAMETER_HPP

#include <types.h>

namespace JAIGlobalParameter {
    extern u32 autoHeapMax;
    extern s32 seqTrackMax;
    extern u16 seDefaultFx;
    extern u16 seDistanceFxParameter;
    extern f32 distanceMax;
    extern f32 audioCameraMax;
    extern f32 maxVolumeDistance;
    extern f32 minDistanceVolume;
    extern u32 seqControlBufferMax;
    extern u32 streamParameterBufferMax;
    extern char seInfoFileName[48];
    extern char seqInfoFileName[48];
    extern char streamInfoFileName[48];
    extern char sequenceArchivesFileName[48];
    extern char sequenceArchivesPath[32];

    extern f32 inputGainDown;
    extern f32 outputGainUp;

    // TODO: Double check these locations
    extern u32 interfaceHeapSize;
    extern u32 motherHeapSize;
    extern u32 paramSeCategoryMax;
}

#endif
