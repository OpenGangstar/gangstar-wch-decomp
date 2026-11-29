# GetNativeSoundRaw and GetNativeResourceSoundRawLength exact match

Two C exports from `jni_GLMediaPlayer.c` now match their retail bytes,
including relocations:

| Function | Thumb address | Size |
| --- | --- | ---: |
| `GetNativeSoundRaw` | `0x002d1de5` | 2 bytes |
| `GetNativeResourceSoundRawLength` | `0x002d1de9` | 2 bytes |

## Source form

Each retail body is a single Thumb `bx lr`.

No declaration of either export was found in the DEX or in the native
references, so their parameter lists are unknown. Under the AAPCS, an empty
`void` body compiles to `bx lr` whatever parameters it has.

The definitions therefore declare no parameters. The maintainer approved this
form on 2026-11-29. It claims nothing about the original signature beyond
what the bytes show. A source comment records this.

## Linking

`config/linker/JniGLMediaPlayer.ld` places the two sections at `0x002d1de4`
and `0x002d1de8`. They lie between `nativeSetStopOnMusic` and
`nativeLoadSound`, as in retail.
