/* Weapon.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_weapon 0x00427e00 : {
        *weapon.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *weapon.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *weapon.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *weapon.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *weapon.o(.rodata._ZN8gameloft2ai9cop_transE)
        *weapon.o(.rodata._ZN8gameloft2ai10swat_transE)
        *weapon.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *weapon.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *weapon.o(.rodata._ZN8gameloft2ai11guard_transE)
        *weapon.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
