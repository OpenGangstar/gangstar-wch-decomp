/* custom-irr-factory: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_custom_irr_factory_customFactory 0x004b6954 (NOLOAD) : { *custom-irr-factory.o(.bss.customFactory) }
}
