<p align="center">
  <img src="assets/readme/banner.png" alt="FMini-1 by Ruppert" width="100%">
</p>

<p align="center">
  The emulation of the classic Minimoog Model D for the M-Vave FM1 and SMK-37, plus onboard effects, arpeggiator, sequencer and more.
</p>

<p align="center">
  <video src="docs/fmini-ad.mp4" poster="docs/fmini-ad-poster.jpg" controls width="100%"></video>
</p>

<p align="center">
  <a href="docs/fmini-ad.mp4">▶ Watch the video (30 s)</a> · <a href="https://ruppert.github.io/fmini-1/emu/">🎹 Try FMini-1 in your browser</a> · <a href="https://ruppert.github.io/fmini-1/editor/">🎛 Patch editor</a>
</p>

## FMini-1 Plus

This repository is **FMini-1 Plus**, an unofficial edition of [FMini-1](https://github.com/ruppert/fmini-1) by Guilherme Ruppert. It keeps FMini-1's sound and presets unchanged and adds, on the FM-1:

| Feature | Where | What it does |
| --- | --- | --- |
| **USB AUDIO** | GLO → USB AUDIO | Separate levels for **USB SEND** (the sound sent to the computer or iPad; by default it follows MASTER), **USB RETURN** (the sound coming back over USB) and **DIRECT** (the FM-1's own sound in its speaker and headphones). Useful with an effects app on an iPad. |
| **KNOB CC OUT** | GLO → MIDI SETTINGS | The four knobs send MIDI CC 102–105 over USB, on a channel you choose. |
| **KNOB CC MODE** | GLO → MIDI SETTINGS | Each knob is **SMOOTH** (a 0–127 value) or **BUTTON** (one press per click: CC 102–105 turning right, CC 106–109 turning left), for apps that learn buttons, such as [Drone Keys](https://github.com/Marcos-A/drone-keys). |

**Install:** download the package for your device from the [latest release](https://github.com/Marcos-A/fmini-1/releases/latest) and flash it with M-Flasher, as with the official FMini-1. ABOUT shows the version, for example `v2.6.8-plus.1`. To go back, flash an official FMini-1 package. The official Web Installer below installs the official FMini-1, not this edition.

Tested on an FM-1. The three features are FM-1 only: the SMK-37 packages are built from the same code but add nothing you can see, and have not been tested on an SMK-37. Not affiliated with or endorsed by the FMini-1 author or M-VAVE.

## 1. Screenshots

<p align="center">
  <img src="assets/readme/screen-splash.png" alt="Splash screen" width="23%">
  <img src="assets/readme/screen-osc.png" alt="OSC page" width="23%">
  <img src="assets/readme/screen-mix.png" alt="MIX page" width="23%">
  <img src="assets/readme/screen-filter.png" alt="FILTER page" width="23%">
</p>

<p align="center">
  <img src="assets/readme/screen-fx.png" alt="FX page" width="23%">
  <img src="assets/readme/screen-preset.png" alt="Preset pop-up, patch 00" width="23%">
  <img src="assets/readme/screen-arp.png" alt="ARP pop-up" width="23%">
  <img src="assets/readme/screen-seq.png" alt="SEQ pop-up" width="23%">
</p>

## 2. Installation

Official site: <https://ruppert.github.io/fmini-1/> (with Web Installer)

Supports the new FM-1 versions (with the UC25HQ80 flash chip).

## 3. Credits

FMini-1 was made by Guilherme Ruppert. It is inspired and partially based on the [Felucca](https://github.com/hugelton/Felucca) project by Leo Kuroshita (Hügelton Instruments).

**AI disclaimer:** this project was developed with the assistance of [Claude](https://claude.ai), an AI model by Anthropic.

<p align="center"><sub>Based on <a href="https://github.com/hugelton/Felucca">Felucca</a> by Leo Kuroshita · <a href="LICENSE">GPL-3.0-only</a></sub></p>
