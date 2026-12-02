# Overlays

TWEWY contains 48 overlays, each being loaded on demand to provide specified functionality at runtime, as detailed below.

- [00 - Mini108](#overlay-00---mini108)
- [01 - Font](#overlay-01---font)
- [02 - OtosuMenu](#overlay-02---otosu-menu)
- [03](#overlay-03)
- [04 - Shiki](#overlay-04---shiki)
- [05](#overlay-05)
- [06](#overlay-06)
- [07 - Fusion / Last Attacks](#overlay-07---fusion--last-attacks)
- [08 - Tutorial Battles](#overlay-08---tutorial-battles)
- [09 - Noise](#overlay-09---noise)
- [10](#overlay-10)
- [11](#overlay-11)
- [12](#overlay-12)
- [13](#overlay-13)
- [14](#overlay-14)
- [15](#overlay-15)
- [16 - Boss01](#overlay-16---boss01)
- [17 - Boss02 and Boss03](#overlay-17---boss02-and-boss03)
- [18 - Boss00](#overlay-18---boss00)
- [19](#overlay-19)
- [20](#overlay-20)
- [21](#overlay-21)
- [22](#overlay-22)
- [23](#overlay-23)
- [24 - Boss15 and Boss16](#overlay-24---boss15-and-boss16)
- [25 - Continue](#overlay-25---continue)
- [26 - Tutorial](#overlay-26---tutorial)
- [27](#overlay-27)
- [28 - Noise Report](#overlay-28---noise-report)
- [29 - Sound Tests](#overlay-29---sound-tests)
- [30](#overlay-30)
- [31 - Font / PRC](#overlay-31---font--prc)
- [32](#overlay-32)
- [33](#overlay-33)
- [34](#overlay-34)
- [35](#overlay-35)
- [36](#overlay-36)
- [37 - OpenEnd](#overlay-37---openend)
- [38 - Graphics Checks](#overlay-38---graphics-checks)
- [39 - Tin Pin Slammer](#overlay-39---tin-pin-slammer)
- [40 - Wireless Communications](#overlay-40---wireless-communications)
- [41 - StreetPass Test](#overlay-41---streetpass-test)
- [42 - StaffRoll](#overlay-42---staffroll)
- [43 - Menus](#overlay-43---menus)
- [44 - Results Screen](#overlay-44---results-screen)
- [45 - Mingle Mode and Friend List UI](#overlay-45---mingle-mode-and-friend-list-ui)
- [46 - Debug Menu Launcher](#overlay-46---debug-menu-launcher)
- [47 - Empty Overlay](#overlay-47---unknown-empty-overlay)

## Overlay 00 - Mini108

**Files:**
[Mini108](../src/Debug/Abe/Mini108.c)

TODO: Document

## Overlay 01 - Font

**Files:**
[Font](../src/Debug/Fukuda/Font.c)

TODO: Document

## Overlay 02 - Otosu Menu

**Files:**
[OtosuMenu](../src/Otosu/Menu/)

TODO: Document

## Overlay 03

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: main battle system logic

## Overlay 04 - Shiki

**Files:**
[Shiki](../src/Battle/Partner/Shiki/)

TODO: Document

## Overlay 05

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Joshua

## Overlay 06

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Beat

## Overlay 07 - Fusion / Last Attacks

**Files:**
[BtlFusion](../src/Battle/Partner/Last/BtlFusion.c)

Provides the `Tsk_BtlPlayerLast` and `Tsk_BtlAuraLast` combat tasks. `Tsk_BtlPlayerLast` drives the
player's finishing attack (screen-space reprojection plus an actor update callback); `Tsk_BtlAuraLast`
manages a pool of 16 aura sprites used for the attack's visual effects, interpolating and spawning them
from active/free lists.

Status: 22 of 25 functions match byte-for-byte. `func_ov007_020e76dc`, `func_ov007_020e7a8c`, and
`func_ov007_020e7da4` are Nonmatching due to MWCC register-allocation differences. The TU cannot be
marked `complete` until those are resolved.

## Overlay 08 - Tutorial Battles

**Files:**
[BtlTutorial](../src/Battle/Partner/None/BtlTutorial.c)

Provides the `Tsk_BtlPlayerNone` and `Tsk_BtlTutorial` combat tasks. `Tsk_BtlTutorial` loads the tutorial
graphics pack (`Apl_Fur/Grp_Tutorial.bin`), configures sub-engine BG1/BG2 for the tutorial overlay, and
draws a combat sprite; `Tsk_BtlPlayerNone` is the stub partner task used while the tutorial runs. The
active variant is selected from the combat context.

TODO: Document the exact tutorial variants (`data_ov008_020e7a38`).

## Overlay 09 - Noise

**Files:**
[BtlEnm003](../src/Battle/Enemy/BtlEnm/BtlEnm003),
[BtlEnm012](../src/Battle/Enemy/BtlEnm/BtlEnm012),
[BtlEnm019](../src/Battle/Enemy/BtlEnm/BtlEnm019),
[BtlEnm028](../src/Battle/Enemy/BtlEnm/BtlEnm028),
[BtlEnm044](../src/Battle/Enemy/BtlEnm/BtlEnm044),

TODO: Decompile and document

## Overlay 10

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 11

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 12

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 13

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 14

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 15

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Noise

## Overlay 16 - Boss01

**Files:**
[Boss01](../src/Combat/Noise/Boss01.c)

Contains logic for "Boss01". TODO: Determine which boss this is and document its functionality.

## Overlay 17 - Boss02 and Boss03

**Files:**
[Boss02](../src/Battle/Enemy/Boss/Boss02/Boss02.c),
[Boss03](../src/Battle/Enemy/Boss/Boss03/Boss03.c)

TODO: Document

## Overlay 18 - Boss00

**Files:**
[Boss00](../src/Battle/Enemy/Boss/Boss00/)

TODO: Decompile and document

## Overlay 19

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Boss fight

## Overlay 20

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Boss fight

## Overlay 21

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Boss fight

## Overlay 22

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Boss fight

## Overlay 23

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: Boss fight

## Overlay 24 - Boss15 and Boss16

**Files:**
[Boss15](../src/Battle/Enemy/Boss/Boss15),
[Boss16](../src/Battle/Enemy/Boss/Boss16)

TODO: Decompile and document

## Overlay 25 - Continue

**Files:**
[Continue](../src/Debug/Furukawa/Continue.c)

TODO: Document

## Overlay 26 - Tutorial

**Files:**
[Tutorial](../src/Debug/Furukawa/Tutorial.c)

TODO: Document

## Overlay 27

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: battle selection menu for chain battles and encounter selection

## Overlay 28 - Noise Report

**Files:**
[NoiseReport](../src/Debug/Horii/NoiseReport.c)

The Noise Report screen, which displays the Noise enemies and various statistics about them including their item drops and drop chances at various difficulties.

## Overlay 29 - Sound Tests

**Files:**
[SoundTest](../src/Debug/Kitawaki/SoundTest.c)

Accessible through the hidden debugging menu. Contains a display from which all of the game's sound effects and music tracks can be played. Options are provided to adjust various parameters of the audio playback.

## Overlay 30

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

Speculated purpose: field exploration, various debugging menus, brand and region information, etc. Extremely large and varied in functionality.

## Overlay 31 - Font / PRC

**Files:**
[PrcMaster](../src/PrcMaster.c)

TODO: Document

## Overlay 32

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

## Overlay 33

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

## Overlay 34

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

## Overlay 35

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

## Overlay 36 - MsgXls

**Files:**
[MsgXls](../src/Util/MsgXls.c)

TODO: Document

## Overlay 37 - OpenEnd

**Files:**
[OpenEnd](../src/Debug/Bul/OpenEnd.c)

TODO: Document

## Overlay 38 - Graphics Checks

**Files:**
[GrpCheck](../src/Debug/Mori/GrpCheck.c)

Contains a graphics testing module for viewing art assets and their relevant information such as category, filename, color grading, scaling, etc. Accessible through the hidden debugging menu. Option M1 configures the module to display static images such as backgrounds. Option M2 configures the module to display animated sprites.

## Overlay 39 - Tin Pin Slammer

**Files:**
[src/Otosu/Scene](../src/Otosu/Scene/),
[src/Otosu/Stage](../src/Otosu/Stage/),
[src/Otosu/Game](../src/Otosu/Game/)

Contains board and pin setup, gameplay rules, wireless setup, visual effects, and other related functionalities of the Tin Pin Slammer minigame.

## Overlay 40 - Wireless Communications

**Files:** N/A (Not yet decompiled)

TODO: Decompile and document

## Overlay 41 - StreetPass Test

**Files:**
[STSample](../src/Debug/Sugata/STSample.c)

Only accessible from the hidden debugging menu. Appears to have been used for testing StreetPass functionality.

## Overlay 42 - StaffRoll

**Files:**
[StaffRoll](../src/Debug/Suyama/StaffRoll.c)

End credits.

## Overlay 43 - Menus

**Files:**
[TakTest](../src/Debug/Takami/TakTest.c),
[MenuTop](../src/Debug/Takami/MenuTop.c),
[MenuBadge](../src/Debug/Takami/MenuBadge.c),
[MenuScena](../src/Debug/Takami/MenuScena.c),
[MenuEquip](../src/Debug/Takami/MenuEquip.c),
[Shop](../src/Debug/Takami/Shop.c),
[Depart](../src/Debug/Takami/Depart.c),
[Save](../src/Interface/Menu/Save.c),
[NRep](../src/Debug/Takami/NRep.c)

Several menus, such as the main phone menu, pins, equipment, post-game scenario selection, shops, department stores, and the save screen.

MenuTop provides the primary phone screen. The top display provides a map of Shibuya indicating the dominant brands for each region and detailed breakdown of the top 3 and lowest brand of the region the player currently is within. The bottom screen provides buttons to open other menus, a slider for player level, toggles for combat difficulty and partner behavior, and displays for currency and drop rates.

MenuBadge provides a screen for viewing and equipping the player's collected pins.

MenuScena provides a screen for selecting chapters/days to revisit after completing the game.

MenuEquip provides a screen for equipping the player's collected accessories, consuming food, and viewing the player's stats.

Shop provides a screen for purchasing items from shops.

Depart provides a screen for selecting different shops to visit.

Save provides a screen for saving the game.

TakTest appears to be primarily a basic template to test UI rendering but crashes the game immediately upon opening.

NRep appeared to have been intended as a Noise Report screen but appeared to be abandoned, left only displaying the static background of the save screen overlaid with artwork for the first 24 pins.

## Overlay 44 - Results Screen

**Files:**
[Result](../src/Debug/Takami/Result.c)

The results screen displayed at the conclusion of battles. Displays the player's performance in the battle, such as score, time taken, and various other statistics.

## Overlay 45 - Mingle Mode and Friend List UI

**Files:**
[Tusin](../src/Interface/Menu/Tusin.c),
[TusinSet](../src/Interface/Menu/TusinSet.c),
[FriendList](../src/Interface/Menu/FriendList.c)

Elements related to Mingle Mode. Includes the UI for configuring Mingle Mode, the Friends menu, and option to launch the game into Mingle Mode.

## Overlay 46 - Debug Menu Launcher

**Files:** [Launcher](../src//Debug/Launcher.c)

The main screen for accessing the various debugging modules. Displays options organized under icons of their respective developers' initials, such as "H" for Horii and "M" for Mori. Each option then provides sub-options for the various modules, such as "M1" for GrpCheck and "H1" for NoiseReport. Descriptions of each option are provided at the bottom of the screen when highlighted.

## Overlay 47 - Unknown (Empty Overlay)

**Files:** N/A (Not yet decompiled)

This particular overlay contains no code or data except for a compiler-generated contructor reference. Any usage of relevance has not yet been discovered. It is possible this overlay was intended for testing purposes, as a template for other overlays, or was simply accidentally included, but these ideas are purely speculative.