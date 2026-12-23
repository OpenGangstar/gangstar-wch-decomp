#ifndef WCH_COMBAT_ROCKET_H
#define WCH_COMBAT_ROCKET_H

#include "../world/LevelObject.h"
#include "../core/Vector3.h"

namespace Structs { struct Rocket; }
namespace irr { namespace video { class IVideoDriver; } }
class b2Body;
class Weapon;
class Character;
typedef Character SavePositionInterface;

// Observed primary base and 120-byte allocation extent; unresolved fields
// retain their offsets. The owner uses the observed secondary-base view.
class Rocket : public LevelObject {
public:
    Rocket(int type);
    virtual ~Rocket();
    virtual void Update(int elapsed);
    void debug(irr::video::IVideoDriver* driver);
    void Load(const Structs::Rocket&);
    void launch(irr::core::vector3d<float> direction);
#if defined(__APPLE__)
    // iPad 1.0.0 (0x94ea0): weapon type 9's launch.
    void unknown94ea0(irr::core::vector3d<float> direction);
#endif
    void explode(bool drawEffect);
private:
#if defined(__APPLE__)
    // iPad 1.0.0: one more word before body (0x4c in the iPad's constructor
    // at 0x946d8 and destructor at 0x9461c): the smoke unknown94ea0 adds.
    irr::scene::ISceneNode* smokeNode;
#endif
    b2Body* body;
    Weapon* weapon;
    SavePositionInterface* owner;
    int unknown64;
    int unknown68;
    int unknown72;
    int unknown76;
    int unknown80;
    int unknown84;
    int unknown88;
#if defined(__APPLE__)
    // iPad 1.0.0: a falling-mode flag at 0x74 (Update applies gravity to
    // unknown144); Android's unknown92 moves to 0x75.
    bool unknown116;
#endif
    bool unknown92;
    bool launched;
    irr::core::vector3d<float> unknown96;
    irr::core::vector3d<float> unknown108;
#if defined(__APPLE__)
    // iPad 1.0.0: an 8-byte tail (152-byte allocation); unknown144 is the
    // falling speed Update integrates.
    float unknown144;
    int unknown148;
#endif
};

#endif
