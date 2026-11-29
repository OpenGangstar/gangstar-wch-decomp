/* path-name: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_path_name_mTimeCallbackFinished 0x004b5394 : { *path-name.o(.data.mTimeCallbackFinished) }
    .data_path_name_mouseLButtHeld 0x004b668c (NOLOAD) : { *path-name.o(.bss.mouseLButtHeld) }
    .data_path_name_m_timerForResume 0x004b6690 (NOLOAD) : { *path-name.o(.bss.m_timerForResume) }
    .data_path_name__IRR_REAL_RES_PATH_ 0x004b6694 (NOLOAD) : { *path-name.o(.bss._IRR_REAL_RES_PATH_) }
    .data_path_name__IRR_REAL_RES_SIZE_ 0x004b6698 (NOLOAD) : { *path-name.o(.bss._IRR_REAL_RES_SIZE_) }
    .data_path_name___pointerId 0x004b669c (NOLOAD) : { *path-name.o(.bss.__pointerId) }
}
