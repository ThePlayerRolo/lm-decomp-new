#include "jaudio/cmdstack.h"
#include "Dolphin/os.h"
#include "jaudio/playercall.h"

JPorthead_ cmd_once;
JPorthead_ cmd_stay;

/**
 * @TODO: Documentation
 */
void Add_PortcmdOnce(JPortCmd_* cmd)
{
	Add_Portcmd(&cmd_once, cmd);
}

/**
 * @TODO: Documentation
 * @note UNUSED Size: 000028
 */
void Add_PortcmdStay(void)
{
	// UNUSED FUNCTION
}

/**
 * @TODO: Documentation
 */
BOOL Set_Portcmd(JPortCmd_* cmd, JPortCallback callback, JPortArgs_* args)
{
	cmd->callback = callback;
	cmd->args = args;
	cmd->queue = nullptr;
	return TRUE;
}

/**
 * @TODO: Documentation
 */
BOOL Add_Portcmd(JPorthead_* port, JPortCmd_* cmd)
{
	BOOL interrupt = OSDisableInterrupts();

	if (cmd->queue != NULL) {
		OSRestoreInterrupts(interrupt);
		return FALSE;
	}

	if (port->last != NULL) {
		port->last->next = cmd;
	} else {
		port->first = cmd;
	}

	port->last = cmd;
	cmd->next     = 0;
	cmd->queue     = port;
	OSRestoreInterrupts(interrupt);
	return TRUE;
}

/**
 * @TODO: Documentation
 */
static JPortCmd_* Get_Portcmd(JPorthead_* port)
{
	JPortCmd_* cmd = port->first;
	if (cmd != NULL) {
		port->first = port->first->next;
		if (port->first == NULL) {
			port->last = 0;
		}
		cmd->queue = 0;
	} else {
		cmd = 0;
	}

	return cmd;
}

/**
 * @TODO: Documentation
 * @note UNUSED Size: 000080
 */
void Cancel_Portcmd(void)
{
	// UNUSED FUNCTION
}

/**
 * @TODO: Documentation
 * @note UNUSED Size: 000028
 */
void Cancel_PortcmdStay(void)
{
	// UNUSED FUNCTION
}

/**
 * @TODO: Documentation
 */
int Jac_Portcmd_Proc_Once(JPorthead_* port)
{
	JPortCmd_* cmd;

	while (TRUE) {
		cmd = Get_Portcmd(port);
		if (cmd == NULL) {
			break;
		}

		cmd->callback(cmd->args);
	}
	return 0;
}

/**
 * @TODO: Documentation
 */
int Jac_Portcmd_Proc_Stay(JPorthead_* port)
{
	JPortCmd_* cmd = port->first;
	while (1) {
		if (cmd == NULL) {
			break;
		}
		cmd->callback(cmd->args);

		cmd = cmd->next;
	}
	return 0;
}

/**
 * @TODO: Documentation
 */
static s32 Portcmd_Main(void* a)
{
	Jac_Portcmd_Proc_Once(&cmd_once);
	Jac_Portcmd_Proc_Stay(&cmd_stay);
	return 0;
}

/**
 * @TODO: Documentation
 */
void Jac_Porthead_Init(JPorthead_* port)
{
	port->first = 0;
	port->last = 0;
}

/**
 * @TODO: Documentation
 */
void Jac_Portcmd_Init(void)
{
	Jac_Porthead_Init(&cmd_once);
	Jac_Porthead_Init(&cmd_stay);
	Jac_RegisterPlayerCallback(Portcmd_Main, 0);
}
