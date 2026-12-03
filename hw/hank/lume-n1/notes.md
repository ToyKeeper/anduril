# Hank-lume-n1 driver calibration / notes

In case anyone wants to make custom ramps, this info may help.


## Driver concept

This driver is basically a hank-lume-x1-c, but using a buck regulator instead
of boost, and with an extra power channel for turbo modes.  The "engine" has
4 "gears":

  - Low: ~0.00001 lm (invisible) to ~0.1 lm (buck)
  - Medium: ~0.1 lm to ~30 lm (buck)
  - High: ~30 lm to 6A (~1700 lm maybe?) (buck)
  - Turbo: Linear regulator which goes up to about 60A.  Loneoceans calls
    this a "fusion" drive.

All gears are controlled by turning some circuit toggles on or off to change
which gear is active, and generating an analog control voltage through the
AVR's DAC.  A single DAC is used, with its signal routed to the
currently-active drive circuit.

So there are 3 "gear changes" along the ramp.  Unlike older linear+FET
drivers, only one gear can be active at a time, so they cannot be stacked.
This means each gear change needs to be carefully calibrated, and has the
potential to produce bumps or dips in the ramp.

The driver also has an aw2016 RGB LED control chip, so it has adjustable aux
brightness, "breathing" modes in standby, and it strobes the RGB aux LEDs at
250 Hz.

This was designed by loneoceans and then upgraded by Hank.  There were
stability problems sometimes at the top of the buck range, apparently, and
didn't fit into some of Hank's hosts, and required parts which aren't easy to
obtain any more, so Hank fixed the stability problem and modified the layout
to fit smaller PCB sizes.

The result doesn't really have a name, but for historical reasons, it is
labelled here as a "hank-lume-n1" with a suffix to indicate the maximum power
level.


## Flavors

The driver comes in several power levels:

- 6A (buck only)
- 7.5A
- 9A
- 11A
- 16A
- 20A
- 24A
- 32A

These appear to be the same hardware, but with different maximum DAC levels
set in firmware.

If loneoceans' power labels (like "24A") are correct, it looks like a 100%
DAC level of 2500/2500 would be about 60.8A.  So that's the value I used for
"100%" power.  I don't know if these Amp labels are correct, though.

I have just one hardware model to use for calibrating and testing every build
target.  It is a D1K with F150R 5000K LED.  This is the highest-power LED
currently available for a hank-lume-n1 driver, so it should be able to handle
any build target without damaging the LED.  A second light with a different
host and different LED would be helpful for confirming the calibration is
actually correct, but I don't have one.

The model numbers go from 0200 to 0206.  Usually model numbers don't have any
"0" digits in the middle, because people have a hard time telling the
difference between a "0" (short blink) and a "1" (longer blink).  But these
numbers were already shipped to customers, so they are preserved here as-is.
Avoid doing this in the future.


## Gear changes

This driver has 4 "gears" which need to be calibrated so the gear ratios are
correct and the change from one gear to the next won't produce a bump or
a dip in the ramp.  On my sample, the values which produce a smooth ramp are:

- Gear 1 -> 2: 2500/2500 -> 16/2500
- Gear 2 -> 3: 2500/2500 -> 25/2500
- Gear 3 -> 4: 2500/2500 -> 270/2500
  (this value is unexpected, because if the full power is 60.8A, the top of
  gear 3 should be equivalent to 247/2500, with the next level up at around
  255/2500... but in practice I found that produced a dip in the ramp, and
  I had to raise it to eliminate the dip)

The values on the higher gear are calculated to be just a little bit higher
than the brightness of full power on the previous gear.  I found the values
by measuring, like by flashing firmware with a value I guessed at, then
checking the ramp smoothness on hardware, then making a new guess, until it
looked right.


## Ramp generation

Looking at loneoceans' code for reference, he designed the ramp in two
segments:

  - Level 1 to 120: Buck regulated, 0 to 6A.
  - Level 121 to 150: Linear regulated, 6A to ... whatever.

So the bottom 120 levels are the same on every model (except the 6A model
where all 150 levels are buck regulated).  Only the linear portion changes,
in the top 30 levels.

But that makes things a little weird.  The 7.5A version uses 30 levels for
a very small change in brightness, while the 32A version uses those same 30
levels for a very large change in brightness.

So the first step of ramp generation is deciding on a better strategy for
allocating the levels.  What I did was:

  - Level 1 to 5: Low gear.  These levels are generally dimmer than the aux
    LEDs but use an order of magnitude more power, so I allocated only a very
    short part of the ramp for them.
  - Level 6 to 50: Medium gear.  This allows stepped ramp steps 1/7, 2/7, and
    3/7 (10/150, 30/150, and 50/150) to be pretty much the same on every
    model... and those steps are approximately 0.1 lm, 4 lm, and 30 lm.
    These are practical levels for "moon", "low", and "medium" outputs.
    It also avoids a potential bump or dip in the turn-on animation.
  - Level 51 to 150: Combination of high gear and turbo gear, with the split
    point determined by how high the turbo gear goes, per model.

I think that will provide a good balance between consistency and power.

### Where to split high from turbo?

Higher-power lights need more of the ramp allocated for the linear turbo
modes.  So I did some calculations to figure out approximately where those
should go.

I tried several methods.  My first attempts were pretty complex and fiddly.
Eventually I ended up with this as the simplest way to do it:

```py
>>> exponent = 5.8 ; [(mA/1000, '%.1f' % (150*(6000/mA)**(1.0/exponent))) for mA in (6000, 7500, 9000, 11000, 16000, 24000, 32000, 60800)]
[(6.0, '150.0'), (7.5, '144.3'), (9.0, '139.9'), (11.0, '135.1'), (16.0, '126.7'), (24.0, '118.1'), (32.0, '112.4'), (60.8, '100.6')]
```

It doesn't need to be exact though.  These are all very rough estimates
anyway, using an inaccurate model where power and lumens have a linear
relationship.  But it gets at least vaguely in the right ballpark.  So
I nudged things to put the top of "high" gear at a relatively round number on
each model:

  - 150 on 6A driver
  - 145 on 7.5A driver
  - 140 on 9A driver
  - 135 on 11A driver
  - 130 on 16A driver
  - 125 on 20A driver
  - 120 on 24A driver
  - 110 on 32A driver
  - 100 on 60A driver

Now I can begin calculating the ramps.

Note, this all assumes that loneoceans' Amp specs are correct.  I don't have
the equipment to measure the actual power use.

### Low gear

For the bottom 5 levels, I used the same values as the hank-lume-x1-c.

These values were chosen to provide some firefly levels without using up too
much ramp space.  The lowest mode is about on par with the lowest aux LED
brightness, but if anyone wants something lower, the firmware can be modified
fairly easily.  This driver goes so low that it's not even visible.

### Medium gear

This also uses the same values as the hank-lume-x1-c, to improve consistency
across models.

### High gear

For this, I modified the dac-scale.py calculator to produce a single "gear"
when requested.

Initially, I used a harder method which required a lot of fiddling with the
ramp calculator to make everything line up, but it turned out to be easier to
just modify some of the code instead.

I've found from testing on several lume-x1 and lume-x1-c lights that the
bottom of the high gear should start at about 25 +/- 3.  The channels are
designed for high to be 100x brighter than medium, and the highest value is
2500/2500, which should line up with 25/2500 on the gear above.  But in
practice, it varies a bit.  I've seen anywhere from 22 to 28.

Anyway, here's how I calculated the high-gear part of the ramp for the 24A
model.  High gear goes from 51/150 to 120/150, which is 70 levels:

```sh
> ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( \
    ./bin/level_calc.py 9 1 70 7135 26 30 1700 --pwm 2500 \
    | grep PWM1 \
    | cut -d : -f 2- \
  )
```

The dac-scale tool just takes the level_calc tool's output levels, and
generates tables of values to feed to the MCU's DAC.

The DAC is 10 bits, so it goes from 0 to 1023, but it has a few Vref options
to choose from.  It uses a Vref of 1.024V for the lower modes, and 2.5V for
the upper modes, which works out to an effective resolution of 2500 steps.

### Turbo gear (linear or "fusion")

This segment just needs a few values plugged in to the ramp calculator:

- exponent
- number of levels
- gear change DAC value (270, determined by trial and error)
- maximum DAC value
- gear change lumens (approximate)
- maximum lumens (approximate)

The maximum lumens are ... a very very rough estimate which is almost
certainly pretty skewed a lot higher than reality, because I used a linear
estimate... just multiplying the specified power level by a constant to get
a lumen number.  It doesn't need to be very accurate; it just needs to have
roughly the right spacing between power levels.

```py
>>> print('\n'.join(['%s A / %.0f lm' % (x, x * 3.6 * 80) for x in (6, 7.5, 9, 11, 16, 20, 24, 32, 60.8)]))
6 A / 1728 lm
7.5 A / 2160 lm
9 A / 2592 lm
11 A / 3168 lm
16 A / 4608 lm
20 A / 5760 lm
24 A / 6912 lm
32 A / 9216 lm
60.8 A / 17510 lm
```

The maximum DAC values are also generated using a simple linear scale.  If
DAC value 2500/2500 is equivalent to 60.8A, which is what loneoceans' code
seems to assume... then the rest can be calculated from that:

- 6A: (none, but testing shows roughly 260/2500 or 270/2500)
- 7.5A: 308/2500
- 9A: 370/2500
- 11A: 452/2500
- 16A: 658/2500
- 20A: 822/2500
- 24A: 986/2500
- 32A: 1316/2500
- 60.8A: 2500/2500 (don't do this, it's likely to cause damage)

For example, the 24A build has 30 ramp levels allocated for turbo, with DAC
outputs going from 270 to 986, and lumen outputs going from about 1700 to
about 6912 (as calculated above).  I used an exponent of 7, which is fairly
arbitrary since the shape is already largely determined by having 30 levels
allocated.  The exponent mostly just affects thermal regulation ramp-down
speed.

`> ./bin/level_calc.py 7 1 30 7135 270 1700 6912 --pwm 986`

If the values exceed 1023, those values should be scaled down (multiply by
1023 / 2500) and the Vref table should note them as V25 instead of V10.  But
that only happens at 25A and above, so most builds have no need for this.

### Ramp flavors

From there, just repeat 8 times... once for each turbo power level, with
parameters plugged in to match each one.


## Result

After putting the code together and calibrating everything, it seems to be
working pretty well now.  But I have a sample size of 1, so I can't really
say how consistent it will be.  The buck-to-linear gear change is likely to
have perceptible variance across otherwise identical lights, so I expect
there will be some bumps in the ramp there.

