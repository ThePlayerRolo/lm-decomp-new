#include <System/BinModel.hpp>
#include "System/DiscFile.hpp"
#include "System/MathUtils.hpp"
#include "System/Memory.hpp"
#include "dolphin/gx/GXEnum.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>

extern bool lbl_804D8230;

#define GET_BIN_DATA(type, offset) (type)(mData + offset)

Mtx lbl_803A4BD0;

BinModel::BinModel() {
    mLoadState = STATE_UNLOADED;
    reset();
    mFlags = 0;
}

void BinModel::reset() {
    mNodeCount = 0;
}

// https://decomp.me/scratch/pqgX8
void BinModel::fn_8001CFB4(s8 param_1, s16 param_2, Mtx pDst) {
    if (param_2 == -1) return;

    PSMTXCopy(pDst, mSceneGraphNodes[param_2]._54);
    fn_8001D96C(param_2, mSceneGraphNodes[param_2]._54);
    mNodeCount++;

    if (param_1 == 0) {
        s16 nextSiblingIdx = mSceneGraphNodes[param_2].mNextSiblingIdx;
        if (nextSiblingIdx != -1) {
            PSMTXCopy(pDst, mSceneGraphNodes[nextSiblingIdx]._54);
            fn_8001D96C(nextSiblingIdx, mSceneGraphNodes[nextSiblingIdx]._54);
            mNodeCount++;
            fn_8001CFB4(0, mSceneGraphNodes[nextSiblingIdx].mNextSiblingIdx, pDst);
            fn_8001CFB4(0, mSceneGraphNodes[nextSiblingIdx].mFirstChildIdx, mSceneGraphNodes[nextSiblingIdx]._54);
        }

    }

    s16 firstChildIdx = mSceneGraphNodes[param_2].mFirstChildIdx;
    MtxPtr parentMtx = mSceneGraphNodes[param_2]._54;

    if (firstChildIdx != -1) {
        PSMTXCopy(parentMtx, mSceneGraphNodes[firstChildIdx]._54);
        fn_8001D96C(firstChildIdx, mSceneGraphNodes[firstChildIdx]._54);
        mNodeCount++;

        fn_8001CFB4(0, mSceneGraphNodes[firstChildIdx].mNextSiblingIdx, parentMtx);
        fn_8001CFB4(0, mSceneGraphNodes[firstChildIdx].mFirstChildIdx, mSceneGraphNodes[firstChildIdx]._54);
    }
}

void BinModel::loadFromHeader() {
    Header* header = getHeader();

    mTextures = GET_BIN_DATA(Texture*, header->mTexturesOffset);
    mSamplers = GET_BIN_DATA(Sampler*, header->mSamplersOffset);
    mVtxPositions = GET_BIN_DATA(void*, header->mVtxPositionsOffset);
    mMaterials = GET_BIN_DATA(Material*, header->mMaterialsOffset);
    mVertexGroups = GET_BIN_DATA(VertexGroup*, header->mVertexGroupsOffset);
    mSceneGraphNodes = GET_BIN_DATA(SceneGraphNode*, header->mSceneGraphNodesOffset);
    _40 = GET_BIN_DATA(unk_40*, header->_40);
    _44 = GET_BIN_DATA(unk_44*, header->_44);

    if (header->mVtxNormalsOffset == 0) {
        mVtxNormals = nullptr;
    } else {
        mVtxNormals = GET_BIN_DATA(void*, header->mVtxNormalsOffset);
    }

    if (header->mVtxColors0Offset == 0) {
        mVtxColors0 = nullptr;
    } else {
        mVtxColors0 = GET_BIN_DATA(GXColor*, header->mVtxColors0Offset);
    }

    if (header->mVtxTex0CoordsOffset == 0) {
        mVtxTex0Coords = nullptr;
    } else {
        mVtxTex0Coords = GET_BIN_DATA(void*, header->mVtxTex0CoordsOffset);
    }

    if (header->mVtxTex1CoordsOffset == 0) {
        mVtxTex1Coords = nullptr;
    } else {
        mVtxTex1Coords = GET_BIN_DATA(void*, header->mVtxTex1CoordsOffset);
    }

    if (header->mVtxTex2CoordsOffset == 0) {
        mVtxTex2Coords = nullptr;
    } else {
        mVtxTex2Coords = GET_BIN_DATA(void*, header->mVtxTex2CoordsOffset);
    }

    if (header->mVtxTex3CoordsOffset == 0) {
        mVtxTex3Coords = nullptr;
    } else {
        mVtxTex3Coords = GET_BIN_DATA(void*, header->mVtxTex3CoordsOffset);
    }
}

static void discLoadCallback(void* param_1, DiscFileInfo* pInfo) {
    BinModel* model = static_cast<BinModel*>(getDiscFileCallbackArg(pInfo));
    u8* data = getDiscFileFileBuffer(pInfo);

    model->load(data, 0);
}

BOOL BinModel::loadFromFile(const char* pFileName, u8* pBuffer, u32 bufferSize) {
    mLoadState = STATE_UNLOADED;
    reset();

    if (pFileName == nullptr) return FALSE;

    if (pBuffer == nullptr) {
        DVDFileInfo info;
        DVDOpen(pFileName, &info);
        mData = static_cast<u8*>(allocMem((info.length + 0x1F) & 0xFFFFFFE0, 32));
        mSize = (info.length + 0x1F) & 0xFFFFFFE0;
        DVDClose(&info);
    } else {
        mData = pBuffer;
        mSize = bufferSize;
    }

    u32 fileNameLength = strlen(pFileName);

    if (strcmp(pFileName + (fileNameLength - 4), ".bin") == 0) {
        openDiscFileAsync(pFileName, discLoadCallback, mData, this);
    } else {
        if (strcmp(pFileName + (fileNameLength - 4), ".szp") == 0) {
            // Never finished
        }
    }

    return TRUE;
}

void BinModel::load(u8* pData, u32 size) {
    Mtx mtx;

    mData = pData;

    if (size != 0) {
        mSize = size;
    }

    mLoadState = STATE_DATA_LOADED;
    reset();
    loadFromHeader();
    PSMTXIdentity(mtx);
    PSMTXCopy(mtx, mSceneGraphNodes[0]._54);
    fn_8001D96C(0, mSceneGraphNodes[0]._54);
    mNodeCount++;
    fn_8001CFB4(0, mSceneGraphNodes->mNextSiblingIdx, mtx);
    fn_8001CFB4(0, mSceneGraphNodes->mFirstChildIdx, mSceneGraphNodes[0]._54);

    DCFlushRange(mData, mSize);

    mLoadState = STATE_SCENE_LOADED;
}

void BinModel::fn_8001D4C0() {
    static GXVtxDescList defaultVtxDesc[22] = {
        {GX_VA_PNMTXIDX, GX_NONE},
        {GX_VA_TEX0MTXIDX, GX_NONE},
        {GX_VA_TEX1MTXIDX, GX_NONE},
        {GX_VA_TEX2MTXIDX, GX_NONE},
        {GX_VA_TEX3MTXIDX, GX_NONE},
        {GX_VA_TEX4MTXIDX, GX_NONE},
        {GX_VA_TEX5MTXIDX, GX_NONE},
        {GX_VA_TEX6MTXIDX, GX_NONE},
        {GX_VA_TEX7MTXIDX, GX_NONE},
        {GX_VA_POS, GX_INDEX16},
        {GX_VA_NRM, GX_INDEX16},
        {GX_VA_CLR0, GX_INDEX16},
        {GX_VA_CLR1, GX_NONE},
        {GX_VA_TEX0, GX_INDEX16},
        {GX_VA_TEX1, GX_INDEX16},
        {GX_VA_TEX2, GX_INDEX16},
        {GX_VA_TEX3, GX_INDEX16},
        {GX_VA_TEX4, GX_INDEX16},
        {GX_VA_TEX5, GX_INDEX16},
        {GX_VA_TEX6, GX_INDEX16},
        {GX_VA_TEX7, GX_INDEX16},
        {GX_VA_NULL, GX_NONE},

    };

    static GXVtxAttrFmtList defaultAttrFmt[12] = {
        {GX_VA_POS, GX_CLR_RGBA, GX_RGBA4, 0},
        {GX_VA_NRM, GX_CLR_RGB, GX_F32, 0},
        {GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0},
        {GX_VA_TEX0, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX1, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX2, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX3, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX4, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX5, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX6, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_TEX7, GX_CLR_RGBA, GX_F32, 0},
        {GX_VA_NULL, GX_CLR_RGBA, GX_F32, 0},
    };

    Header* header = getHeader();

    GXSetVtxDescv(defaultVtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, defaultAttrFmt);

    if ((header->mFlags & Header::FLAG_F32_POSITION) != 0) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, mVtxPositions, sizeof(f32) * 3);
    } else {
        GXSetArray(GX_VA_POS, mVtxPositions, sizeof(s16) * 3);
    }

    GXSetArray(GX_VA_NRM, mVtxNormals, sizeof(f32) * 3);
    GXSetArray(GX_VA_CLR0, mVtxColors0, sizeof(GXColor));
    GXSetArray(GX_VA_TEX0, mVtxTex0Coords, sizeof(f32) * 2);
    GXSetArray(GX_VA_TEX1, mVtxTex1Coords, sizeof(f32) * 2);
    GXSetArray(GX_VA_TEX2, mVtxTex2Coords, sizeof(f32) * 2);
    GXSetArray(GX_VA_TEX3, mVtxTex3Coords, sizeof(f32) * 2);
}

void BinModel::fn_8001D5B8(s16 idx) {
    u32 flags = mVertexGroups[idx].mFlags;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);

    if (mVertexGroups[idx].mBitNormals) {
        GXSetVtxDesc(GX_VA_NBT, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NBT, GX_NRM_NBT3, GX_F32, 0);
    } else {
        if ((flags & VertexGroup::FLAG_HAS_NRM) != 0) {
            GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
        }

        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_CLR_RGB, GX_F32, 0);
    }

    if ((flags & VertexGroup::FLAG_HAS_CLR) != 0) {
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    }

    if ((flags & VertexGroup::FLAG_HAS_TEX0) != 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    }

    if ((flags & VertexGroup::FLAG_HAS_TEX1) != 0) {
        GXSetVtxDesc(GX_VA_TEX1, GX_INDEX16);
    }

    if ((flags & VertexGroup::FLAG_HAS_TEX2) != 0) {
        GXSetVtxDesc(GX_VA_TEX2, GX_INDEX16);
    }

    if ((flags & VertexGroup::FLAG_HAS_TEX3) != 0) {
        GXSetVtxDesc(GX_VA_TEX3, GX_INDEX16);
    }
}

// https://decomp.me/scratch/QT2Cm
void BinModel::loadTexture(GXTexObj* pDst, s16 idx, u32 textureIdx) {
    Sampler* sampler = &mSamplers[mMaterials[idx].mSamplerIndices[(u8)textureIdx]];
    Texture* texInfo = &mTextures[sampler->mTextureIndex];

    u8 mipMap = sampler->mMipMap;
    GXInitTexObj(pDst, (u8*)mTextures + texInfo->mImagePtrOffset, texInfo->mWidth, texInfo->mHeight, static_cast<GXTexFmt>(texInfo->mFormat),
        static_cast<GXTexWrapMode>(sampler->mWrapS), static_cast<GXTexWrapMode>(sampler->mWrapT), mipMap);

    if (mipMap == 0) {
        GXInitTexObjLOD(pDst, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    } else {
        GXInitTexObjLOD(pDst, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, sampler->mMaxLOD, -0.3f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}


u8 BinModel::fn_8001D7FC(s16 idx, u32 textureIdx) {

    // huh?
    u8 tmp = mMaterials[idx]._2;

    if (mMaterials[idx]._2 != 0) {
        return tmp;
    }

    s16 samplerIndex = mMaterials[idx].mSamplerIndices[(u8)textureIdx];

    if (samplerIndex == -1) {
        return 0;
    }

    Sampler* sampler = &mSamplers[samplerIndex];

    return sampler->_6;
}

u8 BinModel::fn_8001D854(s16 idx, u32 textureIdx) {
    s16 samplerIndex = mMaterials[idx].mSamplerIndices[(u8)textureIdx];

    if (samplerIndex == -1) {
        return 0;
    }

    Sampler* sampler = &mSamplers[samplerIndex];

    return sampler->_A;
}

void BinModel::setCullMode(s16 idx) {
    if (!lbl_804D8230) {
        GXSetCullMode(static_cast<GXCullMode>(mVertexGroups[idx].mCullMode));
        return;
    }

    // Question for the Nintendo dev who programmed this: Why? Why have two seperate values for the cull modes?
    switch (mVertexGroups[idx].mCullMode) {
        case VertexGroup::CULL_FRONT:
            GXSetCullMode(GX_CULL_FRONT);
            break;
        case VertexGroup::CULL_BACK:
            GXSetCullMode(GX_CULL_BACK);
            break;
        case VertexGroup::CULL_NONE:
            GXSetCullMode(GX_CULL_NONE);
            break;
    }
}

void BinModel::drawNode(s16 idx) {
    // u8 cast is required to prevent extra mulli instruction
    u8* VertexGroupPtr = (u8*)mVertexGroups;

    GXCallDisplayList(VertexGroupPtr + mVertexGroups[idx].mDisplayListOffset, mVertexGroups[idx].mDisplayListSize * 32);
}

// https://decomp.me/scratch/0CqUZ
void BinModel::fn_8001D96C(s16 idx, Mtx pDst) {
    SceneGraphNode& node = mSceneGraphNodes[idx];

    f32 scaleX = node.mScale.x; // f0
    f32 scaleY = node.mScale.y; // f1
    f32 scaleZ = node.mScale.z; // f2

    u16 angleX = ((u16)(0.5 + 182.04444 * node.mRotation.x) >> 4) & 0xFFFF;
    u16 angleY = ((u16)(0.5 + 182.04444 * node.mRotation.y) >> 4) & 0xFFFF;
    u16 angleZ = ((u16)(0.5 + 182.04444 * node.mRotation.z) >> 4) & 0xFFFF;

    f32 sinX = sinTable[angleX]; // f6
    f32 sinY = sinTable[angleY]; // f13
    f32 sinZ = sinTable[angleZ]; // f27
    f32 cosX = cosTable[angleX]; // f7
    f32 cosY = cosTable[angleY]; // f8
    f32 cosZ = cosTable[angleZ]; // f26

    f32 translationX = node.mTranslation.x;
    f32 translationY = node.mTranslation.y;
    f32 translationZ = node.mTranslation.z;

    Mtx mtx;

    mtx[0][0] = scaleX * (cosZ * cosY);
    mtx[0][1] = scaleY * (-sinZ * cosX + sinX * (cosZ * sinY));
    mtx[0][2] = scaleZ * ((cosX * (cosZ * sinY)) + (sinZ * sinX));
    mtx[0][3] = translationX;

    mtx[1][0] = scaleX * (sinZ * cosY);
    mtx[1][1] = scaleY * ((sinX * (cosZ * sinY)) + cosZ * cosX);
    mtx[1][2] = scaleZ * ((-cosZ * sinX) + cosX * (cosZ * sinY));
    mtx[1][3] = translationY;

    mtx[2][0] = scaleX * -sinY;
    mtx[2][1] = scaleY * (cosY * sinX);
    mtx[2][2] = scaleZ * (cosY * cosX);
    mtx[2][3] = translationZ;

    PSMTXConcat(pDst, mtx, pDst);
}

void* BinModel::fn_8001DB30(s16 idx) {
    u8* sceneGraphNodeStart = (u8*)mSceneGraphNodes;


    return sceneGraphNodeStart + mSceneGraphNodes[idx]._50;
}

void BinModel::fn_8001DB4C(s16 idx, GXColor& rColor) {
    if (checkFlag(FLAG_1)) {
        rColor.r = _48.r;
        rColor.g = _48.g;
        rColor.b = _48.b;
        rColor.a = _48.a;
        return;
    }

    Material& material = mMaterials[idx];

    rColor.r = mMaterials[idx].mDiffuseColor.r;
    rColor.g = mMaterials[idx].mDiffuseColor.g;
    rColor.b = mMaterials[idx].mDiffuseColor.b;
    rColor.a = mMaterials[idx].mDiffuseColor.a;
}

void BinModel::fn_8001DBC8(const GXColor& rColor) {
    _48.r = rColor.r;
    _48.g = rColor.g;
    _48.b = rColor.b;
    _48.a = rColor.a;

    setFlagOn(FLAG_1);
}

BOOL BinModel::fn_8001DBF8(s16 materialIdx, s16 param_2, s16* param_3) {
    if ((getHeader()->mFlags & Header::FLAG_1) != 0) {

        *param_3 = _40[mMaterials[materialIdx]._1A]._4[param_2];

        if (*param_3 == -1) {
            return FALSE;
        }

        return (_44[*param_3].mFlags & unk_44::FLAG_1);
    }

    return FALSE;
}

// https://decomp.me/scratch/06aOR
MtxPtr BinModel::fn_8001DC6C(s16 idx) {
    unk_44* var1 = &_44[idx];

    if (var1->checkFlag(unk_44::FLAG_2)) {

        // todo: are these temp values real? Or does it reveal something bigger?
        f32 tmp_4 = var1->_4;
        f32 tmp_8 = var1->_8;
        f32 tmp_10 = var1->_10;

        f32 tmp_14 = var1->_14;
        f32 sinC = sinf(var1->get_C());
        f32 cosC = cosf(var1->get_C());

        f32 ntmp_4 = -tmp_4;
        f32 tmp_18 = var1->_18;
        f32 tmp_1C = var1->_1C;
        f32 tmp_cos_8 = tmp_8 * cosC;


        lbl_803A4BD0[0][0] = tmp_4 * cosC;
        lbl_803A4BD0[0][1] = ntmp_4 * sinC;
        lbl_803A4BD0[0][2] = 0.0f;

        lbl_803A4BD0[0][3] = tmp_10 + (tmp_18 + ((tmp_18 * (ntmp_4 * cosC)) + (tmp_1C * (tmp_4 * sinC))));
        lbl_803A4BD0[1][0] = tmp_8 * sinC;
        lbl_803A4BD0[1][1] = tmp_cos_8;
        lbl_803A4BD0[1][2] = 0.0f;
        lbl_803A4BD0[1][3] = tmp_14 + (tmp_1C + ((tmp_18 * (-tmp_8 * sinC)) - (tmp_1C * tmp_cos_8)));

        lbl_803A4BD0[2][0] = 0.0f;
        lbl_803A4BD0[2][1] = 0.0f;
        lbl_803A4BD0[2][2] = 1.0f;
        lbl_803A4BD0[2][3] = 0.0f;

        PSMTXConcat(lbl_803A4BD0, _4C, lbl_803A4BD0);
        return lbl_803A4BD0;
    }

    return _4C;
}


void BinModel::fn_8001DDC0(Mtx mtx) {
    _4C[0][0] = mtx[0][0];
    _4C[0][1] = mtx[0][1];
    _4C[0][2] = mtx[0][2];
    _4C[0][3] = 0.0f;

    _4C[1][0] = mtx[1][0];
    _4C[1][1] = mtx[1][1];
    _4C[1][2] = mtx[1][2];
    _4C[1][3] = 0.0f;

    _4C[2][0] = mtx[2][0];
    _4C[2][1] = mtx[2][1];
    _4C[2][2] = mtx[2][2];
    _4C[2][3] = 0.0f;
}
