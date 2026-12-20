/* SPDX-License-Identifier: GPL-3.0-only */
/* FM-1: KNOB CC OUT (GLOBAL > MIDI SETTINGS, fmini_app.c), the four knobs K1..K4 as a MIDI controller over USB.
 * OFF (the default) or a channel 1..16. On, each knob keeps a value 0..127 (from 64) that its turns move and sends it
 * as a CC on that channel whenever it changes, whatever the knob does in FMini-1 (it still does it). A slow turn moves
 * 1 a detent, a fast one more (the detents of one frame, squared), so 0..127 is about one turn.
 * K1..K4 send CC 102..105: CCs that FMini-1's MIDI CC list does not use out of the box (as the SMK-37's MIDI OUT,
 * smk_midi_out.c), so a loop back to the FM-1 changes nothing. SELECT, ALGORITHM and PRESETS send nothing: they move
 * through the menus and the presets, and setting KNOB CC OUT itself would send.
 * KNOB CC MODE (fmini_app.c) sets each knob SMOOTH (the value above) or BUTTON: then each detent is one press of a
 * button, 127 and then 0 on one CC, K1..K4 CC 102..105 turning right and CC 106..109 turning left. A press crosses 64
 * up and back, so an app that fires on a CC rising past 64 (a MIDI learn of a button) fires once a detent, wherever
 * the knob was; a fast turn (several detents in a frame) presses as many times.
 * The FM-1 has no MIDI OUT jack: the CCs go over USB only. The main loop queues them (panel.c panel_enc), the audio
 * ISR sends them (seq.c keyboard_block: midi_out_event has one producer, the audio ISR). */
#define FM1_KNOB_CC 1
#define KCC_N 4u                                       /* K1..K4 */
#define KCC_ROLE0 3u                                   /* panel.c EN_K1 (EN_SELECT, EN_ALGO, EN_PRESET come before it) */
#define KCC_CC0 102u                                   /* K1's CC; K2..K4 the next ones */
#define KCC_CCL0 106u                                  /* BUTTON: K1's CC turning left; K2..K4 the next ones */
#define KCC_PRESS_MAX 4                                /* BUTTON: at most this many presses from one frame's turn */
static volatile uint8_t kcc_ch;                        /* 0 OFF, 1..16 the channel (fmini_app.c keeps it with the settings) */
static volatile uint8_t kcc_btn;                       /* bit k: knob k is a BUTTON (KNOB CC MODE; kept with the settings) */
static uint8_t kcc_v[KCC_N] = {64, 64, 64, 64};
#define KCC_Q 32u
static volatile uint32_t kcc_q[KCC_Q];
static volatile uint32_t kcc_w, kcc_r;

static void kcc_turn(uint32_t role, int32_t s)         /* the main loop: encoder role turned s detents (panel_enc) */
{
    uint32_t ch = kcc_ch, w, k = role - KCC_ROLE0;     /* (role < KCC_ROLE0 wraps past KCC_N) */
    int32_t v, d;
    if (!ch || ch > 16u || !s || k >= KCC_N)
        return;
    if ((kcc_btn >> k) & 1u) {                         /* BUTTON: a press (127, 0) a detent, on the CC of the direction */
        uint32_t cc = s > 0 ? KCC_CC0 + k : KCC_CCL0 + k, st = (0xB0u | (ch - 1u)) << 8;
        int32_t n = s < 0 ? -s : s;
        if (n > KCC_PRESS_MAX)
            n = KCC_PRESS_MAX;
        while (n-- > 0) {
            w = kcc_w;
            if (w - kcc_r > KCC_Q - 2u)
                return;                                /* no room for both halves of a press: dropped whole */
            kcc_q[w % KCC_Q] = 0x0Bu | st | cc << 16 | 127u << 24;
            kcc_q[(w + 1u) % KCC_Q] = 0x0Bu | st | cc << 16;
            __asm__ volatile("" ::: "memory");
            kcc_w = w + 2u;
        }
        return;
    }
    d = s * (s < 0 ? -s : s);                          /* 1 a detent; a fast turn (several in a frame) more */
    v = (int32_t)kcc_v[k] + d;
    v = v < 0 ? 0 : v > 127 ? 127 : v;
    if ((uint32_t)v == kcc_v[k])
        return;
    kcc_v[k] = (uint8_t)v;
    w = kcc_w;
    if (w - kcc_r >= KCC_Q)
        return;                                        /* full: dropped (the next turn sends the value again) */
    kcc_q[w % KCC_Q] = 0x0Bu | (0xB0u | (ch - 1u)) << 8 | (KCC_CC0 + k) << 16 | (uint32_t)v << 24;
    __asm__ volatile("" ::: "memory");
    kcc_w = w + 1u;
}

static int kcc_take(uint32_t *pkt)                     /* the audio ISR */
{
    uint32_t r = kcc_r;
    if (r == kcc_w)
        return 0;
    *pkt = kcc_q[r % KCC_Q];
    __asm__ volatile("" ::: "memory");
    kcc_r = r + 1u;
    return 1;
}

static void kcc_block(void)                            /* the audio ISR, once a block: the queued CCs to USB MIDI */
{
    uint32_t pkt;
    while (kcc_take(&pkt))
        midi_out_event(pkt);
}
