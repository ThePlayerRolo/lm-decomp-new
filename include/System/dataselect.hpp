#ifndef DATA_SELECT_HPP
#define DATA_SELECT_HPP

#include "JSystem/JUtility/JUTRect.hpp"
#include "System/Scenes/J2DTexture_k.hpp"
#include <types.h>

class J2DPane;
class J2DTextBox;

class dataSelectUnk_1 {
public:
    dataSelectUnk_1() : _0(0), _4(0) { }
public:
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
};

class DataSelect {
public:
    DataSelect();
    void init();

    void fn_800494E4();

public:
    static J2DScreen* sScreens[3];
public:
    /* 0x000 */ u8 _0[0x4C - 0x0];
    /* 0x04C */ J2DPane* mRootPane;
    /* 0x050 */ u8 _50[0xA0 - 0x50];
    /* 0x0A0 */ J2DTexture_k* _A0;
    /* 0x0A4 */ J2DTexture_k* _A4;
    /* 0x0A8 */ J2DTexture_k* _A8;
    /* 0x0AC */ J2DTexture_k* _AC;
    /* 0x0B0 */ J2DTexture_k* _B0[2];
    /* 0x0B8 */ J2DTexture_k* _B8[2];
    /* 0x0C0 */ u8 _C0[0xD8 - 0xC0];
    /* 0x0D8 */ J2DTexture_k* _D8[3][4];
    /* 0x108 */ J2DTexture_k* _108[3][2];
    /* 0x120 */ u8 _120[0x18C - 0x120];
    /* 0x18C */ J2DTexture_k* _18C[3][3];
    /* 0x1B0 */ u8 _1B0[0x350 - 0x1B0];
    /* 0x350 */ J2DPane* _350[5];
    /* 0x364 */ u8 _364[0x378 - 0x364];
    /* 0x378 */ J2DTexture_k* _378[2];
    /* 0x380 */ J2DTexture_k* _380[2];
    /* 0x388 */ u8 _388[0x3A4 - 0x388];
    /* 0x3A4 */ J2DTextBox* _3A4[3];
    /* 0x3B0 */ J2DTextBox* _3B0[3];
    /* 0x3BC */ J2DTextBox* _3BC[3];
    /* 0x3C8 */ dataSelectUnk_1 _3C8[3];
    /* 0x3E0 */ dataSelectUnk_1 _3E0[3];
    /* 0x3F8 */ dataSelectUnk_1 _3F8[3];
    /* 0x410 */ dataSelectUnk_1 _410[3];
    /* 0x428 */ dataSelectUnk_1 _428[4];
    /* 0x448 */ dataSelectUnk_1 _448[3];
    /* 0x460 */ u32 _460;
    /* 0x464 */ u32 _464;
    /* 0x468 */ JUTRect _468[5];
    /* 0x4B8 */ JUTRect _4B8[5];
    /* 0x508 */ JUTRect _508[5];
    /* 0x558 */ JUTRect _558[5];
    /* 0x5A8 */ JUTRect _5A8[5];
    /* 0x5F8 */ J2DTextureAlphaController _5F8;
    /* 0x604 */ J2DTextureAlphaController _604;
    /* 0x610 */ J2DTextureAlphaController _610[5];
    /* 0x64C */ J2DTextureAlphaController _64C[5];
    /* 0x688 */ J2DTextureAlphaController _688[7];
    /* 0x6DC */ J2DTextureAlphaController _6DC[8];
    /* 0x73C */ J2DTextureAlphaController _73C[2];
    /* 0x754 */ J2DTextureAlphaController _754[2];
    /* 0x76C */ J2DTextureAlphaController _76C[2];
    /* 0x784 */ J2DTextureAlphaController _784[6];
    /* 0x7CC */ J2DTextureAlphaController _7CC[4];
    /* 0x7FC */ J2DTextureAlphaController _7FC[4];
    /* 0x82C */ J2DTextureAlphaController _82C[3];
    /* 0x850 */ J2DTextureAlphaController _850[2];
    /* 0x868 */ u8 _868[0x874 - 0x868];
    /* 0x874 */ s32 _874;

};

#endif
