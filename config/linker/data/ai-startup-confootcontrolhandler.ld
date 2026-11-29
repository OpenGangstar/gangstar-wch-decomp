/* ai-startup-confootcontrolhandler: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_ai_startup_confootcontrolhandler_car 0x004b9988 (NOLOAD) : { *ai-startup-confootcontrolhandler.o(.bss.car) }
    .data_ai_startup_confootcontrolhandler_npc1 0x004b998c (NOLOAD) : { *ai-startup-confootcontrolhandler.o(.bss.npc1) }
    .data_ai_startup_confootcontrolhandler_npc2 0x004b9990 (NOLOAD) : { *ai-startup-confootcontrolhandler.o(.bss.npc2) }
    .data_ai_startup_confootcontrolhandler_item 0x004b9994 (NOLOAD) : { *ai-startup-confootcontrolhandler.o(.bss.item) }
}
