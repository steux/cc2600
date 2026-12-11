# CDFJ example

Copyright (C) 2026 JCV (except the files from the Collect3 tutorial listed below)

* `game.c`: 6507 side (cc2600): kernel reading 2 datastreams with fast fetch, ARM calls in
  vertical blank and overscan, one function in bank1 to exercise CDFJ bank switching.
* `arm/main.c`: ARM side (gcc): joystick handling, sprite drawn in display data, datastream pointers.
* `shared.h`: `#define`s shared by both compilers.
* `cdfj_driver.bin`: CDFJ driver (from the Collect3 tutorial by Darrell Spice Jr, driver 2019-03-17).
* `arm/defines_cdfj.h`, `arm/custom/*`: ARM boot code and CDFJ helpers from the same tutorial
  (`inline` functions made `static inline` for recent gcc).

Requirements: cc2600 (built from this repository), dasm, arm-none-eabi-gcc.

    make            # -> build/game.bin (32KB CDFJ), run it in Stella or on a Harmony/Melody
    python3 ../../misc/cdfj_sim_check.py build/game.bin build/game_cdfj_layout.h

Controls: joystick moves the sprite, fire turns the background red.
