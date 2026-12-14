#ifndef BIN_MODEL_HPP
#define BIN_MODEL_HPP

#include <types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>

// Naming is based on no.clip and Astral-C's tooling

#define BIN_NAME_MAX 10

struct DiscFileInfo;

class BinModel {
public:
    struct Header {
        enum Flags {
            FLAG_1 = 1,
            FLAG_F32_POSITION = 2,
        };

        /* 0x00 */ u8 mVersion;
        /* 0x01 */ char mName[BIN_NAME_MAX + 1];
        /* 0x0C */ u32 mTexturesOffset;
        /* 0x10 */ u32 mSamplersOffset;
        /* 0x14 */ u32 mVtxPositionsOffset;
        /* 0x18 */ u32 mVtxNormalsOffset;
        /* 0x1C */ u32 mVtxColors0Offset;
        /* 0x20 */ u32 mVtxColors1Offset; // unused
        /* 0x24 */ u32 mVtxTex0CoordsOffset;
        /* 0x28 */ u32 mVtxTex1CoordsOffset;
        /* 0x2C */ u32 mVtxTex2CoordsOffset;
        /* 0x30 */ u32 mVtxTex3CoordsOffset;
        /* 0x34 */ u32 mMaterialsOffset;
        /* 0x38 */ u32 mVertexGroupsOffset;
        /* 0x3C */ u32 mSceneGraphNodesOffset;
        /* 0x40 */ u32 _40;
        /* 0x44 */ u32 _44;
        /* 0x48 */ u32 mFlags;
    };

    struct VertexGroup {
        enum Flags {
            FLAG_HAS_NRM = 1 << GX_VA_NRM,
            FLAG_HAS_CLR = 1 << GX_VA_CLR0,
            FLAG_HAS_TEX0 = 1 << GX_VA_TEX0,
            FLAG_HAS_TEX1 = 1 << GX_VA_TEX1,
            FLAG_HAS_TEX2 = 1 << GX_VA_TEX2,
            FLAG_HAS_TEX3 = 1 << GX_VA_TEX3,
        };

        enum CullMode {
            CULL_NONE = 0,
            CULL_BACK = 1,
            CULL_FRONT = 2,
        };

        /* 0x00 */ u16 _0;
        /* 0x06 */ u16 mDisplayListSize;
        /* 0x04 */ u32 mFlags;
        /* 0x08 */ u8 _8;
        /* 0x09 */ u8 mCullMode;
        /* 0x0A */ u8 _A;
        /* 0x0B */ bool mBitNormals;
        /* 0x0C */ u32 mDisplayListOffset;
        /* 0x10 */ u8 _10[0x8];
    };

    struct SceneGraphNode {
        /* 0x00 */ s16 mParentIdx;
        /* 0x02 */ s16 mFirstChildIdx;
        /* 0x04 */ s16 mNextSiblingIdx;
        /* 0x06 */ s16 mPrevSiblingIdx;
        /* 0x08 */ u8 _8;
        /* 0x09 */ u8 mFlags;
        /* 0x0A */ u16 _A;
        /* 0x0C */ Vec mScale;
        /* 0x18 */ Vec mRotation;
        /* 0x24 */ Vec mTranslation;
        /* 0x30 */ u8 _30[0x50 - 0x30];
        /* 0x50 */ u32 _50;
        /* 0x54 */ Mtx _54;
        /* 0x84 */ u8 _84[0x8];
    };

    struct Material {
        /* 0x00 */ s16 _0;
        /* 0x02 */ s8 _2;
        /* 0x03 */ GXColor mDiffuseColor;
        /* 0x08 */ s16 mSamplerIndices[8];
        /* 0x18 */ u8 _18[0x1A - 0x18];
        /* 0x1A */ s16 _1A;
        /* 0x1B */ u8 _1C[0x28 - 0x1C];
    };

    struct Texture {
        /* 0x00 */ u16 mWidth;
        /* 0x02 */ u16 mHeight;
        /* 0x04 */ u8 mFormat;
        /* 0x08 */ u32 mImagePtrOffset;
    };

    struct Sampler {
        /* 0x00 */ s16 mTextureIndex;
        /* 0x02 */ u16 _2;
        /* 0x04 */ s8 mWrapS;
        /* 0x05 */ s8 mWrapT;
        /* 0x06 */ u8 _6;
        /* 0x07 */ u8 mMipMap;
        /* 0x08 */ s16 mMaxLOD;
        /* 0x0A */ u8 _A;
        /* 0x0B */ u8 _B[0x3];
        /* 0x10 */ u32 _10;
    };

    struct unk_40 {
        /* 0x00 */ u8 _0[0x4];
        /* 0x04 */ s16 _4[2];
        /* 0x06 */ u8 _6[0x20 - 0x8];
    };


    struct unk_44 {
        enum Flags {
            FLAG_1 = 1,
            FLAG_2 = 2,
        };

        inline f32 get_C() { return _C; }
        inline bool checkFlag(u32 flag) const { return (mFlags & flag) != 0; }

        /* 0x00 */ u32 mFlags;
        /* 0x04 */ f32 _4;
        /* 0x08 */ f32 _8;
        /* 0x0C */ f32 _C;
        /* 0x10 */ f32 _10;
        /* 0x14 */ f32 _14;
        /* 0x18 */ f32 _18;
        /* 0x1C */ f32 _1C;
        /* 0x20 */ u8 _20[0x30 - 0x20];
    };

    enum Flags {
        FLAG_1 = 1,
    };

    enum LoadState {
        STATE_UNLOADED,
        STATE_DATA_LOADED,
        STATE_SCENE_LOADED,
    };

    BinModel();
    void reset();
    void fn_8001CFB4(s8, s16, Mtx);

    void loadFromHeader();
    void load(u8* pData, u32 size);
    BOOL loadFromFile(const char* pFileName, u8* pBuffer = nullptr, u32 bufferSize = 0);

    void fn_8001D4C0();
    void fn_8001D5B8(s16);

    void loadTexture(GXTexObj*, s16 idx, u32);

    u8 fn_8001D7FC(s16, u32);
    u8 fn_8001D854(s16, u32);

    void setCullMode(s16 idx);
    void drawNode(s16 idx);

    void fn_8001D96C(s16, Mtx pDst);


    void* fn_8001DB30(s16);

    void fn_8001DB4C(s16, GXColor& rColor);
    void fn_8001DBC8(const GXColor& rColor);
    BOOL fn_8001DBF8(s16, s16, s16*);
    MtxPtr  fn_8001DC6C(s16 idx);
    void fn_8001DDC0(Mtx);

    inline Header* getHeader() { return (Header*)(mData); }

    inline bool checkFlag(u32 flag) { return (mFlags & flag) != 0; }
    inline void setFlagOn(u32 flag) { mFlags |= flag; }
    inline void setFlagOff(u32 flag) { mFlags &= ~flag; }
public:
    /* 0x00 */ u8 mLoadState;
    /* 0x01 */ u8 mFlags;
    /* 0x04 */ u8* mData;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u16 mNodeCount;
    /* 0x10 */ Texture* mTextures;
    /* 0x14 */ Sampler* mSamplers;
    /* 0x18 */ void* mVtxPositions;
    /* 0x1C */ void* mVtxNormals;
    /* 0x20 */ GXColor* mVtxColors0;
    /* 0x24 */ void* mVtxTex0Coords;
    /* 0x28 */ void* mVtxTex1Coords;
    /* 0x2C */ void* mVtxTex2Coords;
    /* 0x30 */ void* mVtxTex3Coords;
    /* 0x34 */ Material* mMaterials;
    /* 0x38 */ VertexGroup* mVertexGroups;
    /* 0x3C */ SceneGraphNode* mSceneGraphNodes;
    /* 0x40 */ unk_40* _40;
    /* 0x44 */ unk_44* _44;
    /* 0x48 */ GXColor _48;
    /* 0x4C */ Mtx _4C;
};


#endif
