#ifndef J2DTEXTURE_K_HPP
#define J2DTEXTURE_K_HPP

#include <JSystem/J2D/J2DPicture.hpp>
#include <JSystem/JUtility/JUTTexture.hpp>

// Some functions that seem to be in this class seem to be called by classes with a J2DPicture vtable.
// Did they expand J2DPicture or did they just cast to J2DTexture_k?
class J2DTexture_k : public J2DPicture {
public:
    J2DTexture_k(JUTTexture* pTexture);
    J2DTexture_k() { }
    virtual ~J2DTexture_k() { }

    void draw_8003AFEC(s32 x, s32 y, s32 w, s32 h, u32 color1, u32 color2, u32 color3, u32 color4);
    void draw_8003B0E8(s32 x, s32 y, s32 h, s32 w);
    void draw_8003B264(s32 x, s32 y, s32 h, s32 w);
    void draw_8003B29C(s32 x, s32 y, s32 w, s32 h, s32 texCoordLeft, s32 texCoordRight,
        s32 texCoordTop, s32 texCoordBottom, u32 color1, u32 color2, u32 color3, u32 color4);

    void draw_8003B43C(s32 x, s32 y, s32 w, s32 h, u32 color1, u32 color2, u32 color3, u32 color4);

    /* 0x15C */ GXTexObj mTextureObj;
};

class J2DTextureAlphaController {
public:
    J2DTextureAlphaController() { }

    void init(J2DTexture_k*, s16, u8);
    void fn_8003B560();
    void fn_8003B5C8(u8);

    inline s32 get_8Squared() { return _8 * 2; }

private:
    void initInternal(s16, u8);
public:
    /* 0x00 */ J2DTexture_k* mTexture;
    /* 0x04 */ s16 _4;
    /* 0x06 */ s16 _6;
    /* 0x08 */ u8 _8;
};

#endif
