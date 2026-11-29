#include "System/Camera.hpp"
#include "System/DisplayUtil.hpp"
#include "System/MathUtils.hpp"
#include <JSystem/J3D/J3DGraphBase/J3DSys.hpp>
#include <JSystem/J3D/J3DGraphBase/J3DTransform.hpp>

void fn_801886D8(const Camera&, Mtx);

Camera gCamera(gZeroVec);

Camera::Camera(JGeometry::TVec3f param_1) {
    _48.set(0.0f, 1.0f, 0.0f);
    _54.set(1.0f, 0.0f, 0.0f);
    _C = param_1;
    _0 = param_1;
    _0.z += 1000.0f;
    _18 = _48;
    _30 = _C;
    _30.z -= 200.0f;
    _24 = _C;
    _24.y += 10.0f;
    _24.z += 4000.0f;
    _94 = 1.3333334f;
    _90 = 26.0f;
    _98 = 16.0f;
    _9C = 8192.0f;
    _A0 = 26.0f;
    _A4 = 16.0f;
    _A8 = 8192.0f;
    mViewportX = 0;
    mViewportY = 0;
    mViewportWidth = 640;
    mViewportHeight = 480;
}

// https://decomp.me/scratch/KRIkT
void Camera::fn_8000853C() {
    fn_800089DC();

    MTXLookAt(_18C, _0, _48, _C);
    J3DPSMtx34Copy(_18C, j3dSys.getViewMtx());
}

// https://decomp.me/scratch/SXnxl
void Camera::fn_8000858C() {
    MTXLookAt(_18C, _24, _18, _30);
    J3DPSMtx34Copy(_18C, j3dSys.getViewMtx());
}

void Camera::fn_800085D8() {
    MTXOrtho(_14C, 4.203125f, -4.203125f, -4.4375f, 4.4375f, _98, _9C);
    GXSetProjection(_14C, GX_ORTHOGRAPHIC);
    MTXLightOrtho(_1BC, -4.203125f, 4.203125f, -4.4375f, 4.4375f, 1.75f, 1.75f, 1.75f, 1.75f);
}

// https://decomp.me/scratch/OgWfC
void Camera::fn_80008654() {
    MTXPerspective(_14C, _90, _94, _98, _9C);
    GXSetProjection(_14C, GX_PERSPECTIVE);
    setViewportJitter(mViewportX, mViewportY, mViewportWidth, mViewportHeight, 0.0f, 1.0f);
    GXSetScissor(mViewportX, mViewportY, mViewportWidth, mViewportHeight);
    MTXLightPerspective(_1BC, _A0, _94, 1.75f, 1.75f, 1.75f, 1.75f);

    s32 var2;
    f64 fVar1 = _90 * 0.5f;
    fVar1 = (fVar1 * 182.04444) + 0.5;

    if (fVar1 < 0.0) {
        var2 = (0.5 - fVar1);
    } else {
        var2 = (0.5 + fVar1);
    }

    f32 fVar3 = _98 * (sinTable[(var2 >> 4) & 0xFFF] / cosTable[(var2 >> 4) & 0xFFF]);

    fn_80008D58(fVar3, -fVar3, -fVar3 * _94, fVar3 * _94, _98, _9C);
}

// https://decomp.me/scratch/F62xS
void Camera::fn_800087D0() {
    MTXPerspective(_14C, _A0, _94, _A4, _A8);
    GXSetProjection(_14C, GX_PERSPECTIVE);
    setViewportJitter(mViewportX, mViewportY, mViewportWidth, mViewportHeight, 0.0f, 1.0f);
    GXSetScissor(mViewportX, mViewportY, mViewportWidth, mViewportHeight);
    MTXLightPerspective(_1BC, _A0, _94, 1.75f, 1.75f, 1.75f, 1.75f);

    s32 var2;
    f64 fVar1 = _A0 * 0.5f;
    fVar1 = (fVar1 * 182.04444) + 0.5;
    var2 = fVar1;

    f32 fVar3 = _98 * (sinTable[(var2 >> 4) & 0xFFF] / cosTable[(var2 >> 4) & 0xFFF]);

    fn_80008D58(fVar3, -fVar3, -fVar3 * _94, fVar3 * _94, _98, _9C);
}

void Camera::fn_80008928(f32 param_1, f32 param_2, f32 param_3, f32 param_4) {
    MTXFrustum(_14C, param_1, param_2, param_3, param_4, _98, _9C);
    GXSetProjection(_14C, GX_PERSPECTIVE);
    MTXLightPerspective(_1BC, _90, _94, 1.75f, 1.75f, 1.75f, 1.75f);
    fn_80008D58(param_1, param_2, param_3, param_4, _98, _9C);
}

void Camera::fn_800089DC() {
    _3C.sub(gCamera._C, gCamera._0);
    _3C.normalize();
    _54.cross(_3C, _48);
    _54.normalize();
    _48.normalize();
    _60[0][0] = _54.x;
    _60[1][0] = _54.y;
    _60[2][0] = _54.z;
    _60[0][1] = _48.x;
    _60[1][1] = _48.y;
    _60[2][1] = _48.z;
    _60[0][2] = _3C.x;
    _60[1][2] = _3C.y;
    _60[2][2] = _3C.z;
    _60[0][3] = 0.0f;
    _60[1][3] = 0.0f;
    _60[2][3] = 0.0f;
}

// https://decomp.me/scratch/EQMVl
void Camera::defaultCamera() {
    gCamera = Camera(gZeroVec);

    fn_801886D8(gCamera, gCamera._18C);
}
