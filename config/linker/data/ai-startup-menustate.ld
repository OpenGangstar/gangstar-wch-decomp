/* ai-startup-menustate: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_ai_startup_menustate_ogsChapterOne 0x00419f5c : { *ai-startup-menustate.o(.rodata.ogsChapterOne) }
    .data_ai_startup_menustate_ogsChapterFormat 0x00419f68 : { *ai-startup-menustate.o(.rodata.ogsChapterFormat) }
    .data_ai_startup_menustate_ogsShowTutorials 0x00419f74 : { *ai-startup-menustate.o(.rodata.ogsShowTutorials) }
    .data_ai_startup_menustate_ogsCheatGodMode 0x00419f84 : { *ai-startup-menustate.o(.rodata.ogsCheatGodMode) }
    .data_ai_startup_menustate_ogsCheatInfiniteAmmo 0x00419f94 : { *ai-startup-menustate.o(.rodata.ogsCheatInfiniteAmmo) }
    .data_ai_startup_menustate_ogsCheatInfiniteMoney 0x00419fa8 : { *ai-startup-menustate.o(.rodata.ogsCheatInfiniteMoney) }
    .data_ai_startup_menustate_ogsCheatWeapons 0x00419fc0 : { *ai-startup-menustate.o(.rodata.ogsCheatWeapons) }
    .data_ai_startup_menustate_ogsCheatRestartMission 0x00419fd0 : { *ai-startup-menustate.o(.rodata.ogsCheatRestartMission) }
    .data_ai_startup_menustate_ogsCheatJumpTo 0x00419fe8 : { *ai-startup-menustate.o(.rodata.ogsCheatJumpTo) }
    .data_ai_startup_menustate__ZN23retail_achievement_menu9storyIconE 0x00419ff8 : { *ai-startup-menustate.o(.rodata._ZN23retail_achievement_menu9storyIconE) }
    .data_ai_startup_menustate__ZN23retail_achievement_menu13discoveryIconE 0x0041a000 : { *ai-startup-menustate.o(.rodata._ZN23retail_achievement_menu13discoveryIconE) }
    .data_ai_startup_menustate__ZN23retail_achievement_menu15performanceIconE 0x0041a00c : { *ai-startup-menustate.o(.rodata._ZN23retail_achievement_menu15performanceIconE) }
    .data_ai_startup_menustate__ZN5Menus16helpControlsIconE 0x0041a018 : { *ai-startup-menustate.o(.rodata._ZN5Menus16helpControlsIconE) }
    .data_ai_startup_menustate__ZN5Menus13helpGetInIconE 0x0041a024 : { *ai-startup-menustate.o(.rodata._ZN5Menus13helpGetInIconE) }
    .data_ai_startup_menustate__ZN5Menus19helpCarControlBIconE 0x0041a02c : { *ai-startup-menustate.o(.rodata._ZN5Menus19helpCarControlBIconE) }
    .data_ai_startup_menustate__ZN5Menus19helpCarControlAIconE 0x0041a038 : { *ai-startup-menustate.o(.rodata._ZN5Menus19helpCarControlAIconE) }
    .data_ai_startup_menustate__ZN5Menus14helpAttackIconE 0x0041a044 : { *ai-startup-menustate.o(.rodata._ZN5Menus14helpAttackIconE) }
    .data_ai_startup_menustate__ZN5Menus14helpWeaponIconE 0x0041a04c : { *ai-startup-menustate.o(.rodata._ZN5Menus14helpWeaponIconE) }
    .data_ai_startup_menustate__ZN5Menus14helpRepairIconE 0x0041a054 : { *ai-startup-menustate.o(.rodata._ZN5Menus14helpRepairIconE) }
    .data_ai_startup_menustate__ZN5Menus13helpRadioIconE 0x0041a05c : { *ai-startup-menustate.o(.rodata._ZN5Menus13helpRadioIconE) }
    .data_ai_startup_menustate__ZN5Menus10helpCBIconE 0x0041a064 : { *ai-startup-menustate.o(.rodata._ZN5Menus10helpCBIconE) }
    .data_ai_startup_menustate__ZN5Menus14helpWantedIconE 0x0041a068 : { *ai-startup-menustate.o(.rodata._ZN5Menus14helpWantedIconE) }
    .data_ai_startup_menustate_rel_ro_local__ZN5Menus18OptionGameSettings14s_gameSettingsE 0x0047b114 : { *ai-startup-menustate.o(.data.rel.ro.local._ZN5Menus18OptionGameSettings14s_gameSettingsE) }
    .data_ai_startup_menustate_rel_ro_local__ZN23retail_achievement_menu5iconsE 0x0047b1a0 : { *ai-startup-menustate.o(.data.rel.ro.local._ZN23retail_achievement_menu5iconsE) }
    .data_ai_startup_menustate_rel_ro_local__ZN5Menus24s_helpSpecializedEntriesE 0x0047b1b8 : { *ai-startup-menustate.o(.data.rel.ro.local._ZN5Menus24s_helpSpecializedEntriesE) }
}
