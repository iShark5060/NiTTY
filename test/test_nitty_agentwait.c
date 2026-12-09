/*
 * When the SSH agent wait notice should speak, and when seat output
 * should change the window title. Build with NITTY_AGENTWAIT_PURE.
 */

#include <stdio.h>

#include "nitty_agentwait.h"

static int fail(const char *msg)
{
    fprintf(stderr, "FAIL: %s\n", msg);
    return 1;
}

int main(void)
{
    bool showing;
    const char *msg = NITTY_AGENT_WAIT_TEXT;
    size_t n = sizeof(NITTY_AGENT_WAIT_TEXT) - 1;

    if (!nitty_agentwait_should_say(true, 50, 50, true))
        return fail("armed pending timer at its stamp should speak");
    if (nitty_agentwait_should_say(true, 50, 49, true))
        return fail("stale timer should stay quiet");
    if (nitty_agentwait_should_say(false, 50, 50, true))
        return fail("disarmed timer should stay quiet");
    if (nitty_agentwait_should_say(true, 50, 50, false))
        return fail("finished query should stay quiet");

    if (nitty_agentwait_on_output(false, true, msg, n) != NITTY_AGENTWAIT_SHOW)
        return fail("stderr wait line should show");
    if (nitty_agentwait_on_output(false, false, msg, n) != NITTY_AGENTWAIT_KEEP)
        return fail("stdout wait line should not show");
    if (nitty_agentwait_on_output(false, true, msg, n - 1) != NITTY_AGENTWAIT_KEEP)
        return fail("short line should not show");
    if (nitty_agentwait_on_output(false, true, "Waiting for SSH agent!!!\r\n", n)
        != NITTY_AGENTWAIT_KEEP)
        return fail("different line should not show");
    if (nitty_agentwait_on_output(false, true, NULL, n) != NITTY_AGENTWAIT_KEEP)
        return fail("null data should not show");
    if (nitty_agentwait_on_output(true, true, msg, n) != NITTY_AGENTWAIT_SHOW)
        return fail("repeat wait line should stay showing");
    if (nitty_agentwait_on_output(true, false, "x", 1) != NITTY_AGENTWAIT_HIDE)
        return fail("later output should hide");
    if (nitty_agentwait_on_output(true, true, "", 0) != NITTY_AGENTWAIT_KEEP)
        return fail("empty chunk should leave the title alone");

    showing = false;
    if (!nitty_agentwait_note(&showing, true, msg, n) || !showing)
        return fail("note should turn the title on");
    if (!nitty_agentwait_note(&showing, true, msg, n) || !showing)
        return fail("note should refresh a repeat wait line");
    if (nitty_agentwait_note(&showing, true, "", 0))
        return fail("note should ignore an empty chunk");
    if (!nitty_agentwait_note(&showing, false, "ok", 2) || showing)
        return fail("note should turn the title off");
    if (nitty_agentwait_note(&showing, true, "ok", 2))
        return fail("note should ignore ordinary stderr");

    return 0;
}
