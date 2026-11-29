/* Item.cpp: its own copy of the AI transition tables (AITransitionTables.h). */
SECTIONS {
    .ai_transitions_item 0x0041d2f0 : {
        *item.o(.rodata._ZN8gameloft2ai16civPassive_transE)
        *item.o(.rodata._ZN8gameloft2ai17scriptedNpc_transE)
        *item.o(.rodata._ZN8gameloft2ai19civAggressive_transE)
        *item.o(.rodata._ZN8gameloft2ai16gangMember_transE)
        *item.o(.rodata._ZN8gameloft2ai9cop_transE)
        *item.o(.rodata._ZN8gameloft2ai10swat_transE)
        *item.o(.rodata._ZN8gameloft2ai17civ_vehicle_transE)
        *item.o(.rodata._ZN8gameloft2ai17cop_vehicle_transE)
        *item.o(.rodata._ZN8gameloft2ai11guard_transE)
        *item.o(.rodata._ZN8gameloft2ai22scripted_vehicle_transE)
    }
}
