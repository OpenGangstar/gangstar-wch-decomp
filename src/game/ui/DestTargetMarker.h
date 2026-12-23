#ifndef WCH_UI_DESTTARGETMARKER_H
#define WCH_UI_DESTTARGETMARKER_H

#if defined(__APPLE__)
#include "../core/Vector3.h"
#include "../world/LevelObject.h"

// iPad only (vtable 0x4b9f1c, 84 bytes): the level object that marks the
// destination tapped on the map. The class name is not proven: it is the
// object name the constructor sets.
class DestTargetMarker : public LevelObject {
public:
    DestTargetMarker();
    virtual irr::core::vector3d<float> GetPosition() const;

private:
    irr::core::vector3d<float> position; // +0x48
};
#endif

#endif
