/*
 * Transparency preset menu ids and the percent/alpha mapping.
 *
 * Pure, so a test can call it without linking PuTTY. The menu that
 * uses these ids is built in nitty_winfeat.c.
 *
 * Ids keep the low 4 bits clear. WM_SYSCOMMAND uses those bits, and
 * the window proc masks them off before comparing. 0x0200 is PuTTY's
 * special-command separator, so 50% is 0x0210.
 */

#ifndef NITTY_TRANSPARENCY_H
#define NITTY_TRANSPARENCY_H

#include <stddef.h>

struct NittyTransparencyPreset {
    unsigned id;
    int pct;
    const char *label;
};

static const struct NittyTransparencyPreset nitty_transparency_presets[] = {
    { 0x01B0, 0, "0% (opaque)" },
    { 0x01C0, 5, "5%" },
    { 0x01D0, 10, "10%" },
    { 0x01E0, 15, "15%" },
    { 0x01F0, 25, "25%" },
    { 0x0210, 50, "50%" },
    { 0x0220, 75, "75%" },
};

static inline size_t nitty_transparency_preset_count(void)
{
    return sizeof nitty_transparency_presets /
        sizeof nitty_transparency_presets[0];
}

/* -1 when cmd is not a preset. Low 4 bits are ignored. */
static inline int nitty_transparency_menu_pct(unsigned long long cmd)
{
    unsigned long long id = cmd & ~0xFull;
    size_t i;

    for (i = 0; i < nitty_transparency_preset_count(); i++) {
        if (nitty_transparency_presets[i].id == id)
            return nitty_transparency_presets[i].pct;
    }
    return -1;
}

/* 0 = layered off. 1-255 = LWA alpha. 100% transparent is alpha 1. */
static inline int nitty_transparency_pct_to_alpha(int transparency_pct)
{
    if (transparency_pct <= 0)
        return 0;
    if (transparency_pct >= 100)
        return 1;
    return (255 * (100 - transparency_pct) + 50) / 100;
}

static inline int nitty_alpha_to_transparency_pct(int alpha)
{
    int t;

    if (alpha <= 0)
        return 0;
    if (alpha >= 255)
        return 0;
    t = ((255 - alpha) * 100 + 127) / 255;
    if (t < 1)
        t = 1;
    if (t > 100)
        t = 100;
    return t;
}

#endif
