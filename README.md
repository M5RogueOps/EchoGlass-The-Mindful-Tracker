```markdown
# 🍺 EchoGlass: The Mindful Tracker

```cpp
/* =========================================================================
 * _ 
 * _[_]_      ______      _             _____ _                 
 * | |      |  ____|    | |           / ____| |                
 * | |      | |__   ___ | |__   ___  | |  __| | __ _ ___ ___   
 * | |      |  __| / __|| '_ \ / _ \ | | |_ | |/ _` / __/ __|  
 * _|_|_     | |___| (__ | | | | (_) || |__| | | (_| \__ \__ \  
 * |:::::|    |______\___||_| |_|\___/  \_____|_|\__,_|___/___/  
 * |:::::|                                                     
 * |:::::|            ~ The Mindful Tracker ~
 * |_____|    
 * * Target Hardware : M5Stick S3
 * Project Purpose : A personal harm-reduction tool designed to track 
 * intake and encourage self-reflection.
 * * Developed by    : M5RogueOps
 * Website         : [https://www.ethicalhackersden.org/](https://www.ethicalhackersden.org/)
 * * Features:
 * - Persistent Session & Lifetime Tracking
 * - Emptying Glass Animation with Froth
 * - Randomized Supportive Messaging
 * - Audio Reflection ("Sobering Truth") Loop
 * ========================================================================= */

```

---

## 📖 About the Project

Transform your M5Stick S3 into a personal harm-reduction tool designed to encourage self-reflection and moderation. EchoGlass tracks your session and lifetime drinks, featuring a dynamic, emptying beer glass animation complete with a frothy white head that visually represents your intake. But tracking the numbers isn't enough; this device actively tries to break the cycle of overconsumption.

Take control, reflect, and build better habits—one press at a time.

---

## ✨ Core Features

* 💾 **Lifetime & Session Tracking:** Automatically saves your lifetime stats to the flash memory so your progress is never lost.


* 🍻 **Dynamic Animation:** The screen displays a graphical representation of a beer in portrait mode. When a drink is logged, a loop drops the fill value from 100 to 0 in increments of 10, creating an emptying animation. A 15-pixel high white "head" of froth rides the liquid all the way down to the bottom of the glass.


* 🔊 **Audio Feedback:** Alongside the visual animation, the speaker plays a rapid, descending pitch that drops as the glass empties.


* 💙 **Randomized Support:** Delivers randomized, caring messages to remind you to slow down, pace yourself, and remember that you are loved. The firmware randomly selects from a massive pool of 100 different caring messages.


* 🎙️ **Audio Reflection ("Sobering Truth"):** Features a tool that records exactly 5 seconds of raw audio using the ESP32-S3's PSRAM. Play it back later at maximum volume as a powerful catalyst for self-reflection.



---

## ⚙️ Hardware Specifications

This firmware is built specifically for the **M5Stick S3**. It utilizes the following internal components:

* 🧠 **Core MCU:** ESP32-S3-PICO-1-N8R8.


* 📺 **Display:** 1.14" IPS LCD.


* 🎤 **Microphone:** Built-in MSM381A3729H9CP MEMS microphone.


* 🔈 **Audio Subsystem:** ES8311 audio codec (DAC/ADC) paired with an AW8737 amplifier driving an 8Ω 1W speaker.



---

## 💻 Software Prerequisites

To flash this code to your device, you will need:

1. The **Arduino IDE**.


2. The **ESP32 board definitions** installed (Select the *M5StickCPlus2* or your equivalent S3 variant as your board).


3. The **M5Unified library** (Go to `Sketch` > `Include Library` > `Manage Libraries` and install `M5Unified`).



---

## 🕹️ How to Use

* 🔘 **Button A (Main Button):** Logs a drink. It adds a beer to your session and lifetime totals, triggers the emptying animation loop, plays the descending tone, and holds supportive messages on screen for 4 seconds.


* 🔴 **Button B (Side Button - Press 1):** The screen turns red. It initializes the microphone and records exactly 5 seconds of audio directly to RAM.


* 🔵 **Button B (Side Button - Press 2):** The screen turns blue, and the audio amplifier plays that exact recording back to you through the speaker. It then resets, meaning the next press will record a fresh clip.



---

**Developed by:** M5RogueOps 

**Website:** [https://www.ethicalhackersden.org/](https://www.ethicalhackersden.org/) 

```

```
