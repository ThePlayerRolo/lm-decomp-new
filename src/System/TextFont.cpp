#include "System/TextFont.hpp"
#include "JSystem/J2D/J2DPrint.hpp"
#include "types.h"

JUTResFont sTextFont;
J2DPrint* lbl_804D8470;

u8 sTextFontRes[] = {
    #if (false)
    #include "sTextFontRes.inc"
    #else
    0
    #endif
};

extern u16 lbl_804D8488;

void initTextFont() {
    sTextFont.initiate(static_cast<ResFONT*>((void*)sTextFontRes), nullptr);
    lbl_804D8470 = new J2DPrint(&sTextFont, 0);
}

JUTResFont* getTextFont() {
    return &sTextFont;
}
