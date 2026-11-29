/* sdk-startup-stringmanager: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_sdk_startup_stringmanager_amountReversedNbsp 0x00435f64 : { *sdk-startup-stringmanager.o(.rodata.amountReversedNbsp) }
    .data_sdk_startup_stringmanager_rel_local__ZN13StringManager9LANGUAGESE 0x004b5980 : { *sdk-startup-stringmanager.o(.data.rel.local._ZN13StringManager9LANGUAGESE) }
    .data_sdk_startup_stringmanager_rel__ZN13StringManager6SHEETSE 0x004b599c : { *sdk-startup-stringmanager.o(.data.rel._ZN13StringManager6SHEETSE) }
}
