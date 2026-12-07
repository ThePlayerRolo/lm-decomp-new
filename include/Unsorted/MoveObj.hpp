#ifndef MOVE_OBJ_HPP
#define MOVE_OBJ_HPP

#include <JSystem/JAudio/JAInterface/JAIAnimation.hpp>
#include <JSystem/JGeometry/JGVec3.hpp>
#include <types.h>
#include <dolphin/mtx.h>

class S3DModel;

class MoveObj {
public:
    enum Flags {
        FLAG_C400 = 0xC400,
        FLAG_80000 = 0x80000,
    };

    MoveObj();

    /* 0x08 */ virtual ~MoveObj();
    /* 0x0C */ virtual void vt_0C(u16, u16, u16);

    // Defined in the EnManager TU, but exist in this class based on the split, I think.
    MoveObj* fn_800E7414(u32 id);
    MoveObj* fn_800E7510(MoveObj*);
    void fn_800E760C();
    void fn_800E7628();
    bool fn_800E7650();



    inline s32 get_38() const { return _38; }
    inline s32 get_3C() const { return _3C; }

    bool checkFlag(u32 flag) { return !!(mFlags & flag); }
    void setFlagOn(u32 flag) { mFlags |= flag; }
    void setFlagOff(u32 flag) { mFlags &=~flag; }

    inline u32 get_B4() const { return _B4; }
    inline const JGeometry::TVec3f& getPosition() { return mPosition; }
    inline const JGeometry::TVec3f& getVelocity() { return mVelocity; }
    inline u8 getAlpha1() { return mAlpha1; }
    inline void set_8A(u16 angle) { _8A = angle; }
    inline void set_84And86(u16 angle) { _86 = _84 = angle; }
    inline void set_8CAnd8E(u16 angle) { _8E = _8C = angle; }

    inline void setInvisible() {
        mAlpha1 = 0;
        mAlpha2 = 0;
    }

    inline void setVisible() {
        mAlpha1 = 255;
        mAlpha2 = 255;
    }

    inline void setScale(f32 x, f32 y, f32 z) {
        mScale.z = z;
        mScale.y = y;
        mScale.x = x;
    }

    // TODO: probably a reference
    void setVelocity(const JGeometry::TVec3f& rVelocity);

    void fn_80067CB0(f32 var1, f32 var2, f32 var3); //This may be protected but TU 800E9568 calls it, may need to do something different.
protected:
    u16 fn_80067D3C(u16);
    void fn_80067F84();
    bool fn_800681E8(const char*);
    void fn_80068238(s32);
    void fn_80068268(s32, JGeometry::TVec3f&);
    void fn_800682DC(s16);
    void fn_800685B0();

public:
    /* 0x004 */ S3DModel* mModel;
    /* 0x008 */ u8 _8[0x30];
    /* 0x038 */ s32 _38;
    /* 0x03C */ s32 _3C;
    /* 0x040 */ u32 mFlags;
    /* 0x044 */ JGeometry::TVec3f mPosition;
    /* 0x050 */ JGeometry::TVec3f _50;
    /* 0x05c */ JGeometry::TVec3f _5C;
    /* 0x068 */ f32 mSpeed;
    /* 0x06C */ JGeometry::TVec3f mVelocity;
    /* 0x078 */ JGeometry::TVec3f mNormalizedVelocity;
    /* 0x084 */ u16 _84;
    /* 0x086 */ u16 _86;
    /* 0x088 */ u16 _88;
    /* 0x08A */ u16 _8A;
    /* 0x08C */ u16 _8C;
    /* 0x08E */ u16 _8E;

    /* 0x090 */ JGeometry::TVec3f mScale;
    /* 0x09C */ u8 _9C[0xB0 - 0x9C];
    /* 0x0B0 */ s16 _B0;
    /* 0x0B4 */ u32 _B4;

    /* 0x0B8 */ u32 _B8;
    /* 0x0BC */ u32 _BC;
    /* 0x0C0 */ u32 _C0;
    /* 0x0C4 */ u32 _C4;
    /* 0x0C8 */ u8 _C8[0xD8 - 0xC8];

    /* 0x0D8 */ f32 _D8;
    /* 0x0DC */ void* _DC;
    /* 0x0E0 */ bool _E0;
    /* 0x0E1 */ bool _E1;
    /* 0x0E2 */ bool _E2;
    /* 0x0E3 */ u8 mAlpha1;
    /* 0x0E4 */ bool _E4;
    /* 0x0E5 */ bool _E5;
    /* 0x0E6 */ bool _E6;
    /* 0x0E7 */ u8 mAlpha2;

    /* 0x0E8 */ u8 _E8;
    /* 0x0EC */ u32 _EC;
    /* 0x0F0 */ u32 _F0;
    /* 0x0F4 */ u32 _F4;
    /* 0x0F8 */ s16 _F8;
    /* 0x0FA */ s16 _FA;
    /* 0x0FC */ u8 _FC;
    /* 0x100 */ JGeometry::TVec3f _100;
    /* 0x10C */ JGeometry::TVec3f _10C;
    /* 0x118 */ u8 _118[0x53C - 0x118];

    /* 0x53C */ JAIAnimeSound mAnimeSound;

    /* 0x5D4 */ u8 _5D4[0x788 - 0x5D4];

    /* 0x788 */ s32 _788;
};

#endif
