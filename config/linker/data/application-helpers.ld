/* application-helpers: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_application_helpers_iAdditionMenuDepth 0x004b67ac (NOLOAD) : { *application-helpers.o(.bss.iAdditionMenuDepth) }
    .data_application_helpers_bIsInCutscene 0x004b67b0 (NOLOAD) : { *application-helpers.o(.bss.bIsInCutscene) }
    .data_application_helpers_gsLoading 0x004b67b4 (NOLOAD) : { *application-helpers.o(.bss.gsLoading) }
    .data_application_helpers_isInterrupt 0x004b67b8 (NOLOAD) : { *application-helpers.o(.bss.isInterrupt) }
    .data_application_helpers__ZN11Application18s_materialRendererE 0x004b67bc (NOLOAD) : { *application-helpers.o(.bss._ZN11Application18s_materialRendererE) }
}
