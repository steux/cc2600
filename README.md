<p align="center">
  <img width="50%" src="https://github.com/steux/cc2600/raw/main/misc/cc2600.png" />
</p>

# cc2600

cc2600 implements a subset of C compiler for Atari 2600. The main goal of cc2600 is to enable making games for the Atari 2600
using C language, including writing kernels, not to provide full C support for the 6502 
(have a look at cc65 if this is what you are looking for). Any code written for cc2600 can be compiled with gcc, but not
the other way round... The 6502 processor is famous for being an inefficient target for C compilers, due to its poor
stack support, its infamous indexing modes and its lack of registers. In addition to the limitations of the Atari 2600 (128
bytes of RAM, strong reliance on bankswitching, low speed in general), the use of pure C on this platform is limited.
cc2600 tries to cope with these limitations by not strictly implementing all C features but mapping C syntax to the specifics of 6502,
in particular indexing modes.

Note that this compiler is for writing "old school" code for ATARI 2600. It's not meant to be used for CDFJ (custom ARM
code on the Melody/Harmony cart) development, where the 6507 code is reduced to the minimum. On the contrary, it was
designed to write code the classical atari way, possibly with DPC or DPC+ accelerators or a superchip for more RAM.

cc2600 should not be a starting point for writing your first Atari 2600 game. You'll first have to learn writing games
in assembler (I definitely recommand reading "Making Games For The Atari 2600", by Steven Hugg, see https://8bitworkshop.com/docs/books).
On the other hand, if you're an experienced ASM code writer, you may gain a lot of time using cc2600 for your
next game developement, since cc2600 will enable you to leverage the use of structural code writing.

cc2600 is implemented in the Rust programming language, a touch of modernity for a 45 years old console... The C language grammar has been handwritten from scratch as a PEG grammar, so don't expect any ANSI or ISO C compliance.  

## Main features


- Produces DASM compatible code ([DASM](https://github.com/dasm-assembler/dasm) is required as a second stage compiler) 
- Native Atari F4, F6 and F8, EF (64K), 3E (lots of RAM!), DPC, DPC+ and CDFJ bankswitching schemes support
- Superchip (128 bytes of additional RAM!) support
- Uses only 1 byte of RAM
- load/store/strobe intrinsics allow the writing of efficient kernels.
- X and Y registers are directly mapped to X and Y variables, just like if they were declared as unsigned char global variables.
- All C constructs are implemented (for, if, while, goto, etc).
- Clean bootstrap/bankswitching code is automatically generated
- PlusROM support for Wifi communication with PlusCART

## Known limitations


- The only data types supported are char (8-bit), short (16-bit), char pointers (16-bits), one dimensional arrays of these types, and structures of these types.
- 16-bits arithmetics is implemented but limited to simple operations.
- Multiplication and division are only available by a power of two (compiled as shifts; division only for unsigned values).
- No 32-bits operations, no floating point.
- Calling a function in another bank changes X.


## Language additions of this fork (C) 2026 JCV

### Several source files

    cc2600 -Iheaders -o game.bin main.c video.c sound.c

Each file is preprocessed with its own macros (translation unit) and the whole program is built into
one cartridge.

* `static` global variables and functions are private to their file.
* `extern unsigned char score;` declares a variable defined in another file.
* A header included by several files (with the same declarations) is accepted; included assembler is
  inserted once.
* `#include "file.h"` also searches the directory of the including file.

### Calls between any pair of banks

A function of any bank can call a function of any other bank (not only from bank0). Each pair
(caller bank, called function) uses a 10 bytes stub at the same address in every bank, below the
bank switching hotspots. Cartridges that only call from bank0 keep exactly the same layout.

### General array subscripts

* Any expression can be used as a subscript: `a[i + 1]`, `t[j * 2]`, `a[b[i]]`.
* A constant offset added to X or Y uses the indexed addressing directly: `a[X + 1]` is `LDA a+1,X`.
* Two subscripts can be used in the same expression: `a[i] = b[j];`, `x = a[i] + b[j];`. The first one
  uses Y (saved in `cctmp`), the second one uses X (saved in `ccsavx`, allocated only if needed).
  Two pointers (`p[i]`, `q[j]`) can't be used in the same expression: indirect addressing only
  exists with Y.
* Comparisons work on subscripted values: `if (a[i] == 3)`, `while (a[i] != 0)`. The index registers
  are restored before the branch, keeping the flags (`PHP` / `LDY cctmp` / `PLP`).
* X and Y keep their values: `a[i] = Y;` stores Y (not `i`), and X/Y read or written in an expression
  that uses them as subscripts refer to their saved copies.
* Fixes: Y was not restored when the branch of `if (a[i])` was taken; the high byte of
  `s[i] = value` (16 bits array, variable subscript) was stored at a wrong index.

### Structures

```c
typedef struct { unsigned char x, y; } pos_t;
struct obj { pos_t p; short speed; unsigned char flags; };

struct obj enemies[8];
const pos_t starts[2] = { {10, 20}, {30, 40} };   // ROM

enemies[i].p.x = starts[j].x;
enemies[3] = enemies[i];                           // copies every field
n = sizeof(struct obj);
```

Structures are stored as one variable per field (structure of arrays): `enemies[i].p.x` is the
variable `enemies__p__x[i]`, accessed with the 6502 indexed addressing modes. This is how 2600
programs usually lay out their tables, and it avoids multiplying the index by the structure size.

* Supported: `struct` and `typedef struct`, nested structures, array fields (in structures that are not
  arrays), arrays of structures, initializers, memory qualifiers (`const`, `superchip`, `display`,
  `bankN`... apply to every field), `sizeof`, whole structure assignment, `extern` structures,
  pointers to structures (with NULL), structures as function parameters and as return values.

#### Pointers to structures

```c
typedef struct { unsigned char x, y; short speed; } obj_t;
obj_t enemies[4], player;          // pool obj_t: enemies = 1..4, player = 5 (0 is NULL)
obj_t *p = &enemies[1];
p->x = 3;                          // obj_t__x[p] = 3
p++;                               // next structure of the pool
*p = player;                       // copies every field
void move(obj_t *o, unsigned char dx) { o->x += dx; }
obj_t *find();                     // functions can return a pointer (or NULL)
for (it = head; it; it = it->next) ...
```

The global structures of a type used through pointers are stored in one pool per type: one array
per field, holding every structure of that type. A pointer is the 8 bits index of a structure in
its pool, so `p->x` compiles to `LDY p` / `LDA obj_t__x,Y`. There is one pool in RAM and one in ROM:
`const obj_t *` points to the const structures. Pointer arithmetic, comparisons, arrays of pointers,
pointer fields (`struct node { struct node *next; }`, initialized with `&name[k]` in ROM tables) and
`f()->field` work as in C.

* Index 0 of every pool is reserved: it is the `NULL` pointer (`p = NULL`, `if (p)`, `!p`,
  `p != NULL` work as in C). This costs the size of one structure per pool. A pool holds at most 255
  structures.
* The address of a local structure, or of a structure placed in a specific memory (`superchip`,
  `display`, `bankN`...), can't be taken. Structures used through pointers can't have array fields.

#### Structures as parameters and return values

A structure passed by value is passed field by field: `unsigned char dist(struct pos a, struct pos b)`
becomes a function with 4 parameters, and `dist(units[i].p, boss.p)` passes the 4 fields.

A function returning a structure writes it to its return area, one global variable per field
(`make__ret__x`, `make__ret__y`), that the caller reads:

```c
struct pos make(unsigned char x, unsigned char y) { struct pos r; r.x = x; r.y = y; return r; }
cur = make(3, 4);          // make(3, 4); cur__x = make__ret__x, cur__y = make__ret__y;
v = make(7, 8).y;
draw(make(1, 2));          // passed by value
```
* The field variables keep readable names (`enemies__p__x`, or `obj_t__x` for a pool) in the assembler
  output, in the symbol file, and in the CDFJ display data layout header.

### Tests

`tests/run_tests.py` compiles the programs of `tests/lang`, runs the cartridges on a 6502 core
(py65, with F8/F6/F4/EF bank switching and Superchip RAM) and checks the values of variables
(`// EXPECT name = value`).

    pip install py65
    cargo build --release && python3 tests/run_tests.py


## How to install

Installing from source is quite straightforward when Rust Cargo is available on your platform. If this is not the case, please
use [rustup](https://www.rust-lang.org/tools/install) to install it, then use `cargo install --path .` in the root
directory to compile and install cc2600 locally. `cargo test` launches the unit tests of cc2600.

You can install the binary directly using Cargo by typing `cargo install cc2600`

If you definitely don't want to install Rust (quite a shame), you can use the Windows installer provided.

## Examples of code using cc2600

A rather complete example of what is possible with cc2600 is the [HappyBird](https://github.com/steux/happybird) game, freely available for download. This example demonstrates a lot of different features : use of inlined assembler (for savekey i2c communication), 48 pixels wide graphics display, ROMplus access, bankswitching, indirect addressing via pointers, etc. 

A few examples are also available in the `examples` directory. There is a Makefile in the folder, but it should only work on Linux. If you want to build yourself the magnificient DPC (David Patrick Crane coprocessor) example featuring Garfield, type :

`cc2600 -Iheaders examples/test_dpc.c`

This will produce `out.a`, which is a DASM compatible source code.

Type `dasm out.a -f3 -v4 -oout.bin -lout.lst -sout.sym` to make the cartridge.

You can then use the stella emulator to run the binary `out.bin`, or copy it on a Harmony ou PlusCart cartridge.

## Technical details

### Bankswitching

Bankswitching is hidden under the carpet by cc2600. Just specify `bank1` to `bank*n*` before the actual definition to locate either the data or the code into the given bank. cc2600 will compute the number of banks at compile time and will generate the cartridge according to this. Not specifying anything puts the data into bank0, which is the default starting bank. Functions of any bank can call functions of any other bank (with 3E: from bank0 or within a bank). Bankswitching code is automatically inserted if necessary.

#### EF bankswitching (64K)

Functions or data in `bank8` to `bank15` select EF: 16 banks of 4KB switched by the hotspots
`$1FE0-$1FEF`. With `superchip` variables the cartridge is EFSC.

* The bank switching stubs go below `$1FE0`. `$1FF0-$1FFB` are left free in every bank (the 6507
  has no NMI, so only the RESET and IRQ vectors are written), except `$1FF8-$1FFB` of bank 15,
  which holds the `EFEF`/`EFSC` signature that emulators look for at the end of the ROM.
* After the bank switching code (and the power-up code in bank 0), each bank holds, in this order:
  the C functions, the ROM tables, then the assembler included in
  that bank. The assembler comes last so that it can place code at fixed addresses with `ORG`/`RORG`
  (file offset = bank * $1000).
* `#define RESET_VECTOR "label"` replaces the reset entry of the banks (by default the code that
  selects bank 0 and runs `main`). Useful when a bank written in assembler has its own reset code.

#### CDFJ bankswitching (Harmony / Melody ARM coprocessor)

Include `cdfj.h` to produce a 32KB CDFJ cartridge. The game logic is meant to run on the ARM (C code
compiled with `arm-none-eabi-gcc`), while cc2600 compiles the 6507 side (kernels, calls to the ARM).
A complete example is in `examples/cdfj` (`make` builds `build/game.bin`).

Layout of the generated cartridge:

| ROM offset | Content |
|---|---|
| `$0000-$07FF` | CDFJ driver: `INCBIN` of `CDFJ_DRIVER` (`#define CDFJ_DRIVER "file"`, default `cdfj_driver.bin`) |
| `$0800-...` | ARM code: `INCBIN` of `CDFJ_ARM_BIN` (default `arm/bin/arm.bin`) |
| 6507 banks | cc2600 `bank0` = CDFJ bank 6 (power-up bank) at `$7000`, `bank1` = CDFJ bank 5 at `$6000`, ... `bank6` = CDFJ bank 0 |

Banks not used by 6507 code are left to the ARM code (dasm stops with an error if the ARM code is too big).
Each 6507 bank holds, in this order: the power-up code (bank 0 only), the C functions, the constant pool
(see fast fetch), the ROM tables, then the assembler files included with `#include "file.asm"`.
`$1FF0-$1FFB` are the CDFJ registers. Since the C code comes before the included assembler, a kernel
written in assembler can use `ORG`/`ALIGN` to place its code at fixed addresses after it.
At power-up all of `$00-$FF` (TIA and RAM) is cleared and the stack pointer is `$FF`; when `main`
is the first function of bank 0, the power-up code falls through into it.

* **Display data** (4KB of RAM shared with the ARM): declare variables with the `display` qualifier.
  They can't be initialized (do it from the ARM code) and the 6507 can't read them directly: use datastreams.
  Their offsets are written to `<output>_cdfj_layout.h` (`DD_<name>`, `DD_<name>_SIZE`) for the ARM code.
* **Fast fetch**: `*GRP0 = DS0DATA;` (or `load(DS0DATA);`) compiles to `LDA #<DS0DATA` and reads datastream 0.
  Since CDFJ intercepts every `LDA #n` with n <= $23 when fast fetch is on, every other constant loaded in
  the accumulator is compiled as `LDA CDFJ_K<bank>_<n>`, a read of a ROM constant pool placed after the
  code of the bank (one byte per distinct value; same value, +1 cycle, +1 byte).
  Constants loaded in X or Y are not affected, so use X/Y in cycle-exact kernels.
* **Calling the ARM**: `CDFJ_SET_POINTER(offset)` then `*DSWRITE = ...` to pass data, `CDFJ_CALL_ARM()`
  to run `main()` on the ARM, then `x = DSCOMM;` (fast fetch) to read results.
* Fast fetch is off at power-up: use `CDFJ_FASTFETCH_ON()`.
* The datastream increments and the display data RAM are random at power-up: the ARM code must
  call `setIncrement(i, 1, 0)` for streams 0-34 (DSCOMM included) and clear the RAM at initialization.
* Functions of any bank can call functions of any other bank.
* Functions referenced only from included assembler (`jsr name`, `jmp name`) or from `asm("...")`
  are compiled, and no `RTS` is generated after a function that ends with a jump.

`misc/cdfj_sim_check.py` runs the 6507 code of the example ROM against a minimal CDFJ model (py65)
to check bank switching, ARM calls and fast fetches. It does not replace a test in Stella.

#### 3E bankswitching

For heavy professionals, 3E bankswitching is possible with cc2600. Just include the "3e.h" header and it will be selected. Declare the variables with bank1 to bank*n* and they will be put in RAM banks (1kB each. Max number is limited by the cart implementation and thus unknown). ROM banks are 2KB size instead of 4KB for Atari classical bankswitching methods. Bank0 is put last in ROM, since with 3E bankswitching method, the last bank is always active in the last 2KB of accessible memory. Ah yes! Don't forget to use the `select(x)` macro to manually select the x*th* RAM bank in the first part of memory. Start from 0 for `select()`, while start from `bank1` for variables allocation. Have a look at `test_3e.c` if you want to start from something working.

#### DPC bankswitching

DPC coprocessor support is implmented. Use "dpc.h" header to activate it. 2kB display ROM is filled using the keywork `display`, and ROM size for the code is fixed to 8kB. It's time to implement your own pitfall 3.

#### DPC+ bankswitching

DPC+ coprocessor is also supported, and opens up to 4KB of display RAM, 2B of music/frequency ROM (prefilled using `dpcplus_frequencies.h`), and 24KB of data for your game. Think big. DPC+ generated code works as it is on Stella, but you'll have to prepend the ARM code "driver" (DPC+.arm) to make it work on Harmony cart or CartPlus (though the latter doesn't uses it). Cry for help on AtariAge forum if you don't understand a word about that.


### Superchip

Superchip support is automatically activated if you use the keywork `superchip` before a variable declaration. It yields 128 bytes of additionnal RAM. It works with F8, F6, F4 and EF (EFSC). Note that this is not compatible with 3E, DPC and DPC+ bankswitching schemes (but 3E and DPC+ provide some RAM by other ways).


### Intrinsics

cc2600 supports a few intrinsics to help making ASM-like tuned code :

- `load(expr)` loads the 6502 accumulator with `expr`. It implements a `LDA` isntruction.

- `store(expr)` stores `expr` into the accumulator. It implements a `STA` isntruction.

- `strobe(pointer)` implements a `STA` instruction also. It's just the same as store, but accepts only pointers. Typically used for your numerous `strobe(WSYNC)` instructions in your kernel...

- `asm(string)` inlines the given assembler instruction into the C code. Particularly useful to call ASM function (use `asm("jsr asm_function")`).

- `csleep(int)` stands for cycle sleep. Helps to insert nops in the code. Implemented for 2 to 10 cycles.


### Assembly code insertion

You can insert assembly code using the `#include`. If the filename provided ends with ".a" or ".inc", it will be considered as assembler and inserted in the DASM generated code. You can also inline code using the following special tag `=== ASSEMBLER BEGIN ===`. For instance, to activate the i2c code from "i2c.inc" (savekey code) and tell the macros to use the `i` temporary variable, just type :
```
=== ASSEMBLER BEGIN ===
    I2C_SUBS i
==== ASSEMBLER END ====
```


### 16-bits arithmetics support

16-bits arithmetics is supported, BUT beware to use only simple expressions (like a simple addition, or `+=`, not multiple additions on the same line of code), since carry propagation is not ensured (maybe will it be in the future). In particular 16-bits operations are not supported in comparisons. Use `short` to declare a 16-bits variable. `char *` are also 16-bits variables, since address space on 6502 is 16-bits wide.

In order to convert from 16-bits to 8-bits, use the `>> 8` special operation to get the higher byte of a `short`, and use nothing to get the lower byte.


### Optimizations

X and Y are `unsigned char` typed, BUT in order to optimize the loops, they are considered `signed char` when compared to 0. Hence the code `do { something; Y-- } while (Y >= 0);` will be implemented with a `BPL` (branch if plus) instruction, just like you would do in assembler. Beware then that if Y > 128, due to the complement-to-2 binary representation, it will be considered negative number and the loop will exit immediately (i.e. don't use this for your 192 lines kernel loop. Use `Y > 0` comparison which uses the carry flag).


## TODO

- [ ] Provide more examples
- [X] Fix 16 bits arithmetics so that it becomes more usable...
- [X] Implement sign extend (for 8 bit to 16 bits variable assignment)
- [ ] DWARF data output for debugging with Gopher2600
- [X] Add 3E+ bankswitching scheme support 

<p align="center">
  In Memoriam</br>
  <img src="https://github.com/steux/cc2600/raw/main/misc/Chuck Peddle.png" /></br>
  Chuck Peddle 1937 - 2019
</p>

