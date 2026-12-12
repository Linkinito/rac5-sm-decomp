/*
 * USA boot SCUS_976.15, func_01EBB4D8 at 0x01EBB4D8, 108 bytes.
 * On a pause request, publishes the thread ID, sleeps, clears the pause flag
 * and sets the ID to -1. It then consumes the interruption flag and returns
 * 0 or 1.
 * Measured 12 December 2026 (sdk991111sq, -O2 -G0, GNU assembler): all 108
 * bytes are exact with sOpControls declared volatile, 17 of 27 words without.
 * Retained, not proposed. The request flags are only ever cleared by the boot
 * program, so a nonzero value needs another writer, and the structure is in
 * the export table. But none of the USA level or FRONTEND modules names it,
 * so that writer has not been identified.
 * Reopen with evidence of the writer, or a maintainer ruling on the access.
 */
typedef struct {
    int interrupted;
    int pause_requested;
    int sleeping_thread;
} OperationControls;

extern volatile OperationControls sOpControls;
extern int GetThreadId(void);
extern int SleepThread(void);

int func_01EBB4D8(void)
{
    if (sOpControls.pause_requested != 0) {
        sOpControls.sleeping_thread = GetThreadId();
        SleepThread();
        sOpControls.pause_requested = 0;
        sOpControls.sleeping_thread = -1;
    }
    if (sOpControls.interrupted != 0) {
        sOpControls.interrupted = 0;
        return 1;
    }
    return 0;
}
