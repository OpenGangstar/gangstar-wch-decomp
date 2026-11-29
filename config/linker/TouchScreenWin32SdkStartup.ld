OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
INCLUDE build/matches/sdk-startup-touchscreenwin32/retail-symbols.ld
_ZdlPv = 0x001c42b0;
__cxa_pure_virtual = 0;
__aeabi_atexit = 0x001c494c;
__aeabi_i2f = 0x001c41e4;
__aeabi_fcmpge = 0x001c4364;
__aeabi_fcmple = 0x001c43ac;
__aeabi_dadd = 0x001c4394;
__aeabi_dcmplt = 0x001c4244;
__aeabi_f2iz = 0x001c44cc;
INCLUDE config/linker/TouchScreenBaseSections.ld
SECTIONS
{
    .win32_touchCancelled 0x0034d1dc : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin3214touchCancelledEffi) }
    .win32_touchEnded 0x0034d238 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin3210touchEndedEffi) }
    .win32_touchMoved 0x0034d294 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin3210touchMovedEffi) }
    .win32_touchBegan 0x0034d2f0 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin3210touchBeganEffi) }
    .win32_getLeftBound 0x0034d02c : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZNK16TouchScreenWin3212getLeftBoundEv) }
    .win32_getRightBound 0x0034d030 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZNK16TouchScreenWin3213getRightBoundEv) }
    .win32_getTopBound 0x0034d034 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZNK16TouchScreenWin3211getTopBoundEv) }
    .win32_getBottomBound 0x0034d038 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZNK16TouchScreenWin3214getBottomBoundEv) }
    .win32_getTouchIDInRegion 0x0034d06c : { *sdk-startup-touchscreenwin32.o(.text._ZNK16TouchScreenWin3218getTouchIDInRegionERKN3irr4core4rectIfEE) }
    .win32_isRegionPressed 0x0034d078 : { *sdk-startup-touchscreenwin32.o(.text._ZNK16TouchScreenWin3215isRegionPressedERKN3irr4core4rectIfEE) }
    .win32_on_event 0x0034d350 : { *sdk-startup-touchscreenwin32.o(.text._ZThn472_N16TouchScreenWin327OnEventERKN3irr6SEventE .text._ZN16TouchScreenWin327OnEventERKN3irr6SEventE) }
    .win32_mouse_down 0x004bc0dc (NOLOAD) : { *sdk-startup-touchscreenwin32.o(.bss._ZZN16TouchScreenWin327OnEventERKN3irr6SEventEE6isDown) }
    .win32_constructor 0x0034d084 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin32C1Ev .text._ZN16TouchScreenWin32C2Ev) }
    .win32_deleting_destructor 0x0034d154 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin32D0Ev) }
    .win32_destructor 0x0034d1a4 : { *sdk-startup-touchscreenwin32.o(.text._ZN16TouchScreenWin32D1Ev .text._ZN16TouchScreenWin32D2Ev) }
    .win32_deleting_thunk 0x0034d140 : { *sdk-startup-touchscreenwin32.o(.text._ZThn472_N16TouchScreenWin32D0Ev) }
    .win32_destructor_thunk 0x0034d190 : { *sdk-startup-touchscreenwin32.o(.text._ZThn472_N16TouchScreenWin32D1Ev) }
    .win32_vtable 0x004ad3d0 : { *sdk-startup-touchscreenwin32.o(.data.rel.ro._ZTV16TouchScreenWin32 .gnu.linkonce.d.rel.ro._ZTV16TouchScreenWin32) }
    .win32_receiver_d0 0x002537d8 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZN3irr14IEventReceiverD0Ev) }
    .win32_receiver_d1 0x002537f8 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.t._ZN3irr14IEventReceiverD1Ev) }
    .win32_receiver_vtable 0x00488968 : { *sdk-startup-touchscreenwin32.o(.gnu.linkonce.d.rel.ro._ZTVN3irr14IEventReceiverE) }
    .sdk_startup_function_0 0x0034d03c : { *sdk-startup-touchscreenwin32.o(.text.__tcf_2) }
    .sdk_startup_function_1 0x0034d0c0 : { *sdk-startup-touchscreenwin32.o(.text._Z41__static_initialization_and_destruction_0ii) }
    .sdk_startup_function_2 0x0034d12c : { *sdk-startup-touchscreenwin32.o(.text._GLOBAL__I__ZN16TouchScreenWin32C2Ev) }
    .sdk_startup_storage_0 0x004bc0b0 (NOLOAD) : { *sdk-startup-touchscreenwin32.o(.bss._ZN3irr5scene6quake315irrEmptyStringcE) }
    .sdk_startup_storage_1 0x004bc0d0 (NOLOAD) : { *sdk-startup-touchscreenwin32.o(.bss._ZN3irr2ps5vHalfE) }
    .shared_startup_empty_text 0x0044d91c : { *(.gnu.linkonce.r.localStartupEmptyText) }
    .got 0x004b0048 : { *(.got.plt) . = 0x360; *(.got) }
    .verification 0x00600000 : { *retail-got.o(.text) }
}
ASSERT(SIZEOF(.sdk_startup_storage_0) == 32, "_ZN3irr5scene6quake315irrEmptyStringcE extent");
ASSERT(SIZEOF(.sdk_startup_storage_1) == 12, "_ZN3irr2ps5vHalfE extent");
ASSERT(SIZEOF(.win32_mouse_down) == 1, "OnEvent mouse state extent");
INCLUDE config/linker/init-array/sdk-startup-touchscreenwin32.ld
INCLUDE config/linker/data/string-startup-touchscreenbase.ld
