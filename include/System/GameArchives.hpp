#ifndef GAME_ARCHIVES_HPP
#define GAME_ARCHIVES_HPP

#include <JSystem/JKernel/JKRAram.hpp>

class JKRMemArchive;

class AramData {
public:
    inline void setAddrAndSize(JKRAramBlock* pBlock) {
        mSize = pBlock->mSize;
        mAddress = pBlock->mAddress;
    }

    inline u32 getAddress() {
        return mAddress;
    }

    inline u32 getSize() {
        return mSize;
    }

    inline u8* getBuffer() {
        return mBuffer;
    }

    void fn_80066DB8();
    JKRMemArchive* fn_80066E24();
    JKRMemArchive* fn_80066ED0();
public:
    /* 0x00 */ u32 mAddress;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u8* mBuffer;
    /* 0x0C */ s32 _C;
    /* 0x10 */ JKRAMCommand* mCommand;
};

void setGameArc(JKRMemArchive*);
void destroyArcs(); // stubbed, guess name based on usage
JKRMemArchive* getGameArc();

extern AramData sGameboyAramData;
extern AramData sGuidemapAramData;
extern AramData sResTitleAramData;
extern AramData sResPauseAramData;
extern AramData sResListAramData;

#endif
