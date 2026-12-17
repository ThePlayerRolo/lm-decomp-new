#include "System/dataselect.hpp"
#include "JSystem/JKernel/JKRMemArchive.hpp"
#include "JSystem/JSupport/JSUMemoryInputStream.hpp"
#include "System/DiscFile.hpp"
#include "System/Scenes/J2DNameTexture_k.hpp"
#include "JSystem/J2D/J2DScreen.hpp"
#include "JSystem/J2D/J2DTextBox.hpp"
#include "System/TextFont.hpp"

extern void fn_8004D3BC();

dummy_float_data()
enemies_float_data()

#if VERSION == VERSION_USA
#define RES_SLCT_PATH "/Kawano/ENGLISH/res_slct.szp"
#else
#define RES_SLCT_PATH "/Kawano/res_slct.szp"
#endif

static const char* bloFilePaths[3] = {
    "/blo/file_select_1.blo",
    "/blo/file_select_2.blo",
    "/blo/option_1.blo",
};

// TODO: Better names for these arrays
static u32 curPaneNames[4] = {'cur1', 'cur2', 'cur3', 'curo'};
static u32 tiaPaneNames[4] = {'ti1a', 'ti2a', 'ti3a', 'ti4a'};
static u32 tibPaneNames[4] = {'ti1b', 'ti2b', 'ti3b', 'ti4b'};
static u32 fraPaneNames[4] = {'fra1', 'fra2', 'fra3', 'frao'};
static u32 tgPaneNames[5] = {'tg11', 'tg12', 'tg20', 'tg31', 'tg32'};
static u32 lcePaneNames[3] = {'plce', '2lce', '3lce'};
static u32 cnmPaneNames[3] = {'1cnm', '2cnm', '3cnm'};
static u32 cnwPaneNames[3] = {'1cnw', '2cnw', '3cnw'};

static u32 e4aPaneNames[3] = {'me4a', '2e4a', '3e4a'};
static u32 meaPaneNames[2] = {'me5a', 'me6a'};
static u32 e4bPaneNames[3] = {'me4b', '2e4b', '3e4b'};
static u32 mebPaneNames[2] = {'me5b', 'me6b'};


static u32 tnnPaneNames[3][4] = {
    {'tere', 'tnsl', 'tnn5', 'tnn0'},
    {'2ere', '2nsl', '2nn5', '2nn0'},
    {'3ere', '3nsl', '3nn5', '3nn0'},
};

static u32 tnmPaneNames[3][2] = {
    {'tnm2', 'tnm1'},
    {'2tm2', '2tm1'},
    {'3tm2', '3tm1'},
};

static u32 cmPaneNames[3][3] = {
    {'gcm2', 'gcm1', 'gnmg'},
    {'2cm2', '2cm1', '2nmg'},
    {'3cm2', '3cm1', '3nmg'},
};

static u32 mnPaneNames[3][9] = {
    {'gnm9', 'gnm8', 'gnm7', 'gnm6', 'gnm5', 'gnm4', 'gnm3', 'gnm2', 'gnm1'},
    {'2nm9', '2nm8', '2nm7', '2nm6', '2nm5', '2nm4', '2nm3', '2nm2', '2nm1'},
    {'3nm9', '3nm8', '3nm7', '3nm6', '3nm5', '3nm4', '3nm3', '3nm2', '3nm1'},
};

static u32 movPaneNames[4] = {'mov1', 'mov2', 'mov3', 'movo'};
static u32 picPaneNames[4] = {'pic1', 'pic2', 'pic3', 'pico'};
static u32 shaPaneNames[4] = {'sha1', 'sha2', 'sha3', 'sha4'};
static u32 m1aPaneNames[7] = {'m11a', 'm21a', 'm22a', 'm23a', 'm31a', 'm32a', 'm33a'};
static u32 m1bPaneNames[7] = {'m11b', 'm21b', 'm22b', 'm23b', 'm31b', 'm32b', 'm33b'};
static u32 eraPaneNames[8] = {'er1a', 'er2a', 'e31a', 'e32a', 'e33a', 'e34a', 'e41a', 'e42a'};
static u32 erbPaneNames[8] = {'er1b', 'er2b', 'e31b', 'e32b', 'e33b', 'e34b', 'e41b', 'e42b'};
static u32 d1aPaneNames[3] = {'d1sa', 'd1va', 'd1ca' };
static u32 d1bPaneNames[3] = {'d1sb', 'd1vb', 'd1cb' };
static u32 o1aPaneNames[6] = {'o1sa', 'o1va', 'o1ca', 'o1ba', 'o1oa', 'o1pa' };
static u32 o1bsPaneNames[6] = {'o1sb', 'o1vb', 'o1cb', 'o1bb', 'o1ob', 'o1pb' };
static u32 o2aPaneNames[3] = {'o2sa', 'o2va', 'o2ca' };
static u32 o2bPaneNames[3] = {'o2sb', 'o2vb', 'o2cb' };
static u32 o1cPaneNames[6] = {'oc1s', 'oc1v', 'oc1c', 'oc1b', 'oc1o', 'oc1p' };
static u32 arlPaneNames[3] = {'arsl', 'arvl', 'arcl' };
static u32 arrPaneNames[3] = {'arsr', 'arvr', 'arcr' };
static u32 smpPaneNames[6] = { 'smpl', 'chg1', 'chg2', 'chg3', 'chl1', 'frao' };
static u32 ti4PaneNames[6] = { 'ti4a', 'ti4b', 'curo', 'frao', 'movo', 'shao' };
static u32 aoPaneNames[5] = { 'frao', 'movo', 'ti4a', 'ti4b', 'shao' };

static u32 ye1aPaneNames[2] = { 'ye1a', 'no1a' };
static u32 ye1bPaneNames[2] = { 'ye1b', 'no1b' };
static u32 oc1PaneNames[2] = {'oc1y', 'oc1n' };
static u32 ye2aPaneNames[2] = { 'ye2a', 'no2a' };
static u32 ye2bPaneNames[2] = { 'ye2b', 'no2b' };
static u32 oc2PaneNames[2] = {'oc2y', 'oc2n' };
static u32 svaPaneNames[2] = { 'sv1a', 'sv2a' };
static u32 svbPaneNames[2] = { 'sv1b', 'sv2b' };

static const char* cursorTexPaths[3] = {
    "/timg/cursorb1.bti",
    "/timg/cursorb2.bti",
    "/timg/cursorb3.bti",
};

static const char* framePictureTexPaths[3] = {
    "/timg/frame_picture_1.bti",
    "/timg/frame_picture_2.bti",
    "/timg/frame_picture_3.bti"
};

static const char* opSoundATexPaths[3] = {
    "/timg/e_op_2_mono_a.bti",
    "/timg/e_op_2_stereo_a.bti",
    "/timg/e_op_2_surround_a.bti"
};

static const char* optOffOnATexPaths[2] = {
    "/timg/e_op_2_off_a.bti",
    "/timg/e_op_2_on_a.bti"
};

static const char* optTypeATexPaths[2] = {
    "/timg/e_op_2_typea_a.bti",
    "/timg/e_op_2_typeb_a.bti"
};

static const char* opSoundBTexPaths[3] = {
    "/timg/e_op_2_mono_b.bti",
    "/timg/e_op_2_stereo_b.bti",
    "/timg/e_op_2_surround_b.bti"
};

static const char* optOffOnBTexPaths[2] = {
    "/timg/e_op_2_off_b.bti",
    "/timg/e_op_2_on_b.bti"
};

static const char* optTypeBTexPaths[2] = {
    "/timg/e_op_2_typea_b.bti",
    "/timg/e_op_2_typeb_b.bti"
};

// array unused, however strings are still emitted in the final build
static const char* txCommentTexPaths[2] = {
    "/timg/tx_comment_1.bti",
    "/timg/tx_comment_2.bti",
};

static const char* dataInfoNumberTexPaths[10] = {
    "/timg/datainfo_number_0.bti",
    "/timg/datainfo_number_1.bti",
    "/timg/datainfo_number_2.bti",
    "/timg/datainfo_number_3.bti",
    "/timg/datainfo_number_4.bti",
    "/timg/datainfo_number_5.bti",
    "/timg/datainfo_number_6.bti",
    "/timg/datainfo_number_7.bti",
    "/timg/datainfo_number_8.bti",
    "/timg/datainfo_number_9.bti",
};

static const char* demoMdlPaths[4] = {
    "/k_select.mdl",
    "/select.mdl",
    "/optdemo1.mdl",
    "/optdemo2.mdl"
};

static const char* demoKeyAnmPaths[4] = {
    "/k_select.key",
    "/select.key",
    "/optdemo1.key",
    "/optdemo2.key"
};

static const char* demoCamAnmPaths[4] = {
    "",
    "select.scd",
    "optdemo1.scd",
    "optdemo2.scd"
};

static const char* demoScoAnmPaths[4] = {
    "",
    "select.sco",
    "optdemo1.sco",
    "optdemo2.sco"
};

static const char* demoClkAnmPaths[4] = {
    "/k_select.clk",
    "",
    "",
    ""
};

static const char* upToAreaText[4] = {
    "Up to Area 1",
    "Up to Area 2",
    "Up to Area 3",
    "Up to Area 4",
};

static int lbl_8033456C[12] = {
    0xFFFFFF8C, 0xFFFFFF99, 0xFFFFFFA6, 0xFFFFFFB9,
    0xFFFFFFC6,    0xFFFFFFD3,    0xFFFFFFE6,    0xFFFFFFF3,
    0, 65536, 2,3,
};

static const char* gameSettingHelpText[5] = {
    "Use the Control Stick\nto change settings.",
    "Press the A Button to check\nthe controller settings.",
    "Adjust the brightness on your TV until\nthe ghosts on the right start to disappear.",
    "Press the A Button to return\nto the previous menu.",
    "Press the A Button to view scenes from\nPikmin(TM) for NINTENDO GAMECUBE(TM).",
};

J2DScreen* DataSelect::sScreens[3];
J2DPicture* _C;
J2DNameTexture_k3_Wrapper pressedHakaseIcon;

JKRMemArchive* lbl_804D85E0;

DataSelect::DataSelect() : _460(0), _464(0), _874(-1) {
    init();
}

void DataSelect::init() {
    fn_8004D3BC();
    lbl_804D85E0 = static_cast<JKRMemArchive*>((void*)openCompressedArchive(RES_SLCT_PATH, nullptr));

    if (lbl_804D85E0 != nullptr) {
        for (s32 i = 0; i < 3; i++) {
            J2DScreen* screen = new J2DScreen();
            sScreens[i] = screen;

            void* fileData = lbl_804D85E0->getResource(bloFilePaths[i]);
            u32 size = JKRFileLoader::getResSize(fileData, nullptr);
            JSUMemoryInputStream memoryInputStream(fileData, size);
            sScreens[i]->set(&memoryInputStream);
        }
    }

    pressedHakaseIcon.load("/kawano/dmman/pressed/hakase_icon.bti");
    mRootPane = sScreens[0]->search('ROOT');

    for (s32 i = 0; i < 5; i++) {
        _350[i] = sScreens[0]->search(tgPaneNames[i]);
        _350[i]->show();
        _350[i]->setAlpha(0);
    }

    for (s32 i = 0; i < 3; i++) {
        _3B0[i] = static_cast<J2DTextBox*>(sScreens[0]->search(lcePaneNames[i]));
        _3B0[i]->setFont(getTextFont());
        _3BC[i] = static_cast<J2DTextBox*>(sScreens[0]->search(cnmPaneNames[i]));
        _3BC[i]->setFont(getTextFont());
        _3A4[i] = static_cast<J2DTextBox*>(sScreens[0]->search(cnwPaneNames[i]));
    }

    _A0 = static_cast<J2DTexture_k*>(sScreens[0]->search('m13a'));
    _A4 = static_cast<J2DTexture_k*>(sScreens[0]->search('m13b'));
    _A0->show();
    _A4->show();
    _A4->setAlpha(0);
    _5F8.init(static_cast<J2DTexture_k*>(sScreens[0]->search('m13b')), 4, 255);

    _A8 = static_cast<J2DTexture_k*>(sScreens[0]->search('m12a'));
    _AC = static_cast<J2DTexture_k*>(sScreens[0]->search('m12b'));
    _A8->show();
    _AC->show();
    _AC->setAlpha(0);
    _604.init(_AC, 4, 255);

    for (s32 i = 0; i < 2; i++) {
        _378[i] = static_cast<J2DTexture_k*>(sScreens[0]->search(svaPaneNames[i]));
        _380[i] = static_cast<J2DTexture_k*>(sScreens[0]->search(svbPaneNames[i]));
        _850[i].init(_380[i], 4, 255);
        _378[i]->show();
        _380[i]->show();
        _378[i]->setAlpha(0);
        _380[i]->setAlpha(0);
    }

    for (s32 i = 0; i < 2; i++) {
        _B0[i] = static_cast<J2DTexture_k*>(sScreens[0]->search(meaPaneNames[i]));
        _B8[i] = static_cast<J2DTexture_k*>(sScreens[0]->search(mebPaneNames[i]));
        _73C[i].init(_B8[i], 4, 255);
        _B0[i]->show();
        _B8[i]->show();
        _B0[i]->setAlpha(0);
        _B8[i]->setAlpha(0);
    }

    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 4; j++) {
            _D8[i][j] = static_cast<J2DTexture_k*>(sScreens[0]->search(tnnPaneNames[i][j]));
            _D8[i][j]->setAlpha(0);
        }
    }

    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 2; j++) {
            _108[i][j] = static_cast<J2DTexture_k*>(sScreens[0]->search(tnmPaneNames[i][j]));
            _108[i][j]->setAlpha(0);
        }
    }

    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 3; j++) {
            _18C[i][j] = static_cast<J2DTexture_k*>(sScreens[0]->search(cmPaneNames[i][j]));
            _18C[i][j]->setAlpha(0);
        }
        _448[i]._0 = _18C[i][2]->mBounds.x1;
        _448[i]._4 = _18C[i][2]->mBounds.y1;
    }

}
