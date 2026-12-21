# FMini-1 Plus: how to use the new features

This guide explains, step by step, how to set up and use what FMini-1 Plus adds to the official FMini-1.
For everything else (the pages, the presets, the sequencer), see the [FM-1 manual](https://ruppert.github.io/fmini-1/manual/fm1/).

**Contents**

1. [Before you start](#1-before-you-start)
2. [HOLD: drones without the arpeggiator](#2-hold-drones-without-the-arpeggiator)
3. [USB AUDIO: use an iPad or computer as an effects unit](#3-usb-audio-use-an-ipad-or-computer-as-an-effects-unit)
4. [KNOB CC OUT: the knobs as a MIDI controller](#4-knob-cc-out-the-knobs-as-a-midi-controller)
5. [KNOB CC MODE: a knob as two buttons](#5-knob-cc-mode-a-knob-as-two-buttons)

---

## 1. Before you start

**Install FMini-1 Plus.** Download the `.fwsc` file for your device from the
[latest release](https://github.com/Marcos-A/fmini-1/releases/latest) and flash it with M-Flasher, as you would the official
FMini-1. To check, press **GLO** and choose **ABOUT**: the version ends in `-plus`, for example `v2.6.8-plus.3`.

**Moving around the menus.** All the settings in this guide are in pop-ups that work the same way:

| To... | Do this |
| --- | --- |
| Pick a line | Turn **SELECT** |
| Change the value, or open a line marked `>` | Turn **ALGORITHM** |
| Go back one level | Press **GLO** |
| Close the pop-up | Press **HOME** |

Settings are saved when you close the pop-up, and are still there after you switch the FM-1 off.

**Which device?** HOLD works on the FM-1 and the SMK-37. USB AUDIO, KNOB CC OUT and KNOB CC MODE are on the FM-1 only.

---

## 2. HOLD: drones without the arpeggiator

HOLD keeps notes sounding after you let go of the keys. Use it to play a drone and keep your hands free, for example to
turn the knobs over it.

### Start a drone

1. Make sure the arpeggiator is **off**: the **ARP** button is dark. If it is lit, tap **ARP** once (the ARP pop-up
   opens), tap **ARP** again (the arpeggiator turns off), then press **HOME**.
2. **Press and hold ARP** for about half a second. The screen shows `HOLD REPLACE` or `HOLD ADD` for a moment, and the
   ARP button starts **blinking**. HOLD is on.
3. Play a note or a chord, then let go. It keeps sounding.

### Stop the drone

**Press and hold ARP** again. The screen shows `HOLD OFF`, the button stops blinking, and every held note ends.

### REPLACE or ADD?

HOLD has two ways of handling new notes:

- **REPLACE** (the default) is for changing chords. While notes are held, let go of all keys and play a new chord:
  it replaces the old one. Notes you add while still holding a key join the chord.
- **ADD** is for building a drone note by note. Every new note joins the ones already held. To take one note out,
  play it again: only that note stops.

To choose:

1. Tap **ARP** to open the ARP pop-up (this turns the arpeggiator on; step 4 turns it off again).
2. Turn **SELECT** to the **HOLD** line.
3. Turn **ALGORITHM**: the line steps through **OFF**, **REPLACE** and **ADD**. Leave it on the one you want.
4. Tap **ARP** to turn the arpeggiator off, then press **HOME**.

Your choice is remembered, also after a restart, and also applies to the arpeggiator's own HOLD.

### Good to know

- **Chords need a POLY preset.** Like the original Minimoog, many presets are **MONO**: they play one note at a time, so
  a held chord sounds as a single note. To hold chords, press **EDIT** twice to open PRESET SETTINGS and set **MODE** to
  **POLY**. Save the preset to keep it that way.
- **Don't tap ARP while a drone is playing.** A tap turns the arpeggiator on, and that ends the drone (the held notes
  become the arpeggiator's job). To leave a pop-up, use **HOME**.
- **Loading another preset ends the drone**, because each preset starts with HOLD off.
- **Notes from MIDI IN are held too**, for example from a keyboard or an app connected by USB.
- **MIDI OUT waits as well:** if the FM-1 plays a synth on your iPad or computer, that synth keeps the notes too, and
  stops them when HOLD stops them.
- **With the arpeggiator on**, HOLD keeps the arpeggio running after you let go, as before. REPLACE and ADD work the
  same way there.

---

## 3. USB AUDIO: use an iPad or computer as an effects unit

Over its USB cable the FM-1 can send its sound to an iPad or computer, and play back what comes back from it. With an
effects app in between, the FM-1 plays through those effects, in its own speaker and headphones.

### What you need

- A USB cable from the FM-1 to the iPad or computer (on an iPad, an adapter if needed).
- An app that takes audio in and sends it out again: on an iPad, for example, **AUM** with an effect loaded.

### Set it up (iPad with AUM)

1. Connect the FM-1 to the iPad by USB.
2. In AUM, add an **audio input** channel and choose the **FM-1** as its source.
3. Add the effect you want to that channel.
4. Set the channel's **output** (or AUM's main output) to the **FM-1**.
5. Play the FM-1. You hear its sound with the effect.

**Nothing comes back?** iPadOS sometimes sends the iPad's audio to its own speaker instead. Check that AUM's output is the
FM-1 (in AUM, and in the iPad's Control Center audio output). This is the most common cause.

### Set the levels on the FM-1

Press **GLO**, choose **USB AUDIO**. There are three lines, in steps of 5%:

| Line | What it sets | Default |
| --- | --- | --- |
| **USB SEND** | How loud the FM-1's sound goes to the iPad or computer. **MASTER** follows the MASTER knob; a fixed level (OFF to 100%) ignores the knob. | MASTER |
| **USB RETURN** | How loud the sound coming back is played. | 100% |
| **DIRECT** | How loud the FM-1's own, dry sound is in the speaker and headphones. | 100% |

**Typical settings:**

- **Hear only the effect** (the effect app mixes dry and wet itself): set **DIRECT** to **OFF**.
- **Dry sound plus the effect:** keep **DIRECT** at 100% and turn **USB RETURN** down to taste.
- **Record into the computer at a steady level:** set **USB SEND** to a fixed level, such as 80%. The MASTER knob then
  only changes what you hear, not what is recorded.

---

## 4. KNOB CC OUT: the knobs as a MIDI controller

The four knobs (K1 to K4) can also send MIDI CC messages over USB, so they can control an app or a DAW. They still do
their normal job on the FM-1 at the same time.

### Turn it on

1. Press **GLO**, choose **MIDI SETTINGS**, then turn **SELECT** to **KNOB CC OUT**.
2. Turn **ALGORITHM** to pick a MIDI channel (**CH 1** to **CH 16**). **OFF** turns it off.

The knobs now send:

| Knob | CC |
| --- | --- |
| K1 | 102 |
| K2 | 103 |
| K3 | 104 |
| K4 | 105 |

Each value goes from 0 to 127 and starts at 64. SELECT, ALGORITHM and PRESETS send nothing.

### Connect it to an app

1. In the app, start **MIDI learn** for the control you want (each app has its own way: look for "MIDI learn" or
   "MIDI mapping" in its help).
2. Turn the knob on the FM-1. The app links the control to that knob.
3. Make sure the app listens on the channel you chose in step 2 above.

---

## 5. KNOB CC MODE: a knob as two buttons

Some apps want **buttons**, not knobs: start, stop, next, previous. KNOB CC MODE turns a knob into two buttons, one for
each direction. Turn KNOB CC OUT on first (section 4).

### Set a knob to BUTTON

1. Press **GLO**, choose **MIDI SETTINGS**, then turn **SELECT** to **KNOB CC MODE** and turn **ALGORITHM** to open it.
2. Turn **SELECT** to the knob (**KNOB 1** to **KNOB 4**).
3. Turn **ALGORITHM** right for **BUTTON**, left for **SMOOTH**.

In **BUTTON**, each click of the knob is one button press (the CC goes to 127, then back to 0):

| Knob | Turning right | Turning left |
| --- | --- | --- |
| K1 | CC 102 | CC 106 |
| K2 | CC 103 | CC 107 |
| K3 | CC 104 | CC 108 |
| K4 | CC 105 | CC 109 |

### Connect it to an app

1. In the app, start **MIDI learn** for the first button.
2. Give the knob **one click** in one direction.
3. Start MIDI learn for the second button and give the knob one click the **other** way.

Turning fast gives several presses, at most four at a time. For an example built for this, see
[Drone Keys](https://github.com/Marcos-A/drone-keys), a Mozaic script for drones on the iPad.

**A button works once, then stops?** That knob is probably still on **SMOOTH**: it only crosses the middle once. Set it
to **BUTTON**.

---

FMini-1 Plus is an unofficial edition of [FMini-1](https://github.com/ruppert/fmini-1) by Guilherme Ruppert, not
affiliated with or endorsed by the FMini-1 author or M-VAVE.
