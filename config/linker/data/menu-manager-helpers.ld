/* menu-manager-helpers: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_menu_manager_helpers_glyphFontInit 0x0041904c : { *menu-manager-helpers.o(.rodata.glyphFontInit) }
    .data_menu_manager_helpers_glyphFontMenu 0x00419054 : { *menu-manager-helpers.o(.rodata.glyphFontMenu) }
    .data_menu_manager_helpers_glyphSizeButton 0x0041905c : { *menu-manager-helpers.o(.rodata.glyphSizeButton) }
    .data_menu_manager_helpers_glyphMainMenuButton 0x00419064 : { *menu-manager-helpers.o(.rodata.glyphMainMenuButton) }
    .data_menu_manager_helpers_glyphSizeLabelMedium 0x00419084 : { *menu-manager-helpers.o(.rodata.glyphSizeLabelMedium) }
    .data_menu_manager_helpers_glyphSizeLabelSmall 0x004190ac : { *menu-manager-helpers.o(.rodata.glyphSizeLabelSmall) }
    .data_menu_manager_helpers_glyphSizeLabelTiny 0x004190d8 : { *menu-manager-helpers.o(.rodata.glyphSizeLabelTiny) }
    .data_menu_manager_helpers_glyphMapLegend 0x004190e4 : { *menu-manager-helpers.o(.rodata.glyphMapLegend) }
    .data_menu_manager_helpers_glyphFontGlobal 0x0041911c : { *menu-manager-helpers.o(.rodata.glyphFontGlobal) }
    .data_menu_manager_helpers_glyphSizeCarName 0x00419124 : { *menu-manager-helpers.o(.rodata.glyphSizeCarName) }
    .data_menu_manager_helpers_glyphSizeDialog 0x0041912c : { *menu-manager-helpers.o(.rodata.glyphSizeDialog) }
    .data_menu_manager_helpers_glyphSizeLabelBig 0x00419134 : { *menu-manager-helpers.o(.rodata.glyphSizeLabelBig) }
    .data_menu_manager_helpers_glyphSizeTutorialContent 0x00419140 : { *menu-manager-helpers.o(.rodata.glyphSizeTutorialContent) }
    .data_menu_manager_helpers_glyphTutorialContent 0x00419150 : { *menu-manager-helpers.o(.rodata.glyphTutorialContent) }
    .data_menu_manager_helpers_glyphSizeTutorialTitle 0x0041917c : { *menu-manager-helpers.o(.rodata.glyphSizeTutorialTitle) }
    .data_menu_manager_helpers_glyphTutorialTitle 0x0041918c : { *menu-manager-helpers.o(.rodata.glyphTutorialTitle) }
    .data_menu_manager_helpers_weaponFrameHealth 0x004191ac : { *menu-manager-helpers.o(.rodata.weaponFrameHealth) }
    .data_menu_manager_helpers_weaponFrameVest 0x004191b4 : { *menu-manager-helpers.o(.rodata.weaponFrameVest) }
    .data_menu_manager_helpers_weaponFrameBeretta 0x004191bc : { *menu-manager-helpers.o(.rodata.weaponFrameBeretta) }
    .data_menu_manager_helpers_weaponFrameUzi 0x004191c4 : { *menu-manager-helpers.o(.rodata.weaponFrameUzi) }
    .data_menu_manager_helpers_weaponFrameShotgun 0x004191c8 : { *menu-manager-helpers.o(.rodata.weaponFrameShotgun) }
    .data_menu_manager_helpers_weaponFrameAk47 0x004191d0 : { *menu-manager-helpers.o(.rodata.weaponFrameAk47) }
    .data_menu_manager_helpers_weaponFrameSniper 0x004191d8 : { *menu-manager-helpers.o(.rodata.weaponFrameSniper) }
    .data_menu_manager_helpers_weaponFrameRpg 0x004191e0 : { *menu-manager-helpers.o(.rodata.weaponFrameRpg) }
    .data_menu_manager_helpers__ZN11MenuManager24s_GlypOptimizerDataCountE 0x00419228 : { *menu-manager-helpers.o(.rodata._ZN11MenuManager24s_GlypOptimizerDataCountE) }
    .data_menu_manager_helpers__ZN11MenuManager21s_WeaponShopDataCountE 0x0041922c : { *menu-manager-helpers.o(.rodata._ZN11MenuManager21s_WeaponShopDataCountE) }
    .data_menu_manager_helpers__ZN11MenuManager25s_cheatActivationSequenceE 0x00419230 : { *menu-manager-helpers.o(.rodata._ZN11MenuManager25s_cheatActivationSequenceE) }
    .data_menu_manager_helpers_rel_ro__ZN11MenuManager19s_GlypOptimizerDataE 0x0047afcc : { *menu-manager-helpers.o(.data.rel.ro._ZN11MenuManager19s_GlypOptimizerDataE) }
    .data_menu_manager_helpers_rel_ro_local__ZN11MenuManager16s_WeaponShopDataE 0x0047b074 : { *menu-manager-helpers.o(.data.rel.ro.local._ZN11MenuManager16s_WeaponShopDataE) }
    .data_menu_manager_helpers__ZN11MenuManager15s_CarRentalDataE 0x004b7168 (NOLOAD) : { *menu-manager-helpers.o(.bss._ZN11MenuManager15s_CarRentalDataE) }
    .data_menu_manager_helpers__ZN11MenuManager20s_CarRentalDataCountE 0x004b716c (NOLOAD) : { *menu-manager-helpers.o(.bss._ZN11MenuManager20s_CarRentalDataCountE) }
}
