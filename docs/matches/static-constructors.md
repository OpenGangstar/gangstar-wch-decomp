# Static constructor entries in `.init_array`

Each game translation unit with dynamic initialization has one retail
`.init_array` word: a Thumb pointer to its `_GLOBAL__I_*` function. There are
150 such words. The functions already match, but the units are hand-written
to keep the retail code bytes, so the compiler never registered them, and no
unit emitted its entry.

## Source

Each unit defines its entry explicitly, right after the constructor's
declaration:

```cpp
static void (*wch_init_array_entry)() __attribute__((section(".init_array"), used))
    = _GLOBAL__I__ZN9AIManagerC2Ev;
```

The word is the retail data: a function pointer in `.init_array`.

**Why not `__attribute__((constructor))`.** The C++ front end of GCC 4.2
collects constructor-attribute functions into its own `_GLOBAL__I_` wrapper.
That wrapper has the same name and does not match retail.

The compiled object carries an `R_ARM_ABS32` relocation against the Thumb
function, and retail has an `R_ARM_RELATIVE` word. The data catalogue's
relocation-aware comparison requires both, and the resolved value with its
Thumb bit must match.

## Linking

`config/linker/init-array/<unit>.ld` places the `.init_array` input section
of every object in the link at its source's retail entry address: the unit's
own object and those of its dependencies. Each owning manifest compares its
own entry.

## Not converted

`NPC.cpp`, `ScriptManager.cpp`, `StringManager.cpp` and
`DataReloaderManager.cpp` keep their entries pending. They are on the
maintainer's list of local files that are not committed.
