/* Ammo.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_ammo 0x0042241c : {
        *ammo.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *ammo.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *ammo.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *ammo.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *ammo.o(.rodata._ZN8gameloft2ai9cop_transE)
        *ammo.o(.rodata._ZN8gameloft2ai10swat_transE)
        *ammo.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *ammo.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *ammo.o(.rodata._ZN8gameloft2ai11guard_transE)
        *ammo.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
