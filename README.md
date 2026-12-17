# Anduril Flashlight Firmware + FSM Flashlight UI Toolkit

Anduril is a user interface for flashlights.  It is written with FSM, a UI
toolkit for flashlights.

What is FSM?  The "SM" means "Spaghetti Monster", and the "F" can be any F word
you like, such as "Flashlight" or whatever suits your mood.  FSM also means
"Finite State Machine", which is the type of abstraction used for defining user
interfaces.  It is like a flowchart turned into executable code.


## Using Anduril

Anduril has many features, but the only things a person *really* needs to know
to use it are:

  - Click for on/off
  - Hold to change brightness

For more in-depth use, read its [user manual](docs/anduril-manual.md)
for full details.

If you want to know what changed recently, check the [ChangeLog](ChangeLog.md).

For info about hardware-specific features, like what the channel modes are on
multi-channel lights, browse into the [hw/](hw/) directories to find the
hardware model and any hardware-specific documentation.


## Flashing Firmware

Get the latest updates by flashing new firmware!

A few things are needed to flash firmware:

  - A firmware ".hex" file.  Here's
    [how to find the right .hex file](docs/which-hex-file.md).
    The model number is also included in the filename.

  - A flashing adapter.  The type of adapter depends on which MCU chip your
    light uses.  It may be an UPDI 3-pin adapter (attiny1616 and newer) or an
    AVR ISP 6-pin adapter (attiny85, attiny1634).

    **UPDI** typically uses a "pogo pin" adapter, with spring-loaded pins to
    hold against copper pads on the driver circuit.

    **AVR ISP** typically has two parts -- a USB device (like a USBASP), and a
    physical adapter (like a pogo pin adapter or SOIC8 clip).  SOIC8 is the
    least convenient, and is mostly only used on old models with attiny85
    chips.

  - A firmware flashing program.  A few compatible programs include
    `avrdude`, `pymcuprog`, and `ZFlasher`.

  - A computer or phone.  Almost any modern computer or phone should be able to
    do it, as long as you can plug the adapter in and run a flashing program.

One particularly useful guide is at https://anduril.click/ .

More info about installing flashing programs is below, in
[Flashing Programs](#flashing-programs).

### Quick Start: Compiling and Flashing from a Debian Linux PC

The steps here should be similar for a Linux container in Windows, using WSL.

First, set up the tools you'll need for flashing, and get the source code:

```sh
~/src/> sudo apt install avrdude git wget unzip bash
...

~/src/> git clone https://github.com/ToyKeeper/anduril
Cloning into 'anduril'...

~/src/> cd anduril
```

If you want to compile new .hex files, you'll need extra steps:

```sh
~/src/anduril/> sudo apt install gcc-avr avr-libc binutils-avr make
...

~/src/anduril/> make dfp
...
```

Now the initial setup is complete.

Next, try Version Check mode on a flashlight to get the model number.  Write
down the numbers it blinks out.  You'll need this to figure out which model
to compile, or which .hex file to flash.  It should look something like
`0284.2026-12-11`, which is a model number and a release date.

Then "make" that model number if you want to build your own .hex file:

```sh
~/src/anduril/> make 0284
===== anduril 0284.2026-12-11 : hank-lume-x1-c-32w =====
  Device: avr32dd20
  Program:   15232 bytes (46.5% Full)
  Data:        258 bytes (6.3% Full)
  # 47fa738746becbb8bea8841a4867ecc2
  > hex/anduril.m0284.hank-lume-x1-c-32w.hex
===== 1 builds succeeded, 0 failed =====
```

Note the "Device: avr32dd20" part.  That device name determines which flashing
script to use.  You can also find this info in the `MODELS` file.

Finally, plug in the flashing tool and hold the pogo pins against the flashing
pads and run something like this:

```sh
~/src/anduril/> ./bin/flash-avr32dd20.sh hex/anduril.m0284.hank-lume-x1-c-32w.hex
Flashing avr32dd20 MCU on port /dev/ttyUSB2: ...
```

It helps to get the command ready first, then hold the adapter in place, so
you only need to press "Enter".  It may also help to use reading glasses or
a magnifying glass, since the pins and pads are small.

If you're using an official release instead of compiling your own, give it
the path to the .hex file in that release.  I put them in "releases/" and
unzip them there.  For example:

```sh
~/src/anduril/> mkdir releases
~/src/anduril/> cd releases
~/src/anduril/releases/> wget 'https://github.com/ToyKeeper/anduril/releases/download/r2026-12-11/anduril.r2026-12-11.zip'
...
~/src/anduril/releases/> unzip anduril.r2026-12-11.zip
...
~/src/anduril/releases/> cd ..
~/src/anduril/>
```

Then the flashing command would be something like...

```sh
~/src/anduril/> ./bin/flash-avr32dd20.sh releases/anduril.r2026-12-11/hex/anduril.m0284.r2026-12-11.hank-lume-x1-c-32w.hex
```


## Compiling

The firmware can be deeply customized by modifying it and compiling your own
versions, and this is encouraged.

To compile the firmware, it is strongly recommended that you use a Linux
computer, ideally running Debian or Ubuntu; Debian 13 Trixie and Ubuntu
26.04 are known to work (previous versions do not), but almost any distro
should work as long as it has gcc-avr 14 or newer and related packages
(gcc-avr 1:14.2.0-2, avr-libc 1:2.2.1-1 and binutils-avr 2.43.50.20250108-1
are the current ones in the default Debian 13 Trixie distro repos and are
known to work).

Virtual machines work well, such as running WSL inside Windows. There is also
a Docker container available [here](https://github.com/SammysHP/anduril-buildenv-docker/), but as of 2026-08-21 it has [some issues](https://github.com/SammysHP/anduril-buildenv-docker/issues/1).

### Prerequisites:

- Packages needed for flashing:  
  `sudo apt install avrdude git wget unzip bash`

- Packages needed for compiling:  
  `sudo apt install gcc-avr avr-libc binutils-avr make`

- Atmel DFPs (Device Family Packs).  A small script is included to
  download and install these for you:  
  `./make dfp`

### Building

Use the `make` script included in this repo.  Run `./make --help` for details
about how to use it.  In most cases though, you should be able to just run
`make` or `./make` by itself to compile all available build targets.  Or give
it a search term to limit builds to only a few, like `./make hank boost` to
build all firmwares for Hanklights with optional boost drivers.

The compiled firmware goes into the `hex/` directory, ready to be used by any
firmware flashing program.


## Customizing Settings Per User (not implemented yet)

The build can be [customized per user](docs/per-user-config.md) by placing
overrides into the `users/myname/` directory and letting the build script know
your username.  That way, your favorite settings can be applied automatically
without having to modify the original source files.


## Flashing Programs

### AVRdude

AVRdude is recommended in most cases.

Usually avrdude installs in a single command:

`sudo apt install avrdude`

### PyMCUprog

PyMCUprog is used for 3-pin UPDI MCUs when avrdude >= 7.0 isn't available.

If you use `pymcuprog` to flash firmware, a few extras are needed:

```sh
sudo apt install python3 python3-pip python3-venv
python3 -m venv .venv
source .venv/bin/activate
pip3 install pymcuprog
```

You'll need to `source .venv/bin/activate` every time you start a fresh shell,
if you want to use pymcuprog.  The activation lasts until the shell is
closed or until you run `deactivate`.


## Contributing

If you'd like to help, there are several ways...

  - ToyKeeper has a [Patreon site](https://patreon.com/ToyKeeper) for
    donations, to help figuratively and literally keep the lights on.

  - Send pull requests or patches, to improve things directly.  These can be
    code, documentation, tools, or anything you think is useful.

  - File bug reports for any problems you find.

  - Answer people's questions on public forums.  If the same questions come up
    a lot, consider adding it to the documentation here.

  - Ask manufacturers to use this firmware, and to support its development.

