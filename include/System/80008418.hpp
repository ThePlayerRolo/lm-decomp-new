#ifndef _80008418_HPP
#define _80008418_HPP

#include "JSystem/JGeometry/JGVec3.hpp"
#include <dolphin/mtx.h>
#include <types.h>

// Should validate this class, as well as return types/args of functions.
class Camera {
public:
    Camera(JGeometry::TVec3f);

	Camera& operator=(const Camera& other)
	{
		return *this;
	}

    void fn_8000853C();
    void fn_8000858C();
    void fn_800085D8();
    void fn_80008654();
    void fn_800087D0();

    void fn_80008928(f32, f32, f32, f32); //Could be a static since gCamera is passed at the end rather than r3
    void fn_800089DC(); //Could also be static
    void fn_80008AA8();
    void fn_80008D58(f64, f64, f64, f64, f64, f64); //Could also be static
    void fn_80009148();
    bool fn_800093EC();
    static void fn_80009490();

    /* 0x000 */ JGeometry::TVec3f _0;
    /* 0x00C */ JGeometry::TVec3f _C;
    /* 0x018 */ JGeometry::TVec3f _18;
    /* 0x024 */ JGeometry::TVec3f _24;
    /* 0x030 */ JGeometry::TVec3f _30;
    /* 0x03C */ JGeometry::TVec3f _3C;
    /* 0x048 */ JGeometry::TVec3f _48;
    /* 0x054 */ JGeometry::TVec3f _54;
    /* 0x060 */ Mtx _60;
    /* 0x090 */ f32 _90;
    /* 0x094 */ f32 _94;
    /* 0x098 */ f32 _98;
    /* 0x09C */ f32 _9C;
    /* 0x0A0 */ f32 _A0;
    /* 0x0A4 */ f32 _A4;
    /* 0x0A8 */ f32 _A8;
    /* 0x0AC */ u8 _AC[0x14C - 0xAC];
    /* 0x14C */ Mtx44 _14C;
    /* 0x18C */ Mtx _18C; // View / Camera possibly?
    /* 0x1BC */ Mtx _1BC;
    /* 0x1EC */ u32 mViewportX; // TODO: Is this a struct? (Isn't JUTRect due to JUTRect::set not being called)
    /* 0x1F0 */ u32 mViewportY;
    /* 0x1F4 */ u32 mViewportWidth;
    /* 0x1F8 */ u32 mViewportHeight;
    /* 0x1FC */ u8 pad3[0x260 - 0x1FC];

private:
    void fn_80008418(void*); // Unknown second arg, src only defined.
};

extern Camera gCamera;

#endif
