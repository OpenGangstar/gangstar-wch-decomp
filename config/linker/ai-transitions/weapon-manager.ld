/* WeaponManager.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_weapon_manager 0x004283f8 : {
        *weapon-manager.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai9cop_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai10swat_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai11guard_transE)
        *weapon-manager.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
