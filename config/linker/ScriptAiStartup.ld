PROVIDE(__aeabi_d2f = 0x001c4310);
PROVIDE(__aeabi_f2d = 0x001c48f8);
PROVIDE(__aeabi_fadd = 0x001c4154);
PROVIDE(__aeabi_fcmpeq = 0x001c470c);
PROVIDE(__aeabi_fcmpge = 0x001c4364);
PROVIDE(__aeabi_fcmple = 0x001c43ac);
PROVIDE(__aeabi_fcmplt = 0x001c479c);
PROVIDE(__aeabi_fdiv = 0x001c4520);
PROVIDE(__aeabi_fmul = 0x001c4724);
PROVIDE(__aeabi_fsub = 0x001c4328);
PROVIDE(__aeabi_i2f = 0x001c41e4);
PROVIDE(__aeabi_idiv = 0x001c43dc);
PROVIDE(lrand48 = 0x001c4664);
PROVIDE(printf = 0x001c4058);
PROVIDE(sprintf = 0x001c46ac);
PROVIDE(sqrt = 0x001c401c);
PROVIDE(strcmp = 0x001c4658);
PROVIDE(_Znwj = 0x001c4814);
OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
INCLUDE build/matches/ai-startup-script/retail-symbols.ld
_ZdlPv = 0x001c42b0;
_ZdaPv = 0x001c461c;
_Znaj = 0x001c3ff8;
memset = 0x001c45d4;
__aeabi_atexit = 0x001c494c;
_ZN25retail_script_transitions16civPassive_transE = 0x0042ea20;
_ZN25retail_script_transitions17scriptedNpc_transE = 0x0042eb4c;
_ZN25retail_script_transitions19civAggressive_transE = 0x0042eb7c;
_ZN25retail_script_transitions16gangMember_transE = 0x0042ec60;
_ZN25retail_script_transitions9cop_transE = 0x0042ec6c;
_ZN25retail_script_transitions10swat_transE = 0x0042eda4;
_ZN25retail_script_transitions17civ_vehicle_transE = 0x0042edb0;
_ZN25retail_script_transitions17cop_vehicle_transE = 0x0042ee40;
_ZN25retail_script_transitions11guard_transE = 0x0042eef4;
_ZN25retail_script_transitions22scripted_vehicle_transE = 0x0042ef9c;
__cxa_guard_acquire = 0x001c4958;
__cxa_guard_release = 0x001c46c4;
__aeabi_fcmpgt = 0x001c419c;
SECTIONS
{
    .script_rewind 0x003399f0 : { *ai-startup-script.o(.text._ZN6Script6rewindEv) }
    .script_execute_command 0x00339cb8 : { *ai-startup-script.o(.text._ZN6Script14executeCommandEPKN7Structs13ScriptCommandEii) }
    .script_execute_table 0x0042e848 : { *ai-startup-script.o(.rodata._ZN6Script14executeCommandEPKN7Structs13ScriptCommandEii) }
    .script_execute_buffer 0x004ba578 (NOLOAD) : { *ai-startup-script.o(.bss._ZZN6Script14executeCommandEPKN7Structs13ScriptCommandEiiE6buffer) }
    .script_execute_literal1 0x00406338 : { *ai-startup-script.o(.rodata.script_execute_literal1) }
    .script_execute_literal2 0x00414c8c : { *ai-startup-script.o(.rodata.script_execute_literal2) }
    .script_execute_literal3 0x0042e838 : { *ai-startup-script.o(.rodata.script_execute_literal3) }
    .script_execute_literal4 0x0042b300 : { *ai-startup-script.o(.rodata.script_execute_literal4) }
    .script_execute_literal5 0x0042b318 : { *ai-startup-script.o(.rodata.script_execute_literal5) }
    .script_execute_literal6 0x0042b3ac : { *ai-startup-script.o(.rodata.script_execute_literal6) }
    .script_execute_literal7 0x0042b358 : { *ai-startup-script.o(.rodata.script_execute_literal7) }
    .script_execute_literal8 0x0042b340 : { *ai-startup-script.o(.rodata.script_execute_literal8) }
    .script_execute_literal9 0x0042b388 : { *ai-startup-script.o(.rodata.script_execute_literal9) }
    .script_execute_literal10 0x0042b370 : { *ai-startup-script.o(.rodata.script_execute_literal10) }
    .ievent_d0 0x002d4074 : { *ai-startup-script.o(.gnu.linkonce.t._ZN6IEventD0Ev) }
    .ievent_d1 0x002d4094 : { *ai-startup-script.o(.gnu.linkonce.t._ZN6IEventD1Ev) }
    .ev_npc_despawn_d0 0x002f621c : { *ai-startup-script.o(.gnu.linkonce.t._ZN12EvNPCDespawnD0Ev) }
    .ev_npc_despawn_d1 0x002f6248 : { *ai-startup-script.o(.gnu.linkonce.t._ZN12EvNPCDespawnD1Ev) }
    .ev_npc_despawn_vtable 0x004aa150 : { *ai-startup-script.o(.gnu.linkonce.d.rel.ro._ZTV12EvNPCDespawn) }
    .ievent_vtable 0x004a6198 : { *ai-startup-script.o(.gnu.linkonce.d.rel.ro._ZTV6IEvent) }
    .script_unset_object_action 0x003398b4 : { *ai-startup-script.o(.text._ZN6Script23unsetScriptObjectActionEP11LevelObjectNS_13eScriptActionE) }
    ASSERT(SIZEOF(.script_unset_object_action) == 136, "Native Script unsetScriptObjectAction extent")
    .script_next_command 0x0033ce18 : { *ai-startup-script.o(.text._ZN6Script11nextCommandEi) }
    .script_set_state 0x0033922c : { *ai-startup-script.o(.text._ZN6Script8setStateENS_5StateEN10PlayerTest8eContextE) }

    .script_set_action 0x0033999c : { *ai-startup-script.o(.text._ZN6Script21setScriptObjectActionEP11LevelObjectNS_13eScriptActionE) }
    .script_constructor 0x003392a0 : { *ai-startup-script.o(.text._ZN6ScriptC2Ei .text._ZN6ScriptC1Ei) }
    .script_clear_actions 0x003399c4 : { *ai-startup-script.o(.text._ZN6Script23clearScriptObjectActionEv) }
    .script_destructor 0x00339384 : { *ai-startup-script.o(.text._ZN6ScriptD2Ev .text._ZN6ScriptD1Ev) }
    .ai_manager_singleton 0x002dbae8 : { *ai-startup-script.o(.gnu.linkonce.t._ZN9AIManager11getInstanceEv) }
    .ai_manager_cleanup 0x003391b8 : { *ai-startup-script.o(.text.__tcf_2) }
    .ai_manager_guard 0x004b6a90 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZGVZN9AIManager11getInstanceEvE3aim) }
    .ai_manager_instance 0x004b6ae8 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZZN9AIManager11getInstanceEvE3aim) }
    .state_machine_singleton 0x002d44c4 : { *ai-startup-script.o(.gnu.linkonce.t._ZN12StateMachine11getInstanceEv) }
    .state_machine_cleanup 0x003391d4 : { *ai-startup-script.o(.text.__tcf_1) }
    .state_machine_guard 0x004b6904 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZGVZN12StateMachine11getInstanceEvE2sm) }
    .state_machine_instance 0x004b6908 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZZN12StateMachine11getInstanceEvE2sm) }
    .wanted_singleton 0x002dba04 : { *ai-startup-script.o(.gnu.linkonce.t._ZN18WantedLevelManager11getInstanceEv) }
    .wanted_cleanup 0x00339210 : { *ai-startup-script.o(.text.__tcf_0) }
    .wanted_guard 0x004b6728 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZGVZN18WantedLevelManager11getInstanceEvE3wlm) }
    .wanted_instance 0x004b6a98 (NOLOAD) : { *ai-startup-script.o(.gnu.linkonce.b._ZZN18WantedLevelManager11getInstanceEvE3wlm) }
    .script_lock 0x0033993c : { *ai-startup-script.o(.text._ZN6Script10lockScriptEi) }
    .script_execute_subscript 0x0033cf14 : { *ai-startup-script.o(.text._ZN6Script16executeSubScriptEii) }
    .script_execute 0x0033cf54 : { *ai-startup-script.o(.text._ZN6Script7executeEi) }
    .script_finalize 0x00339c80 : { *ai-startup-script.o(.text._ZN6Script8finalizeEv) }
    .ai_startup_function_0 0x00339148 : { *ai-startup-script.o(.text.__tcf_6) }
    .ai_startup_function_1 0x003393ec : { *ai-startup-script.o(.text._Z41__static_initialization_and_destruction_0ii) }
    .ai_startup_function_2 0x00339530 : { *ai-startup-script.o(.text._GLOBAL__I__ZN6Script16s_driveBadPointsE) }
    .ai_startup_storage_0 0x004ba4fc (NOLOAD) : { *ai-startup-script.o(.bss._ZN3irr5scene6quake315irrEmptyStringcE) }
    .ai_startup_storage_1 0x004ba51c (NOLOAD) : { *ai-startup-script.o(.bss._ZN3irr2ps5vHalfE) }
    .ai_startup_storage_2 0x004ba528 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai11civ_passiveE) }
    .ai_startup_storage_3 0x004ba530 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai12npc_scriptedE) }
    .ai_startup_storage_4 0x004ba538 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai13civ_agressiveE) }
    .ai_startup_storage_5 0x004ba540 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai11gang_memberE) }
    .ai_startup_storage_6 0x004ba548 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai3copE) }
    .ai_startup_storage_7 0x004ba550 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai4swatE) }
    .ai_startup_storage_8 0x004ba558 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai11civ_vehicleE) }
    .ai_startup_storage_9 0x004ba560 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai11cop_vehicleE) }
    .ai_startup_storage_10 0x004ba568 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai5guardE) }
    .ai_startup_storage_11 0x004ba570 (NOLOAD) : { *ai-startup-script.o(.bss._ZN8gameloft2ai16scripted_vehicleE) }
    .script_add 0x003390a4 : { *ai-startup-script.o(.text._ZN6Script10addCommandEPN7Structs13ScriptCommandE) }
    .script_mission_id 0x003390c8 : { *ai-startup-script.o(.text._ZNK6Script12getMissionIdEv) }
    .script_ended 0x003390cc : { *ai-startup-script.o(.text._ZNK6Script7isEndedEv) }
    .script_state 0x003390e0 : { *ai-startup-script.o(.text._ZNK6Script8getStateEv) }
    .script_peek 0x003390e4 : { *ai-startup-script.o(.text._ZNK6Script11peekCommandEi) }
    .script_source 0x00339100 : { *ai-startup-script.o(.text._ZNK6Script9getSourceEv) }
    .script_set_parent 0x00339104 : { *ai-startup-script.o(.text._ZN6Script9setParentEPS_) }
    .script_parent 0x00339108 : { *ai-startup-script.o(.text._ZNK6Script9getParentEv) }
    .script_unlock 0x00339268 : { *ai-startup-script.o(.text._ZN6Script12unlockScriptEi) }
    .script_freeze 0x00339284 : { *ai-startup-script.o(.text._ZN6Script12freezeScriptEi) }
    .shared_startup_empty_text 0x0044d91c : { *(.gnu.linkonce.r.localStartupEmptyText) }
    .got 0x004b0048 : { *(.got.plt) . = 0x360; *(.got) }
    .verification 0x00600000 : { *retail-got.o(.text) }
}
ASSERT(SIZEOF(.ai_startup_storage_0) == 32, "_ZN3irr5scene6quake315irrEmptyStringcE extent");
ASSERT(SIZEOF(.ai_startup_storage_1) == 12, "_ZN3irr2ps5vHalfE extent");
ASSERT(SIZEOF(.ai_startup_storage_2) == 8, "_ZN8gameloft2ai11civ_passiveE extent");
ASSERT(SIZEOF(.ai_startup_storage_3) == 8, "_ZN8gameloft2ai12npc_scriptedE extent");
ASSERT(SIZEOF(.ai_startup_storage_4) == 8, "_ZN8gameloft2ai13civ_agressiveE extent");
ASSERT(SIZEOF(.ai_startup_storage_5) == 8, "_ZN8gameloft2ai11gang_memberE extent");
ASSERT(SIZEOF(.ai_startup_storage_6) == 8, "_ZN8gameloft2ai3copE extent");
ASSERT(SIZEOF(.ai_startup_storage_7) == 8, "_ZN8gameloft2ai4swatE extent");
ASSERT(SIZEOF(.ai_startup_storage_8) == 8, "_ZN8gameloft2ai11civ_vehicleE extent");
ASSERT(SIZEOF(.ai_startup_storage_9) == 8, "_ZN8gameloft2ai11cop_vehicleE extent");
ASSERT(SIZEOF(.ai_startup_storage_10) == 8, "_ZN8gameloft2ai5guardE extent");
ASSERT(SIZEOF(.ai_startup_storage_11) == 8, "_ZN8gameloft2ai16scripted_vehicleE extent");

ASSERT(SIZEOF(.script_set_state) == 60, "native Script::setState physical section");

ASSERT(SIZEOF(.script_next_command) == 252, "nextCommand native input252");
ASSERT(ADDR(.script_next_command) + SIZEOF(.script_next_command) == 0x0033cf14, "nextCommand native next boundary");
ASSERT(SIZEOF(.script_rewind) == 656, "Native Script rewind extent");
