/* logs: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_logs_data 0x004b5399 : { *logs.o(.data) }
}
