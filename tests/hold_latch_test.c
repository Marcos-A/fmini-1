/* SPDX-License-Identifier: GPL-3.0-only
 * HOLD without the arpeggiator (seq.c, the latch; Discussion #44): REPLACE and ADD, for MIDI IN notes and the keys, the
 * MIDI OUT note-offs it holds back, HOLD off / the arpeggiator on letting go, the panics, and the arpeggiator's HOLD ADD. */
#define UI_TEST_NO_MAIN 1
#include "ui_test.c"
volatile uint8_t fm_bend_mode;               /* seq.c's (the firmware's; this test has no seq.c): the PITCH BEND range */
volatile uint8_t fm_vel_sens;                /* seq.c's too: VELOCITY SENS. (2.5.5) */

static void lt_test_reset(void)
{
    ui_power_on();
    memset(midi_ch, 0, sizeof midi_ch); memset(midi_notes, 0, sizeof midi_notes);
    memset(midi_owners, 0, sizeof midi_owners);
    mi_r = mi_w = 0; midi_in_overflow = 0;
    fm1_in.notes = kb_prev = 0; fm1_ms = 0; song.sel = 0;
    memset(song.mch, 0, sizeof song.mch); song.g[G_ROUTE] = 0;
    hold_add = 0;
    trk[0].p[P_VOICE] = V_POLY;                    /* (the chords: every note its voice) */
    events_block(CTL);
}
static void q(uint32_t st, uint32_t d1, uint32_t d2)
{
    midi_enqueue(st >> 4 | st << 8 | d1 << 16 | d2 << 24, 1);
    events_block(CTL);
}
static void on(uint32_t n) { q(0x90, n, 100); }
static void off(uint32_t n) { q(0x80, n, 0); }
static int gate(const track_t *t, uint32_t note)
{
    for (uint32_t i = 0; i < NVOICE; i++) if (t->v[i].active && t->v[i].gate && t->v[i].note == note) return 1;
    return 0;
}
static int held(const track_t *t, uint32_t note)
{
    for (uint32_t i = 0; i < t->nheld; i++) if (t->held[i] == note) return 1;
    return 0;
}

static int replace_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 0;
    on(60); off(60);
    bad += check("HOLD off: a note ends with its key, as before", !gate(t, 60));
    t->p[P_AHOLD] = 1; events_block(CTL);
    on(60); on(64); off(60); off(64);
    bad += check("REPLACE: a chord let go keeps sounding", gate(t, 60) && gate(t, 64));
    on(67);
    bad += check("REPLACE: the next key after all were up lets go of the chord", !gate(t, 60) && !gate(t, 64) && gate(t, 67));
    on(71); off(67); off(71);
    bad += check("REPLACE: notes added while a key is down join the chord", gate(t, 67) && gate(t, 71));
    on(67);
    bad += check("REPLACE: a held note struck again sounds, the rest let go", gate(t, 67) && !gate(t, 71));
    off(67);
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD off lets go of everything held", !gate(t, 67) && !gate(t, 71));
    on(60); t->p[P_AHOLD] = 1; events_block(CTL); t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD on and off while a key is down: the key still holds its note", gate(t, 60));
    off(60);
    bad += check("  and its key-up ends it", !gate(t, 60));
    return bad;
}

static int add_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; hold_add = 1; events_block(CTL);
    on(60); off(60); on(64); off(64);
    bad += check("ADD: each note joins the held ones", gate(t, 60) && gate(t, 64));
    on(60);
    bad += check("ADD: a held note's key again lets go of that note alone", !gate(t, 60) && gate(t, 64));
    off(60);
    bad += check("  its key-up starts nothing and holds nothing", !gate(t, 60) && gate(t, 64));
    on(60); off(60);
    bad += check("  the next press holds it again", gate(t, 60) && gate(t, 64));
    t->p[P_AMODE] = 1; events_block(CTL);
    bad += check("the arpeggiator on lets go of the latch", !gate(t, 60) && !gate(t, 64));
    t->p[P_AMODE] = 0; events_block(CTL);
    on(48); off(48); q(0xB0, 123, 0);
    on(50); off(50);
    bad += check("All Notes Off leaves nothing stale (a new note holds, the old one is gone)", !gate(t, 48) && gate(t, 50));
    q(0xB0, 120, 0);
    on(50);
    bad += check("All Sound Off forgets the latch: the next press of a held note sounds", gate(t, 50));
    off(50);
    return bad;
}

static int pedal_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
    q(0xB0, 64, 127); on(60); off(60); q(0xB0, 64, 0);
    bad += check("MIDI sustain up with HOLD on: the latch keeps the note", gate(t, 60));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("  until HOLD goes off", !gate(t, 60));
    return bad;
}

static int arp_add_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 1; t->p[P_AHOLD] = 1; hold_add = 0; events_block(CTL);
    on(60); off(60); on(64); off(64);
    bad += check("arpeggiator HOLD REPLACE (as before): the next chord replaces", t->nheld == 1 && held(t, 64));
    hold_add = 1;
    on(67); off(67);
    bad += check("arpeggiator HOLD ADD: notes add up", t->nheld == 2 && held(t, 64) && held(t, 67));
    on(64); off(64);
    bad += check("arpeggiator HOLD ADD: a held note again leaves the arpeggio", t->nheld == 1 && held(t, 67));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("arpeggiator HOLD off: the arpeggio stops", t->nheld == 0);
    return bad;
}

/* the keys (key_on / key_off): MIDI OUT's note-offs wait for the latch */
static int keys_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    uint32_t k = 12, n;
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
    fm1_in.notes = 1u << k; events_block(CTL);
    n = kb_chord[k][0];
    bad += check("a key sounds", kb_chn[k] == 1 && gate(t, n));
    fm1_in.notes = 0; events_block(CTL);
    bad += check("its key-up: HOLD keeps it, MIDI OUT's note-off waits", gate(t, n) && lt_get(lt_pend[0], n) && lt_get(lt_out[0], n));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD off: the note ends and MIDI OUT's note-off is no longer owed", !gate(t, n) && !lt_get(lt_out[0], n));
    return bad;
}

int main(void)
{
    int bad = replace_test() + add_test() + pedal_test() + arp_add_test() + keys_test();
    printf("%s\n", bad ? "HOLD LATCH TEST FAILED" : "HOLD latch tests passed");
    return bad != 0;
}
