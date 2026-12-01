#ifndef _JAUDIO_CMDSTACK_H
#define _JAUDIO_CMDSTACK_H

#include "types.h"

BEGIN_SCOPE_EXTERN_C

typedef struct seqp_ seqp_;
typedef struct JPorthead_ JPorthead_;

typedef struct JPortArgs_ {
    /* 0x00 */ seqp_* track;
    /* 0x04 */ u32 flags;
    /* 0x08 */ f32 trackVolume;
    /* 0x0C */ f32 trackPitch;
    /* 0x10 */ f32 trackPan;
    /* 0x14 */ f32 trackFxmix;
    /* 0x18 */ f32 trackDolby;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ u32 _20;
    /* 0x24 */ f32 trackTempo;
} JPortArgs_;

typedef void (*JPortCallback)(JPortArgs_*);

typedef struct JPortCmd_ {
	/* 0x00 */ u32 _0;
	/* 0x04 */ u8 _4[0xC - 0x4];
	/* 0x0C */ JPorthead_* queue;
	/* 0x10 */ JPortCmd_* next;
	/* 0x14 */ JPortCallback callback;
	/* 0x18 */ JPortArgs_* args;
} JPortCmd_;

typedef struct JPorthead_ {
	JPortCmd_* first; // _00
	JPortCmd_* last; // _04
} JPorthead_;

void Add_PortcmdOnce(JPortCmd_*);
void Add_PortcmdStay(void); // UNUSED but we know it's extern "C"
BOOL Set_Portcmd(JPortCmd_*, JPortCallback, JPortArgs_*);
BOOL Add_Portcmd(JPorthead_*, JPortCmd_*);
void Cancel_Portcmd(void);     // UNUSED but we know it's extern "C"
void Cancel_PortcmdStay(void); // UNUSED but we know it's extern "C"
int Jac_Portcmd_Proc_Once(JPorthead_*);
int Jac_Portcmd_Proc_Stay(JPorthead_*);
void Jac_Porthead_Init(JPorthead_*);
void Jac_Portcmd_Init(void);
void JP_Pitch1Shot(void); // UNUSED but we know it's extern "C"
void JP_Start1Shot(void); // UNUSED but we know it's extern "C"
void JP_Stop1Shot(void);  // UNUSED but we know it's extern "C"

END_SCOPE_EXTERN_C

static JPortCmd_* Get_Portcmd(JPorthead_* port);
static s32 Portcmd_Main(void* a);

#endif
