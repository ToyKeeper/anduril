# ChangeLog

Items should be sorted roughly in order of most to least important.  Most
items should use one of these formats:

  - Breaking change:
  - Added
  - Fixed
  - Removed
  - Changed
  - Documented
  - &brand-model: Hardware-specific change (NNNN, NNNN, ...)

# 2026-12-11

A couple new lights added, some older lights improved, easier process for
finding the right .hex files, some minor bugs fixed, and an option to light
up only the button (no RGB front aux) during standby.

General:

  - Added "black" as a RGB aux standby color, so people can have only the
    single-color button LEDs on during standby if desired.
    Just hold `Off -> 7H` until the RGB LEDs turn off.

  - Added model number to .hex filenames, to match the version string.
    No more need to look in the MODELS file to get the .hex name.

  - Added ability to compile by model name, like `make 0162`.

  - Fixed manual memory with a timer of zero.  Now reverts to the saved
    brightness level as soon as the light begins turning off, instead of
    waiting until the shut-off animations are finished.

  - Changed blink behavior when hitting the ceiling level: Only blinks on the
    way up now, not on the way down.  (no longer blinks at ceiling when
    ramping down from turbo)

  - Improved how multi-stage DAC ramps and hybrid ramps are calculated, to
    make it easier and less fiddly.  Details in `hw/hank/lume-n1/notes.md`.

New lights:

  - Added &hank-lume-n1 with several varieties for different maximum power
    levels.  The highest buck regulated level is 6A in all cases, but that
    occurs at different parts of the ramp per model, to make room for the
    linear "fusion" part of the ramp:
    - 6A model: 150/150 = 6A
    - 7.5A: 145 = 6A
    - 9A: 140 = 6A
    - 11A: 135 = 6A
    - 16A: 130 = 6A
    - 20A: 125 = 6A
    - 24A: 120 = 6A
    - 32A: 110 = 6A
    In all cases, levels 1 to 50 are the same, for consistent low/med modes.
    Only the part from 51 to 150 changes per model.

  - Added &wurkkos-ts10v3.  This version reduces moon to about 0.1 lm, but
    moon is unstable and flickery because it is below the hardware's intended
    operating range.  Also fixes some things which were broken in the factory
    firmware, like party strobe didn't work at all.  And brings the TS10 v3
    up to date with the latest Anduril features.
    Warning: Make sure you have production hardware before flashing, with the
    pads in "+ - R" order.  Pre-production models need a special adapter to
    change the pin order.

Hardware-specific changes:

  - All Hank lights now default to RGB off while main LEDs are on, except on
    models (K1 + D1/D1K) which never have front aux.  If the user has a RGB
    button, it must be enabled manually in `Batt Check -> 7H -> Option 5 ->
    value 2 or 3`.  Everyone else no longer needs to disable it.

  - Fixed several quirks with aw2016 aux RGB chip.

  - Fixed turbo power levels on &hank-lume-x1 and &hank-lume-x1-c models, to
    make them consistent with loneoceans' original turbo values.

  - Reduced ROM size for attiny85 3-gear ramp tables, so they can fit more
    other features now.  Affects &emisar-d18, &emisar-d18-219,
    &fireflies-rot66, &fireflies-rot66-219, &fireflies-rot66g2,
    &lumintop-fw3a, &lumintop-fw3a-219, &lumintop-fw3a-nofet,
    &mateminco-mf01-mini.  Tested on mf01-mini and rot66g2, since they're the
    easiest to reflash.


  - Added USE_AUTO_TINT_CEILING (off by default).  When enabled, auto tint
    goes from the ramp floor to the ramp ceiling instead of across the whole
    ramp, and holds its tint above the ceiling, so going to turbo doesn't
    change the tint.  It follows whichever ramp is active, and any floor or
    ceiling changes in ramp config.  AUTO_TINT_BOOST optionally adds power
    toward the ceiling.  Supported on &hank-emisar-2ch,
    &hank-noctigon-kr4-2ch, &hank-noctigon-m44, &hank-emisar-d4k-3ch,
    &sofirn-blf-lt1, &sofirn-blf-lt1-t1616, &sofirn-lt1s-pro.
    (0135, 0215, 0143, 0151, 0621, 0622, 0623)

# 2026-10-26

Mostly just new models, and hardware-specific fixes.  Also some internal
build system stuff.  If your models aren't on the list, there is no need to
update.

New lights:

  - Added &hank-lume-x1-32w (0282).  Same as hank-lume-x1, but limited to 70%
    power.

  - Added &hank-lume-x1-c-32w (0284).  Same as hank-lume-x1-c, but limited to
    70% power.

  - Added &fireflies-lume10 (0453).  Includes aw2016 chip for dimmable RGB
    aux, plus powerbank host mode, and single-level DD FET turbo.

  - Added &fireflies-lume1-6af-nofet (0452).  Same as lume1-6af, but without
    the single-level DD FET turbo.  Some models use this, and it can be kind
    of nice even on lights which have the FET installed.

Hardware-specific changes:

  - Added breathing modes to lights with a aw2016 chip (lume-x1-c, lume10).
    Works in standby modes.  Options include "breathing", "fast breathing",
    and for the degenerates out there (you know who you are), there is also
    "heavy breathing".

    These are `Off -> 7C` patterns, so they can be combined with `Off -> 7H`
    colors like red, blue, rainbow, voltage, etc.  Note that "disco
    breathing" is a little glitchy, but harmless.

  - Fixed battery measurement on &lumintop-fw3x-lume1.  It broke when I did
    the voltage rewrite.

  - &hank-lume-x1 and &hank-lume-x1-c have a higher default smooth ramp
    floor, at Hank's request.  Users will need to lower it if they want
    firefly modes.

  - Fixed glitchy party strobe on &fireflies-lume1-6af.

General:

  - Documentation: Clarified what a "0" means in the aux low/high ramp level
    config.

Build / dev tools:

  - Updated Atmel DFP / Microchip DFP versions to the most recent releases
    which actually work.  Tested every release to figure out what's good.

  - Added DFP environment var, to keep things consistent when working with
    multiple worktrees.
    `export ANDURIL_DFP_PATH="$HOME/src/anduril/arch/dfp"`

  - Added explicit erase flag to avrdude commands, to reduce cases of users
    retaining old eeprom after flashing new firmware.


# 2026-09-12

Lots of changes this time... several new models, new features, and more
underlying architectural stuff rewritten.

New lights:

  - Added &hank-lume-x1-c (0283).  Mostly done, but still missing support for
    standby animations ("smooth rainbow" and "breathing").  Work in progress.
    Adds ability to change aux RGB brightness (details below).

  - Added &fireflies-lume-x1-attiny1616 (0461).

  - Added &fireflies-lume-x1-avr32dd20 (0462).

  - Added &fireflies-lume-x1-avr32dd20-32w (0463).

  - Added &fireflies-lume1-6af (0451).  Mostly works, but turbo is weird
    on this model and I can't fix it because it's a hardware problem.
    (ramp is regulated from level 1 to 149, and turbo is 150 only)

General:

  - Added Powerbank Host mode, for a couple lights which have a pin to
    control whether the flashlight receives power (charge the flashlight) or
    sends power (charge the other device).  Use `Batt Check -> 2H` to enable
    host mode.  Powerbank Host mode ends when you leave Batt Check mode.  It
    is recommended that the user also enable Batt Color mode while charging
    another device.

  - Beacon mode uses Smooth Steps, if enabled.  This "Smooth Beacon" is used
    instead of the dedicated "Beacon Tower Mode" some FF lights had.

  - Fixed bugs when user set aux ramp levels to weird values.

Dimmable RGB w/ AW2016 chip:  (lume-x1-c)

  - The new AW2016 chip on Hank's Lume-X1-C is the reason why I've been
    focusing so much on things related to aux RGB lately.  All these changes
    were necessary to support this chip and the features it provides.

  - Added ability to change aux RGB brightness.  There are 4 settings:
    - Standby low brightness
    - Standby high brightness
    - POVD brightness
    - "On" or "Active" brightness: For ramp, strobes, etc.

  - To change standby low or high brightness: Go to "Off" mode, use `7C` to
    reach the standby "low" or "high" mode, then use `8H` to select
    a brightness.  There are 14 steps, with the lowest 5 using PWM.

  - To change POVD brightness: Go to Batt Color mode (`Batt Check -> 1H`),
    then use `8H` to select a brightness.  There are 9 steps.

  - To change "On" / "Active" brightness: Go to a mode which uses this, like
    the main Ramp mode (with an aux channel enabled), or a strobe mode (with
    an aux channel enabled).  Then use `8H` to select brightness.  There are
    9 steps.

Battery / voltage upgrades:

  - Fixed flicker in Smooth POVD, by increasing voltage precision and adding
    a lowpass filter to the animation color.  Instead of ~60 color steps, it
    now has well over 1000.

  - Increased battery voltage precision from 8 bits to 16 bits on most models
    (everything except attiny85).  Before, it was 0.00V to 5.10V in 0.02V
    steps (1/50th of a Volt).  Now it's 0.000V to 10.24V in 0.00015625V steps
    (1/6400th of a Volt).  Had to recalibrate every affected model.

  - Batt Check now displays 0.01V precision instead of 0.02V.

  - Breaking change: Increased precision of user-configurable voltage
    calibration.  Was 0.05V steps before, is 0.01V steps now.
    `Batt Check -> 7H -> Option 1` uses "20" as its neutral value now, for
    +0.00V, and each step above or below that adds or subtracts 0.01V.

  - Made user voltage calibration handle dual fuel better, on avr32dd lights.
    Now adjusts the slope instead of the offset, so adding +0.10V at 3.9V
    only adds about +0.03V at 1.2V.

  - Added "Batt Color" mode.  Use `Batt Check -> 1H` to toggle between colors
    or digits.  This is like Smooth POVD, but runs until you stop it.  It is
    intended to be used while charging, so you can stop charging when it
    turns purple, instead of having to count digits.

  - Changed a lot of internal stuff to make all this work.

Build / dev tools:

  - Updated the Atmel DFP version.  Optional.  Note, however, that if the
    wrong DFP is used, or if the build can't find it, it may break the
    Factory Reset function on some lights.

  - Added guidelines for how model numbers are intended to work, and how to
    assign them.  Please stop choosing model numbers with a 0 in the middle.

  - Build script now shows the full version string of each model.

  - Build script handles improperly-formatted hex digits now, and translates
    them to the required internal format, so loneoceans git commit IDs should
    have digits now instead of just buzzing.

  - DAC ramp calculator handles 8-bit and 10-bit DACs now, and allows
    limiting the maximum power.

Hardware-specific changes:

  - Every new model has a new ramp, so expect some changes in the
    brightness of specific ramp steps.  The Fireflies models in particular
    had all sorts of weird ramps, and I've tried to make them more consistent
    between models, and more similar to the ramps from other brands.

  - Fixed bug where `2C` return-from-turbo didn't work while using a weak
    battery, on lights with weak battery detection.


# 2026-08-12

Just one bugfix in this release.

Hardware-specific changes:

- Fixed bug where auto-lock didn't work quite right when Smooth POVD was
  enabled.  Only affected lights with the brand new Smooth POVD feature:
  &hank-emisar-d3aa, &hank-kr1aa, &hank-lume-x1, and thefreeman drivers.
  It would get stuck when changing from Off mode to Lockout mode, and not
  fully lock until the user pressed a button.  Mostly, this meant that if
  Lockout mode had a blinky aux pattern, and it got locked automatically, it
  wouldn't blink until the user pressed a button once.


# 2026-08-11

Has been a while.  Rewrote a lot of code.  New models, shiny new RGB stuff,
better aux control, new API for aux LEDs, and some bugfixes and tweaks.

General:

- Breaking change: Rewrote the entire aux LED API, then fixed and tested
  nearly every supported model.  Big patch.  Will probably break people's
  custom configs.  Compare your configs to the new `anduril.h` and `hwdef.*`
  files for examples of how to update things.  A visual diff tool would be
  helpful.  Maybe also check commit b7632ccd3bd47a66dcf73fbdca4f76f28d0fcba4
  for extra details.
- Added dimmable RGB aux on models which are capable of doing it.
  - Added "smooth POVD" to display voltage by color with much higher
    resolution.  Roughly 60 steps instead of 6.  This only works while the
    main LEDs are on (RGB button) and during POVD.  In standby mode, it still
    uses 6-level passive aux colors to save power.
  - Added a HSV (hue saturation value) channel mode, but it's mostly for
    testing purposes, to make sure RGB works correctly.
  - Models: &hank-lume-x1, &hank-emisar-d3aa, &hank-kr1aa, and thefreeman
    drivers.
- Added config option for "aux while on".  Batt Check -> 7H -> Option 5:
  - 0: aux LEDs disabled while main LEDs are on
  - 1: single color aux LEDs only
  - 2: RGB aux only
  - 3: both
- Added 2 more standby blinky animations: 2 blinks on low, or 1 blink on low.
  This is for lights like D3AA where "steady low" mode uses too much power,
  so you can reduce standby power by using a low blink instead.  Increases
  standby time about 4X to 10X on some lights.
- Added channel mode flags like "is aux", so real-time RGB button display
  won't override aux channels any more.
- Added docs for POVD (Post-Off Voltage Display).
- Updated flashing scripts and docs since avrdude supports newer MCUs now.

New lights:

- &hank-kr1aa (0162): Added build target for Noctigon KR1AA, since it needs
  a different ramp than D3AA, and it also needs to be more lenient about weak
  battery detection.
- &hank-dm1.12 (0264): Added build target for Noctigon DM1.12.  It's like the
  Noctigon K9.3 build (0261), but tuned better for the DM1.12 host.
- &wurkkos-ts26 (0721): Added build target for Wurkkos TS26 Anduril.

Hardware-specific changes:

- Added dimmable RGB and "Smooth POVD" to models which can do it.
- &hank-emisar-d3aa (0161), &hank-kr1aa (0162): Fixed bug 81: Stepped ramp
  could get stuck when using a weak battery.
- &hank-lume-x1 (0281): Enabled RGB while main LEDs are on, by default.
  User may need to turn this off if they don't have a RGB button.
- &blf-lt1-t1616 (0622): Fixed reversed warm and cool channels.  Fixed
  bumpiness in ramp.  Fixed "v" shaped ramp at low levels.  Set default to
  enable only 1 channel mode.
- Several: Changed flags on some attiny85 builds to make the ROM fit.
- Several: Fixed incorrect e-switch pin assignments in hwdef.  Didn't break
  anything, but it made derivative drivers fail sometimes if those pins were
  used for other things.  (reported by INeedMoreLumens)

The aux and RGB changes help lay the groundwork for supporting some newer
hardware features, like loneoceans' new dimmable RGB aux chip which uses
a separate controller just for aux LEDs.  Those devices are *not* supported
yet, but should be soon.


# 2025-07-07

Merged a few pull requests, minor improvements, nothing big.  Users can now
configure if and when the button LEDs light up during use and during POVD.

General:

- Added config options to make button LED brightness thresholds configurable.
  Battcheck -> 7H -> Options 3+4 now set the aux low/high ramp levels, for the
  brightness of the button while the main LEDs are on, and the brightness of
  Post-Off Voltage Display (POVD) after turning the main LEDs off.
  (may be options 2+3 on lights with no RGB aux, instead of 3+4)
  (new options are only available on lights with more than 8 KiB ROM)
- Lockout mode now only does momentary moon/low on 1st and 2nd presses.
- Documentation updates.
- Fixed broken GitHub CI.

Hardware-specific changes:

- &emisar-d3aa: Reduced moon preflash even more.
  If it still flashes, it probably can't be fixed in software.


# 2025-04-29

Pretty minor release.  Things have been weird lately.

General:

- Removed access to strobe/mood modes in Extended Simple UI, to make it more
  safe and simple by default.

New lights:

- Added &hank-lume-x1 (0281): Covers all of Hank's recent Lume X1-based lights.
- Added &wurkkos-ts10-rgbaux-lowfet (0712): Variant with lower max power,
  created at Wurkkos's request, to stop new batches of low-Vf lights from
  damaging themselves.


# 2024-04-20

General:

- Smooth steps now work in Lockout Mode, if enabled.
- Made eeprom access more reliable, by waiting for power to stabilize before
  reads and writes.
- Increased voltage resolution to 0.02V.  It can, for example, read out 1.20V,
  1.22V, 1.24V, 1.26V, 1.28V, or 1.30V.
- Added weak battery detection, to limit power on alkaline, on empty cells, and
  while powered by a flashing adapter.  Should prevent cell overload and magic
  smoke.  Weak battery mode blinks 3X at boot.  (d3aa only, so far)
- Made dark "blip"s work better on some types of regulators.
- Fixed bug: 3C in Tactical Mode would change the channel when it shouldn't.
- Fixed bug: Aux channels were off/off/high for levels 0/1/2.  Now uses
  off/low/high.
- Misc improvements to the build process.  Can build with Tactical Mode without
  Momentary Mode.  Can build with newer avr-libc.  Version strings calculated
  better now.  Github actions can be run manually.
- Documentation updates.

New lights:

- Added &hank-emisar-2ch-fet-joined, for the lighted-switch variant of the D4S.
  It uses a 2-channel driver with only 1 channel of LEDs.  (0137)
- Added &hank-emisar-d3aa, the first "3rd generation" torch (avr32dd20,
  thefreeman HDR driver).  (0161)
- Added &fireflies-pl47g2-219, a reduced-power version of the PL47G2.

Hardware-specific changes:

- &lumintop-fw3x-lume1: Reduced visible pulsing on low modes.


# 2023-12-03

This release is somewhat higher risk than usual, because so many large things
changed deep in the code.  I did major restructuring and refactoring across the
entire project.  It should work fine, but be on the lookout for any weird
problems.

General:

- Moved from Bzr + Launchpad to **Git + GitHub**, by popular request.
- **Completely reorganized the project** files.  Really, a *massive* amount of
  restructuring.  The flashlight end-user interface is still the same, but
  expect to have to learn the code layout from scratch.  Read the [README.md]
  for info about getting started with the new project layout.
- Added support for AVR DD MCUs like **avr32dd20**.  This is the recommended
  MCU to use in new flashlights.
- Added ability to use turbo in momentary mode.
- Upgraded **battery voltage resolution** from 0.1V steps to **0.025V** steps.
  Battery check has an extra digit which can be 0, 2, 5, or 7 (for example, for
  3.70V, 3.725V, .3.75V, and 3.775V).
- Made Battery Check more consistent, so it's less likely to give different
  values on the 1st and 2nd readout.
- Re-calibrated timing on each MCU type, so a 1-second beacon flasher should be
  closer to 1 actual second now... mostly.  Timing still varies significantly
  from one light to another.
- Fixed default bike flasher brightness on some builds.  It was sometimes way
  too high.
- Fixed RGB aux turning on during momentary mode sometimes.
- Converted documentation to markdown format, and rewrote a lot of it.
- Fixed some build issues with specific compile-time options.
- Changed the format of **version numbers**.  It now uses the most recent
  release tag instead of the build date, and **may have additional numbers at
  the end** to indicate distance from the last official release, and whether
  the repo was clean or dirty.  Today's release is `MODEL-2023-12-03`.  A
  derivative built 52 commits later in a dirty repo would look like
  `MODEL-2023-12-03-52-1`.

New lights:

- Added &thefreeman-avr32dd20-devkit.  It's only used for development purposes,
  but otherwise it's pretty neat.  It'll be the basis for many new lights in
  the future.  (model 1632dd20)

Hardware-specific changes:

- Improved idle efficiency on attiny1616, which was spending entirely too much
  time doing math it didn't actually need.
- &hank-\*-boost: Fixed flicker while holding button at moon level.  Reduced
  ripple on low modes. (0216, 0253, 0273)
- &lumintop-blf-gt: Added smooth steps.  Removed a couple other things to make
  room.  (0321)
- &lumintop-fw3x: Multiple fixes and upgrades...  (0314, 0315)
  - Fixed thermal regulation.  Also fixed the external temperature sensor.
  - Made moon much lower, and made ramp much smoother, by upgrading to DSM.
  - Fixed the aux RGB pinouts because Lumintop got the wiring backward.
  - Added a second build target for people who fixed the wires manually.
  - Added red/blue police color strobe.
  - Made low modes more efficient with underclocking.  Moon should run at least
    4X as long as it did before.
  - Fixed party strobe being blurry.
  - Added documentation for the FW3X's multiple, uh, quirks.
- &sofirn-lt1s-pro: Disabled manual memory, memory timer, and extended simple
  UI by default.  Simple mode is simpler, and the factory settings should be
  more consistent with other lights now.  (0623)


# 2023-10-31

General:

- Finally finished converting all lights to the multi-channel API.
  (but a few are untested due to hardware being unavailable)
- Enabled smooth steps on almost all supported lights, including old ones.
  (in some cases, on old t85 lights, some other things may have been removed
   to make room)
- Made smooth steps work better, and fixed several bugs.
- Added/fixed RGB aux voltage on dual-fuel AA/li-ion drivers.
- Fixed delay timing on all supported MCUs, so 1 "second" is closer to an
  actual second (like in beacon mode or biking mode).
  (especially attiny1616, which was 17% too slow)
- Raised default thermal limit to 50C on attiny1616-based lights, since
  it doesn't need as big an error margin as older MCUs.
- Fixed missing item in globals menu on some lights.
- Misc internal improvements and per-light tweaks.
- Added a ChangeLog.md, to periodically summarize changes in a format which is
  more readable than the raw commit logs.

New lights:

- &thefreeman-boost21-6a: Added.  (1631)
  (very nice HDR boost driver which fits into a FW3A)
- &thefreeman-boost-fwaa: Added.  (1632)
  (very nice AA/li-ion HDR boost driver which fits into a FWAA)

Hardware-specific changes:

- Upgraded several builds to use delta-sigma modulation (DSM), for
  lower lows and smoother ramping with less flicker or ripple:
  - &blf-lt1  (0621)
  - &blf-lt1-t1616  (0622)
  - &emisar-d4k-3ch  (0151)
    (**dramatically** improves resolution and low modes on its 8-bit channel)
  - &noctigon-dm11-boost  (0273)
  - &noctigon-kr4-boost  (0216)
  - &noctigon-k1-boost  (0253)
  - &noctigon-m44  (0143)

- Upgraded some builds to use dynamic PWM, for lower lows and smoother ramping:
  - &blf-q8-t1616,  &sofirn-sp36-t1616  (0613, 0614)
  - &gchart-fet1-t1616  (1618)
  - &noctigon-k1-sbt90  (0252)

- &wurkkos-ts10, &wurkkos-ts10-rgbaux: Fixed too-high default ceiling.  (0713, 0714)


# 2023-10-01

General:

- Updated a bunch of lights to work with the new multi-channel API.
- Added "smooth steps" a.k.a. "soft start", to make on/off and step changes
  smooth.  (enabled by default, can be turned off in Ramp Extras menu)
- User can save a different channel mode for each strobe-group mode.
- Made strobes/blinkies more responsive in Tactical Mode.
- Fixed bug: Tactical Mode clobbers strobe group memory.
- Fixed some minor post-off voltage display bugs.
- Made RGB button brightness update faster in blinky modes.
- Fixed bug: Wrong channel after colored factory reset.
- &attiny1616, &attiny1634: Partially fixed oscillating aux LED voltage 
  colors while off.  Better than before, but can still happen in some cases.
- &attiny1616: Fixed spurious voltage warnings in sleep mode.  (it could 
  sometimes go from Lockout mode to Off mode by itself)
- Lots of internal refactoring.

New lights:

- &emisar-2ch-fet: Added.  (0136)
- &emisar-d4k-3ch: Added.  (0151)
- &noctigon-m44: Added.  (0143)
- &wurkkos-ts10-rgbaux: Added.  (0713)

Hardware-specific changes:

- &ff-e01, &ff-pl47, &ff-pl47g2: Enabled smooth steps instead of SOS mode.
  (0421, 0422, 0423, 0441)
- &emisar-2ch, &noctigon-m44: Added RGB aux channel modes.  (0135, 0143)
- &emisar-2ch-fet, &noctigon-k9.3: New ramps with better-calibrated shape.
  (0136, 0261)
- &emisar-d4v2-nofet: New ramp table.  (0115)
- &emisar-d4sv2-tintramp: Removed / renamed.  (0135, 0136)
- &noctigon-k9.3: Fixed years-old mess.  Merged builds, converted to
  multi-channel, removed old builds, generally got K9.3 working quite a bit
  better.  (0261, 0262, 0263, 0265, 0266, 0267)
- &noctigon-m44: Lower moon, and greatly reduced flicker.  (0143)
- &sofirn-lt1s-pro: Allow configuring the blink channel.  (0623)
- &wurkkos: Raised default temperature limit to 50 C.  (07xx)
- &wurkkos-ts10: Better / smoother ramp.  (0713, 0714)


# 2023-06-29

- Fixed red aux blink on 1st frame of post-off voltage display
- Removed Harry Potter references because its author (J.K. Rowling) spreads 
  hate
- &noctigon-kr4: Fixed thermal regulation (0211, 0212, 0213, 0214, 0215, 0216)


# 2023-05-30

- Breaking change: Changed version check from YYYYMMDDXXXX to XXXX.YYYY-MM-DD, 
  where the punctuation makes a "buzz" instead of number blinks.
- Fixed issue where some lights always thought they were overheating (when 
  cold, or after a factory reset)
- Fixed aux pre-flash
- Fixed a rare corner case where gradual brightness adjustments stopped at 99% 
  power instead of 100% power while going up from level 149/150 to 150/150 on 
  some lights
- Changed "0" digit readout to use the same timing as other short blinks, to 
  help ensure it works on all lights.
- Minor code changes with no runtime impact
- Documented new version check format
- &wurkkos: Added red+blue police strobe (0715, 0716, 0717)
- &noctigon-kr4: Broke thermal regulation (oops) (0211, 0212, 0213, 0214, 
  0215, 0216)
- &noctigon-kr4: Use 7 aux channel modes instead of 3 (0211, 0212, 0213, 0214, 
  0215, 0216)
- &emisar-d4v2: Changed number blinks from aux to main LEDs by default (0113, 
  0114, 0115, 0123)


# 2023-05-17

- &noctigon-dm11-12v: Renamed to noctigon-dm11-boost (0273)
- &noctigon-dm11-boost: Now supported in multi-channel branch (0273)


# 2023-05-02

- Added ability to set channel mode for number readouts (batt check, temp 
  check, version check). Press 3C in batt check mode to change the blink 
  channel.
- Changed post-off voltage display:
  - Display for 4s by default, not 5s
  - Made timing user-configurable in battcheck 7H menu item 2
    (1 click per second the display should last)
  - Use low brightness when torch was at moon level before
  - Skip the voltage display after UI actions which didn't change the mode 
    (like "Off -> 7C" to change aux LED settings)
- Changed RGB button behavior: While torch is on, use low mode below a 
  configured level for real-time voltage color display, instead of always 
  using high mode
- Fixed bug: Channel change could stick when activating a config menu from 
  battcheck (the blink function changed the channel, then the config menu 
  saved it, then the blink function restored it, then the config menu restored 
  it to the value it saved, which was wrong)
- Documented ramp 6C, ramp 4C, ramp 4H, lockout 3H, battcheck 3C, and post-off 
  voltage display config
- &emisar-d4v2: Added the rest of the aux RGB colors as channel modes, and set 
  aux "white" as the mode it uses to blink out numbers (0113, 0114, 0115, 
  0123)
- &wurkkos-ts10: Converted to multi-channel, and gave it a new ramp with 
  better low modes (0714)
- &wurkkos-ts25: Converted to multi-channel, and gave it a smoother ramp 
  (0715)
- &wurkkos: Added Wurkkos FC13 and TS11 (0716, 0717)


# 2023-04-29

- Changed lockout mode:
  - Fixed manual memory timer and tint
  - Added 3H for next channel (to change channels without unlocking, was 
    possible before but needed to be updated for the new channel system)
  - Made 3H+ use mem level instead of lowest moon (this is needed for
    making the channel discernible, and also helps make aux LED controls
    stand out more)
- &emisar, &noctigon: Added Extended Simple UI to Hank's config, so a few more 
  features are allowed in simple mode
- &emisar-d4v2, &noctigon-kr4: Slightly smaller ROM size
- &emisar-d4sv2: Converted to multi-channel, and updated it to use dynamic PWM 
  for a smoother ramp with lower lows (0133, 0134)
- &noctigon-kr4: Converted to multi-channel (0211, 0212, 0213, 0214)
- &noctigon-kr4: Don't blink at top of regulated power (0211, 0213, 0214)


# 2023-04-28

- Added voltage display (by color) on RGB aux LEDs after turning the main LEDs 
  off
- Changed RGB aux: Always preview in high mode while changing color or pattern
- Changed default RGB aux color in lockout mode: Uses blinking voltage, 
  instead of blinking disco (unless model-specific config defines a different 
  default)
- Changed tactical mode default config: only use 2-color strobe if it's on 
  main LEDs, not aux LEDs
- &emisar-d4v2: Smoother ramp (0113, 0114)
- &emisar-d4v2: Added hidden channel modes for RGB aux LEDs (0113, 0114, 0115)


# 2023-04-27

- Changed channel mode menu to preview channels during configuration
- Changed tactical mode default config: use 2-color police strobe if it 
  exists, instead of single-color strobe
- Fixed unnecessary flickering when changing channel modes from/to the same 
  value
- Fixed sleep voltage measurement on attiny1616
- &noctigon-kr4-tintramp: Converted to multi-channel, renamed to 
  noctigon-kr4-2ch (0215)


# 2023-04-25

- Fixed old old bug(s) with voltage measurement while asleep, while also 
  adding other improvements:
  - Fixed oscillating RGB aux colors while asleep in voltage mode, mostly.  
    Some much smaller oscillations are still possible, but the primary issue 
    has been fixed, I think.
  - Fixed old old bug which could cause spurious low-voltage warnings while 
    asleep (previously required a messy code workaround).
  - Reduced avg standby power by ~15uA.
  - Now measures voltage every 1s instead of 8s while asleep.
  - Changed RGB aux behavior: Puts aux LEDs in high mode for 3 seconds after 
    light goes to sleep (much easier to see the voltage this way)
    (this change was obsoleted soon by a better post-off voltage display)
  - Broke sleep voltage measurement on attiny1616 (oops)
- Changed internal details for how gradual ramping works
- &emisar-d4sv2-tintramp: Converted to multi-channel, renamed to emisar-2ch. 
  (0135)
- &sofirn-lt1s-pro: Updated to use today's new code internals (0623)


# 2023-04-19

- Added stepped tint ramping
- Documented new channel modes system
- &sofirn-lt1s-pro: Added white-only auto-tint mode (0623)


# Older: TODO

- Need to import old commit logs as changelog items


<!-- vim: set textwidth=78 shiftwidth=2 -->

