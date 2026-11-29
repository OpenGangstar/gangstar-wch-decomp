/* ai-startup-wantedlevelmanager: its own data at the retail addresses (docs/DATA.md).
   wanted-update-thunk compiles the same source through a wrapper. */
SECTIONS {
    .data_ai_startup_wantedlevelmanager__ZN18WantedLevelManager18s_bTutoWantedLevelE 0x004baa6c (NOLOAD) : { *ai-startup-wantedlevelmanager.o(.bss._ZN18WantedLevelManager18s_bTutoWantedLevelE) *wanted-update-thunk.o(.bss._ZN18WantedLevelManager18s_bTutoWantedLevelE) }
}
