#include "Unsorted/MoveObj.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Unsorted/character.hpp"
#include "dolphin/mtx.h"
#include "macros.h"
#include "Unsorted/ActorData.hpp"
#include "Unsorted/s3dmodel.hpp"

dummy_float_data();
enemies_float_data();

s32 fn_8006A4E8(s32, const char*);
void fn_8013DCD8(Vec*, Vec*, Vec*, s32);

MoveObj::MoveObj() {
    _788 = 0;
}

MoveObj::~MoveObj() {
    delete mModel;
}

void MoveObj::setVelocity(const JGeometry::TVec3f& rVelocity) {
    mVelocity = rVelocity;
    mSpeed = mVelocity.length();
    mNormalizedVelocity = mVelocity;

    if (mSpeed > 0.000001f) {
        mNormalizedVelocity.normalize();
    }
}

void MoveObj::fn_80067CB0(f32 x, f32 y, f32 z) {
    mPosition.set(x, y, z);
    _5C = mPosition;
    _50 = _5C;

    _B4 = fn_80017ADC(mPosition, 0);
}

u16 MoveObj::fn_80067D3C(u16 val) {
    return ActorData::checkFlags(get_3C(), val);
}

bool MoveObj::fn_800681E8(const char* pName) {
    s32 index = fn_8006A4E8(get_3C(), pName);

    if (index == -1) {
        return false;
    }

    fn_80068238(index);

    return true;
}

void MoveObj::fn_80068238(s32 index) {
    if (_C4 != index) {
        _C4 = index;
        fn_80067F84();
    }
}

// Note: seems to be called whenever a ghost is about to sucked into the poltergust
void MoveObj::fn_80068268(s32 val, JGeometry::TVec3<f32>& rVec) {
    if (checkFlag(FLAG_80000)) {
        return;
    }

    _100 = rVec;

    if (mModel->_4 != nullptr) {
        setFlagOn(FLAG_80000);
        fn_8013DCD8(_10C, _100, mPosition, val);
    }
}

void MoveObj::vt_0C(u16 x, u16 y, u16 z) {
    _86 = x;
    _84 = x;
    _8A = y;
    _88 = y;
    _8E = z;
    _8C = z;
}
