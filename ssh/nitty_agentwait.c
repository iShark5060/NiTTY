/*
 * NiTTY: tell the user when an SSH agent query is still waiting.
 *
 * userauth arms this after agent_query stays pending, and disarms it
 * when the reply arrives. The timer context is the NittyAgentWait
 * itself, so freeing userauth does not expire any other timer.
 */

#include "putty.h"
#include "ssh.h"
#include "ppl.h"
#include "nitty_agentwait.h"

static void nitty_agentwait_timer(void *vctx, unsigned long now)
{
    NittyAgentWait *w = (NittyAgentWait *)vctx;
    PacketProtocolLayer *ppl;

    if (!nitty_agentwait_should_say(w->armed, w->at, now, w->pending))
        return;
    w->armed = false;

    ppl = w->ppl;
    logevent_and_free(ppl->logctx, dupstr(NITTY_AGENT_WAIT_LOG));
    ssh_ppl_user_output_string_and_free(ppl, dupstr(NITTY_AGENT_WAIT_TEXT));
}

void nitty_agentwait_arm(NittyAgentWait *w, PacketProtocolLayer *ppl)
{
    w->ppl = ppl;
    w->pending = true;
    w->armed = true;
    w->at = schedule_timer(TICKSPERSEC / 2, nitty_agentwait_timer, w);
}

void nitty_agentwait_disarm(NittyAgentWait *w)
{
    w->armed = false;
    w->pending = false;
}

void nitty_agentwait_cleanup(NittyAgentWait *w)
{
    w->armed = false;
    w->pending = false;
    expire_timer_context(w);
}
