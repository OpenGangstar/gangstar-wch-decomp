PROVIDE(__aeabi_idiv = 0x001c43dc);
stringSheetMenu = 0x00419054;
stringSheetGlobal = 0x0041911c;
stringSheetInit = 0x0041904c;
PROVIDE(sprintf = 0x001c46ac);
PROVIDE(memcpy = 0x001c4190);
PROVIDE(strcat = 0x001c43a0);
PROVIDE(strcpy = 0x001c3fd4);
PROVIDE(_Znaj = 0x001c3ff8);
PROVIDE(__cxa_guard_acquire = 0x001c4958);
PROVIDE(__cxa_guard_release = 0x001c46c4);
PROVIDE(puts = 0x001c41b4);
PROVIDE(abort = 0x001c42d4);
OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
INCLUDE build/matches/sdk-startup-stringmanager/retail-symbols.ld
_ZdlPv = 0x001c42b0;
__aeabi_atexit = 0x001c494c;
memset = 0x001c45d4;
strlen = 0x001c48bc;
nativeStrlen = 0x001c48bc;
SECTIONS
{
    .format_amount_table 0x00435f94 : { *sdk-startup-stringmanager.o(.rodata._ZNK13StringManager12formatAmountEibb) }
    .format_amount_html_suffix 0x00435ee4 : { *sdk-startup-stringmanager.o(.rodata.amountHtmlSuffix) }
    .format_amount_space_suffix 0x00435eec : { *sdk-startup-stringmanager.o(.rodata.amountSpaceSuffix) }
    .format_amount_nbsp 0x0047b208 : { *sdk-startup-stringmanager.o(.data.rel.ro._ZZNK13StringManager12formatAmountEibbE4nbsp) }
    .format_amount_guard 0x004bb7d4 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZGVZNK13StringManager12formatAmountEibbE8nbspSize) }
    .format_amount_buffer 0x004bb7d8 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZNK13StringManager12formatAmountEibbE8szBuffer) }
    .format_amount_nbsp_size 0x004bb818 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZNK13StringManager12formatAmountEibbE8nbspSize) }
    .sdk_startup_stringmanager_atamounteibb 0x0034b3c4 : { *sdk-startup-stringmanager.o(.text._ZNK13StringManager12formatAmountEibb) }
    .string_load_pack_sheet 0x0034b78c : { *sdk-startup-stringmanager.o(.text._ZN13StringManager13loadPackSheetEjj) }
    .string_load_pack_path_format 0x00435ef0 : { *sdk-startup-stringmanager.o(.rodata.str1.4) }
    .string_load_pack_needles_text 0x00435f6c : { *sdk-startup-stringmanager.o(.rodata._ZZN13StringManager13loadPackSheetEjjE11needlesText) }
    .string_load_pack_nbsp_text 0x00435f74 : { *sdk-startup-stringmanager.o(.rodata._ZZN13StringManager13loadPackSheetEjjE8nbspText) }
    .string_load_pack_font_open_text 0x00435f7c : { *sdk-startup-stringmanager.o(.rodata._ZZN13StringManager13loadPackSheetEjjE12fontOpenText) }
    .string_load_pack_font_close_text 0x00418d6c : { *sdk-startup-stringmanager.o(.rodata._ZZN13StringManager13loadPackSheetEjjE13fontCloseText) }
    .string_load_pack_needles 0x0047b20c : { *sdk-startup-stringmanager.o(.data.rel.ro.local._ZZN13StringManager13loadPackSheetEjjE7needles) }
    .string_load_pack_empty 0x0047b210 : { *sdk-startup-stringmanager.o(.data.rel.ro._ZZN13StringManager13loadPackSheetEjjE8strEmpty) }
    .string_load_pack_nbsp 0x0047b214 : { *sdk-startup-stringmanager.o(.data.rel.ro.local._ZZN13StringManager13loadPackSheetEjjE4nbsp) }
    .string_load_pack_font_close 0x0047b218 : { *sdk-startup-stringmanager.o(.data.rel.ro.local._ZZN13StringManager13loadPackSheetEjjE9fontClose) }
    .string_load_pack_font_open 0x0047b21c : { *sdk-startup-stringmanager.o(.data.rel.ro.local._ZZN13StringManager13loadPackSheetEjjE8fontOpen) }
    .string_load_pack_guard_0 0x004bb81c (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZGVZN13StringManager13loadPackSheetEjjE12fontOpenSize) }
    .string_load_pack_guard_1 0x004bb820 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZGVZN13StringManager13loadPackSheetEjjE13fontCloseSize) }
    .string_load_pack_guard_2 0x004bb824 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZGVZN13StringManager13loadPackSheetEjjE8nbspSize) }
    .string_load_pack_nbsp_size 0x004bb828 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZN13StringManager13loadPackSheetEjjE8nbspSize) }
    .string_load_pack_font_close_size 0x004bb82c (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZN13StringManager13loadPackSheetEjjE13fontCloseSize) }
    .string_load_pack_font_open_size 0x004bb830 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZN13StringManager13loadPackSheetEjjE12fontOpenSize) }
    .string_load_pack_destination 0x004bb834 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZN13StringManager13loadPackSheetEjjE11destination) }
    .string_load_pack_source 0x004bbc34 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZZN13StringManager13loadPackSheetEjjE6source) }
    .string_unload_pack_sheet 0x0034b5a4 : { *sdk-startup-stringmanager.o(.text._ZN13StringManager15unloadPackSheetEjj) }
    .string_load_styles 0x0034bd50 : { *sdk-startup-stringmanager.o(.text._ZN13StringManager10loadStylesEPKc) }
    .string_style_default 0x00435fac : { *sdk-startup-stringmanager.o(.rodata._ZZN13StringManager10loadStylesEPKcE4C.* .rodata.C.*) }
    .string_data_stream_d1 0x002d3654 : { *sdk-startup-stringmanager.o(.text._ZN10DataStreamD1Ev .gnu.linkonce.t._ZN10DataStreamD1Ev) }
    .string_manager_d1 0x0034be9c : { *sdk-startup-stringmanager.o(.text._ZN13StringManagerD1Ev .text._ZN13StringManagerD2Ev) }
    .string_manager_d0 0x0034bf8c : { *sdk-startup-stringmanager.o(.text._ZN13StringManagerD0Ev) }
    .string_manager_vtable 0x004ad2c8 : { *sdk-startup-stringmanager.o(.data.rel.ro._ZTV13StringManager) }
 .string_out_of_range 0x34b6f4 : { *sdk-startup-stringmanager.o(.text._ZSt24__stl_throw_out_of_rangePKc .gnu.linkonce.t._ZSt24__stl_throw_out_of_rangePKc) }

    .string_get_text 0x0034bb5c : { *sdk-startup-stringmanager.o(.text._ZNK13StringManager9getStringEi) }
    .text_style_read 0x0034b648 : { *sdk-startup-stringmanager.o(.text._ZN7Structs9TextStyle4ReadER10DataStream) }
    .string_manager_ctor 0x0034b744 : { *sdk-startup-stringmanager.o(.text._ZN13StringManagerC1Ev .text._ZN13StringManagerC2Ev) }
    .string_pack_load 0x0034bb9c : { *sdk-startup-stringmanager.o(.text._ZN13StringManager8loadPackEj) }
    .string_reverse 0x0034b350 : { *sdk-startup-stringmanager.o(.text._Z6strRevPc) }
    .string_search_set 0x0034b374 : { *sdk-startup-stringmanager.o(.text._Z7strchrsPcPKc) }
    .pack_loaded 0x0034b2c4 : { *sdk-startup-stringmanager.o(.text._ZNK13StringManager12isPackLoadedEj) }
    .sheet_loaded 0x0034b2d8 : { *sdk-startup-stringmanager.o(.text._ZNK13StringManager17isPackSheetLoadedEjj) }
    .pack_count 0x0034b2f0 : { *sdk-startup-stringmanager.o(.text._ZNK13StringManager21getNumberOfLoadedPackEv) }
    .pack_switch 0x0034b314 : { *sdk-startup-stringmanager.o(.text._ZN13StringManager10switchPackEj) }
    .pack_unload 0x0034b618 : { *sdk-startup-stringmanager.o(.text._ZN13StringManager10unloadPackEj) }
    .sdk_startup_function_0 0x0034bc50 : { *sdk-startup-stringmanager.o(.text.__tcf_2) }
    .sdk_startup_function_1 0x0034bbd0 : { *sdk-startup-stringmanager.o(.text._Z41__static_initialization_and_destruction_0ii) }
    .sdk_startup_function_2 0x0034bc3c : { *sdk-startup-stringmanager.o(.text._GLOBAL__I__ZN13StringManager9LANGUAGESE) }
    .sdk_startup_storage_0 0x004bb7a8 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZN3irr5scene6quake315irrEmptyStringcE) }
    .sdk_startup_storage_1 0x004bb7c8 (NOLOAD) : { *sdk-startup-stringmanager.o(.bss._ZN3irr2ps5vHalfE) }
    .shared_startup_empty_text 0x0044d91c : { *(.gnu.linkonce.r.localStartupEmptyText) }
    .got 0x004b0048 : { *(.got.plt) . = 0x360; *(.got) }
    .verification 0x00600000 : { *retail-got.o(.text) }
}
ASSERT(SIZEOF(.sdk_startup_storage_0) == 32, "_ZN3irr5scene6quake315irrEmptyStringcE extent");
ASSERT(SIZEOF(.sdk_startup_storage_1) == 12, "_ZN3irr2ps5vHalfE extent");

memmove = 0x001c40ac;
_ZdaPv = 0x001c461c;
ASSERT(SIZEOF(.string_manager_d1) == 240, "native StringManager D1/D2 span");
ASSERT(SIZEOF(.string_manager_d0) == 248, "native StringManager D0 span");

_Znwj = 0x001c4814;
__stack_chk_fail = 0x001c42e0;
ASSERT(SIZEOF(.string_load_styles) == 332, "native loadStyles span");
ASSERT(SIZEOF(.string_style_default) == 40, "native TextStyle default extent");
ASSERT(SIZEOF(.string_unload_pack_sheet) == 116, "Native StringManager unloadPackSheet extent with alignment padding");
INCLUDE config/linker/init-array/sdk-startup-stringmanager.ld
INCLUDE config/linker/data/sdk-startup-stringmanager.ld
