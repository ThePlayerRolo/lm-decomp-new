#include "System/GameArchives.hpp"
#include "System/Memory.hpp"
#include "System/UnknownSystemCalls.hpp"
#include "System/Yay0.hpp"
#include "dolphin/os.h"
#include <JSystem/JKernel/JKRMemArchive.hpp>

static JKRMemArchive* sGameArc;

AramData sGameboyAramData;
AramData sGuidemapAramData;
AramData sResTitleAramData;
AramData sResPauseAramData;
AramData sResListAramData;

#define GET_804D86BC_BUFFER_POS(size) (((s32)lbl_804D86BC + 0xE1000) - size) & 0xFFFFFFE0

void AramData::fn_80066DB8() {
    u32 size = getSize();
    mBuffer = reinterpret_cast<u8*>(allocMem(size, -32));
    mCommand = JKRAram::aramToMainRam_Async(getAddress(), getBuffer(), size, EXPAND_SWITCH_DEFAULT, 0, nullptr, nullptr, -1);
}

JKRMemArchive* AramData::fn_80066E24() {
    JKRAram::aramSync(mCommand, 0);
    u32 size = getYay0ArcSize(getBuffer());
    u8* decompressedBuffer = reinterpret_cast<u8*>(allocMem(size, 32));

    decompressYay0(mBuffer, decompressedBuffer);
    freeMem(mBuffer);
    mBuffer = nullptr;

    JKRMemArchive* archive = new JKRMemArchive(decompressedBuffer, 0, MBF_1);

    delete mCommand;
    return archive;
}

JKRMemArchive* AramData::fn_80066ED0() {
    u32 size = getSize();
    mBuffer = reinterpret_cast<u8*>(GET_804D86BC_BUFFER_POS(size));
    mCommand = JKRAram::aramToMainRam_Async(getAddress(), getBuffer(), size, EXPAND_SWITCH_DEFAULT, 0, nullptr, nullptr, -1);
    JKRAram::aramSync(mCommand, 0);

    u32 yay0Size = getYay0ArcSize(getBuffer());
    u8* decompressedBuffer = (u8*)lbl_804D86BC;
    decompressYay0(getBuffer(), decompressedBuffer);
    mBuffer = nullptr;

    JKRMemArchive* archive = new JKRMemArchive(decompressedBuffer, 0, MBF_0);

    delete mCommand;
    return archive;
}

void destroyArcs() { }

void setGameArc(JKRMemArchive* pGameArc) {
    sGameArc = pGameArc;
}

JKRMemArchive* getGameArc() {
    return sGameArc;
}
