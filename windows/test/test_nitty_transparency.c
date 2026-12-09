/*
 * Preset ids and the percent/alpha mapping for the transparency menu.
 */

#include <stdio.h>

#include "nitty_transparency.h"

static int fail(const char *msg)
{
    fprintf(stderr, "FAIL: %s\n", msg);
    return 1;
}

int main(void)
{
    size_t i;

    if (nitty_transparency_preset_count() != 7)
        return fail("preset count");

    for (i = 0; i < nitty_transparency_preset_count(); i++) {
        unsigned id = nitty_transparency_presets[i].id;
        int pct = nitty_transparency_presets[i].pct;
        int alpha;

        if (nitty_transparency_menu_pct(id) != pct)
            return fail("id did not map to its percent");
        if (nitty_transparency_menu_pct(id | 0x3ull) != pct)
            return fail("low bits should be ignored");
        if ((id & 0xF) != 0)
            return fail("preset id uses the low 4 bits");
        alpha = nitty_transparency_pct_to_alpha(pct);
        if (nitty_alpha_to_transparency_pct(alpha) != pct)
            return fail("percent did not round-trip through alpha");
    }

    if (nitty_transparency_menu_pct(0x0200) != -1)
        return fail("special separator was treated as a preset");
    if (nitty_transparency_menu_pct(0x01B0ull + 0x10000ull) != -1)
        return fail("high bits were ignored");
    if (nitty_transparency_pct_to_alpha(0) != 0)
        return fail("0% should turn layering off");
    if (nitty_transparency_pct_to_alpha(-4) != 0)
        return fail("negative percent should turn layering off");
    if (nitty_transparency_pct_to_alpha(100) != 1)
        return fail("100% should be alpha 1");
    if (nitty_alpha_to_transparency_pct(1) != 100)
        return fail("alpha 1 should read back as 100%");
    if (nitty_alpha_to_transparency_pct(255) != 0)
        return fail("alpha 255 should read back as off");

    return 0;
}
