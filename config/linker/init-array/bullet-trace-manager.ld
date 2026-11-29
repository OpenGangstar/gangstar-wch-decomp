/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_bullet_trace_manager 0x0047a424 : { *bullet-trace-manager.o(.init_array) }
}
