/*
 * The map's destination marker (iPad only, 0xd61c8-0xd62b8).
 *
 * The file name is not known. The Android build has no such object and
 * compiles nothing from this file.
 */
#if defined(__APPLE__)

#include "DestTargetMarker.h"

irr::core::vector3d<float> DestTargetMarker::GetPosition() const { return position; }

DestTargetMarker::DestTargetMarker() : LevelObject(-1), position(0, 0, 0)
{
    SetName("DestTargetMarker");
    objectType = GetMetatype();
    s_type[objectType] = 17;
    unknown44 = 50;
}

#endif
