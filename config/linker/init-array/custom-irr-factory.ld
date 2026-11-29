/* Static constructor entries of the objects in this link, at their
   retail .init_array addresses (docs/matches/static-constructors.md). */
SECTIONS {
    .init_array_custom_irr_factory 0x0047a3cc : { *custom-irr-factory.o(.init_array) }
}
