/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_irrlicht_allocator 0x0047a304 : { *irrlicht-allocator.o(.init_array) }
}
