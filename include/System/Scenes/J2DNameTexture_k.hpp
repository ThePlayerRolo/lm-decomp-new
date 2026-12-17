#ifndef J2DNAMETEXTURE_K_HPP
#define J2DNAMETEXTURE_K_HPP

#include "System/Scenes/J2DTexture_k.hpp"

class J2DNameTexture_k3 : public J2DTexture_k {
public:
    J2DNameTexture_k3() { }
};

class J2DNameTexture_k3_Wrapper {
public:
    void load(const char* pFilename);
public:
    /* 0x00 */ u8 _0[0x10];
    /* 0x10 */ J2DNameTexture_k3* mTexture;
};


#endif
