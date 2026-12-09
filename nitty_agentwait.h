/*
 * NiTTY: notice when an SSH agent query is still unanswered.
 *
 * Bitwarden and similar agents block until the user unlocks a vault
 * or approves a key. The tray icon is easy to miss, and a silent wait
 * looks like a dead connection. After half a second the terminal
 * prints NITTY_AGENT_WAIT_TEXT. A fast agent never does.
 *
 * The bytes are shared with the Windows window title. windows/window.c
 * calls nitty_agentwait_note on seat output and, while that is showing,
 * paints NITTY_AGENT_WAIT_CAPTION instead of the session title.
 *
 * The output helpers are pure so a tiny test can call them without
 * linking PuTTY. Build that test with NITTY_AGENTWAIT_PURE.
 */

#ifndef NITTY_AGENTWAIT_H
#define NITTY_AGENTWAIT_H

#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#define NITTY_AGENT_WAIT_LOG "Waiting for SSH agent"
#define NITTY_AGENT_WAIT_TEXT "Waiting for SSH agent...\r\n"
#define NITTY_AGENT_WAIT_CAPTION L"Waiting for SSH agent"

typedef enum {
    NITTY_AGENTWAIT_KEEP = 0,
    NITTY_AGENTWAIT_SHOW,
    NITTY_AGENTWAIT_HIDE
} NittyAgentWaitEvent;

static inline bool nitty_agentwait_should_say(
    bool armed, unsigned long at, unsigned long now, bool pending)
{
    return armed && pending && now == at;
}

/* is_stderr is the seat stream. stdout never turns the notice on. */
static inline NittyAgentWaitEvent nitty_agentwait_on_output(
    bool showing, bool is_stderr, const void *data, size_t len)
{
    if (is_stderr && data &&
        len == sizeof(NITTY_AGENT_WAIT_TEXT) - 1 &&
        memcmp(data, NITTY_AGENT_WAIT_TEXT, len) == 0)
        return NITTY_AGENTWAIT_SHOW;
    if (showing && len > 0)
        return NITTY_AGENTWAIT_HIDE;
    return NITTY_AGENTWAIT_KEEP;
}

/* Updates *showing. True when the caller should refresh the window title. */
static inline bool nitty_agentwait_note(
    bool *showing, bool is_stderr, const void *data, size_t len)
{
    NittyAgentWaitEvent ev;

    ev = nitty_agentwait_on_output(*showing, is_stderr, data, len);
    if (ev == NITTY_AGENTWAIT_KEEP)
        return false;
    *showing = (ev == NITTY_AGENTWAIT_SHOW);
    return true;
}

#ifndef NITTY_AGENTWAIT_PURE

#include "putty.h"

typedef struct NittyAgentWait {
    bool armed;
    bool pending;
    unsigned long at;
    PacketProtocolLayer *ppl;
} NittyAgentWait;

void nitty_agentwait_arm(NittyAgentWait *w, PacketProtocolLayer *ppl);
void nitty_agentwait_disarm(NittyAgentWait *w);
void nitty_agentwait_cleanup(NittyAgentWait *w);

#endif /* NITTY_AGENTWAIT_PURE */

#endif /* NITTY_AGENTWAIT_H */
