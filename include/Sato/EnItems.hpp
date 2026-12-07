#ifndef EN_ITEMS_HPP
#define EN_ITEMS_HPP

#include <JSystem/JUtility/JUTColor.hpp>

#include "Koga/CharacterEventObserver.hpp"
#include "Koga/ToolData.hpp"
#include "Sato/EnemyStrategy.hpp"
#include "Sato/SaEnGenUtility.hpp"
#include "Koga/EnCondStrategies.hpp"
#include "Koga/EnAppear.hpp"
#include "Koga/EnThrowUp.hpp"

class EnItem : public EnemyStrategy, public Koga::CharacterEventObserver {
public:
    enum Flags {
        ITEM_FLAG_1 = 0x1,
        ITEM_FLAG_2 = 0x2,
        ITEM_FLAG_4 = 0x4,
        ITEM_FLAG_6 = 0x6,
        ITEM_FLAG_10 = 0x10,
        ITEM_FLAG_14 = 0x14,
    };

    EnItem();
    virtual ~EnItem();

    // From EnemyStrategy
    virtual void doBehavior(); // fn_800CFB5C
    virtual void doBehaviorInit(); // fn_800CFBC0

    // From Koga::CharacterEventObserver
    virtual bool onCaptureEnd(Koga::CharacterEvent* pMsg); // fn_800D04A4
    virtual bool onPlayerLeftRoom(Koga::CharacterEvent* pMsg); // fn_800CFC6C

    // From this class
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();
    virtual bool EnItem_fn_800D00B4();

    // ptmf
    bool state_0_Init();
    bool state_0_Behavior();
    bool state_1_Init();
    bool state_1_Behavior();
    bool state_2_Init();
    bool state_2_Behavior();
    bool state_3_Init();
    bool state_3_Behavior();

    // Gets the strategy used for checking if the item can appear.
    EnemyStrategy* getCondStrategy(CondTypes);
    // Gets the strategy used for checking if the item should appear.
    EnemyStrategy* getAppearStrategy(AppearTypes);

    bool fn_800CFFDC();
    bool fn_800D0070();

    void fn_800D00BC();
    void fn_800D01EC();

    bool checkItemFlag(u32 flag) { return !!(mFlags & flag); }
    void setFlagOn(u32 flag) { mFlags |= flag; }
    void setFlagOff(u32 flag) { mFlags &=~flag; }

public:
    /* 0x18 */ CondAlwaysTrue mAlwaysTrueCond;
    /* 0x2C */ EnCondStrategies mCondStrategies;
    /* 0x74 */ EnAppearAlpha mAppearAlpha;
    /* 0x88 */ EnemyStrategy* mCondStrategy;
    /* 0x8C */ EnemyStrategy* mAppearStrategy;
    /* 0x90 */ bool _90;
    /* 0x91 */ u8 _91;
    /* 0x94 */ u32 mFlags;
    /* 0x98 */ ToolDataRef _98;
};

class EnItemThrowUp : public EnItem {
public:
    EnItemThrowUp() { }

    // From EnItem
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();

    // From this class
    virtual void onThrowUp();

    inline void playThrowUpSound(s32 soundID);

    /* 0x0A0 */ EnThrowUp mThrowUp;
    /* 0x144 */ s32 mThrowCount;
};

class EnFiniteItemParams : public TParams {
public:
    EnFiniteItemParams() :
    TParams("/param/th/EnFiniteItem.prm"),
    PARAM_INIT(mIgnoreTime, 90),
    PARAM_INIT(mLife, 480),
    PARAM_INIT(mBlinkFeq, 3),
    PARAM_INIT(mBlinkLife, 50)
    { }

    /* 0x0C */ TParamT<s32> mIgnoreTime;
    /* 0x18 */ TParamT<s32> mLife;
    /* 0x24 */ TParamT<s32> mBlinkFeq;
    /* 0x30 */ TParamT<s32> mBlinkLife;
};

class EnFiniteItem : public EnItemThrowUp, private SaEnZakoUtility {
public:
    EnFiniteItem();

    // From SaEnZakoUtility
    virtual void vt_08();

    // From this class
    virtual void onBlink();
    virtual void onNoBlink();
    virtual bool EnFiniteItem_fn_800D1318();

    void fn_800D116C(EnZako*, bool);
    void fn_800D11AC(EnZako*);
    void loadFiniteItemParams(const char* pParamFilename);
    void updateBlink();
    bool fn_800D13D4();
    void disappear();

    /* 0x1AC */ s32 mCurrentLife;
    /* 0x1B0 */ s32 mBlinkTimer;
    /* 0x1B4 */ EnFiniteItemParams mFiniteParams;
};


class EnKeyParams : public TParams {
public:
    EnKeyParams() :
        TParams("/param/th/EnKey.prm"),
        PARAM_INIT(sIgnoreColFrame, 10.0f)
    { }

    f32 getIgnoreColFrame() const {
        return sIgnoreColFrame.get();
    }
public:
    /* 0xC */ TParamT<f32> sIgnoreColFrame;
};

class EnKey : public EnFiniteItem {
public:
    EnKey();
    virtual ~EnKey() {};

    // From EnFiniteItem -> EnItemThrowUp -> EnItem -> Koga::CharacterEventObserver
    virtual bool onCaptureEnd(Koga::CharacterEvent* pMsg);

    // From EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();

    // From EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();

    // From EnJewel -> EnFiniteItem
    virtual bool EnFiniteItem_fn_800D1318();
public:
    static EnKeyParams sParams;
public:
    /* 0x210 */ bool _210;
};

class EnMarioItemParams : public TParams {
public:
    EnMarioItemParams() :
        TParams("/param/th/EnItem.prm"),
        PARAM_INIT(mFlagOnId, 0)
    { }

    /* 0xC */ TParamT<u8> mFlagOnId;
};

class EnMarioItem : public EnFiniteItem {
public:
    EnMarioItem() :
        mItemParams()
    { };

    virtual ~EnMarioItem() {};

    // From EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();

    // From EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();

    // From EnJewel -> EnFiniteItem
    virtual bool EnFiniteItem_fn_800D1318();

    /* 0x210 */ u32 _210;
    /* 0x214 */ EnMarioItemParams mItemParams;
};

class EnNegativeItemParams : public TParams {
public:
    EnNegativeItemParams() :
        TParams("/param/th/EnNegativeItem.prm"),
        PARAM_INIT(mScaleRatio, 0.3f),
        PARAM_INIT(mScaleFrame, 300),
        PARAM_INIT(mTailColor, JUtility::TColor(255, 0, 200, 255)),
        PARAM_INIT(mTailLife, 30)
    { }
public:
    /* 0x0C */ TParamT<f32> mScaleRatio;
    /* 0x20 */ TParamT<s32> mScaleFrame;
    /* 0x34 */ TParamT<JUtility::TColor> mTailColor;
    /* 0x48 */ TParamT<s32> mTailLife;
};

class EnNegativeItem : public EnFiniteItem {
public:
    EnNegativeItem() {};
    virtual ~EnNegativeItem() {};

    // From EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();

    // From EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();
public:
    static EnNegativeItemParams sParams;
public:
    /* 0x210 */ u8 mTrail[0x258 - 0x210]; // TODO: Is currently undecompiled class
};

class EnHeartItem : public EnFiniteItem {
public:
    EnHeartItem() {};
    virtual ~EnHeartItem();

    // From EnFiniteItem -> EnItemThrowUp -> EnItem -> EnemyStrategy
    virtual void init();

    // From EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();

    // From EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();
};

class EnJewel : public EnFiniteItem {
public:
    EnJewel() {};
    virtual ~EnJewel();

    // From EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00A8();
    virtual void EnItem_fn_800D00AC();
    virtual void EnItem_fn_800D00B0();

    // From EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();

    /* 0x210 */ f32 _210;
    /* 0x214 */ f32 _214;
};

class EnPearl : public EnJewel {
public:
    EnPearl();
    virtual ~EnPearl() {};

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual bool EnItem_fn_800D00B4();
};

class EnGold : public EnJewel {
public:
    EnGold() {};
    virtual ~EnGold() {};

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();
};

class EnElementJewel : public EnJewel {
public:
    EnElementJewel();
    virtual ~EnElementJewel();


    // From EnJewel -> EnFiniteItem -> EnItemThrowUp -> EnItem -> Koga::CharacterEventObserver
    virtual bool onCaptureEnd(Koga::CharacterEvent* pMsg);

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp -> EnItem
    virtual void initItemParams();
    virtual void EnItem_fn_800D00B0();

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();

    // From EnJewel -> EnFiniteItem
    virtual bool EnFiniteItem_fn_800D1318();
};

class EnCrown : public EnJewel {
public:
    EnCrown() {};
    virtual ~EnCrown() {};

    // From EnJewel -> EnFiniteItem -> EnItemThrowUp
    virtual void onThrowUp();

    // From EnJewel -> EnFiniteItem
    virtual bool EnFiniteItem_fn_800D1318();
};

#endif
