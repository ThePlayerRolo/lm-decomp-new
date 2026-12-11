#ifndef JAI_CAMERA_HPP
#define JAI_CAMERA_HPP

#include <types.h>
#include <dolphin/mtx.h>

class JAICamera {
public:
	JAICamera()
	    : mPosition(nullptr)
	    , mPrevPosition(nullptr)
	    , mViewMtx(nullptr)
	{
	}
	JAICamera(VecPtr param_1, VecPtr param_2, MtxPtr param_3)
	    : mPosition(param_1)
	    , mPrevPosition(param_2)
	    , mViewMtx(param_3)
	{
	}

	Vec toCamSpace(Vec in) const
	{
		Vec out;
		MTXMultVec(mViewMtx, &in, &out);
		return out;
	}

	/* 0x0 */ VecPtr mPosition;
	/* 0x4 */ VecPtr mPrevPosition;
	/* 0x8 */ MtxPtr mViewMtx;
};

#endif
