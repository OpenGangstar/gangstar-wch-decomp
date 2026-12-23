#ifndef WCH_COMBAT_WEAPON_H
#define WCH_COMBAT_WEAPON_H

#include "../world/LevelObject.h"
namespace Structs { struct Weapon; }

// Observed layout; the complete hierarchy and runtime integration remain
// unverified. Do not treat this declaration as a fully recovered game type.
class Weapon : public LevelObject {
public:
    // Observed inline scene access used by projectile attachment; no symbol claimed.
    irr::scene::ISceneNode* projectileSceneNode() const { return sceneNode; }
    irr::scene::ISceneNode* secondarySceneNode() const { return secondSceneNode; }
    Weapon(int id);
    void Load(const Structs::Weapon& data);
    void loadWeaponFlash(const char* name, irr::scene::ISceneNode* parent,
                         irr::scene::ISceneNode*& node, irr::scene::ITimelineController*& controller);
    void drawMuzzleFlash(irr::scene::ISceneNode* node, irr::scene::ITimelineController* controller);
    virtual ~Weapon();
    int getWeaponType() const;
    int getAmmoType() const;
    int getClipSize() const;
    int getClip() const;
    int getRange() const;
    int getCone() const;
    int getDamage() const;
    int getShootfrequency() const;
    int getDryShootfrequency() const;
    bool isLocked() const;
    void setClipSize(int value);
    void setClip(int value);
    bool isDouble() const;
    bool isTwoHanded() const;
    bool isGun() const;
    bool isProjectile() const;
    bool dropsOnNPCDeath() const { return (unknown4 & 8u) != 0; }
    void show();
    void hide();
    void reloadRocket();
    void lock();
    void unlock();
    void photo();
    void playShootSound();
    void playDrySound();
    void playReloadSound();
    bool isReady(bool ignoreClip);
    void reload(bool unlimited);
    void snipe(bool flag, const irr::core::vector3d<float>& start,
               const irr::core::vector3d<float>& direction, irr::core::vector3d<float>& result);
    void shootFromCar(bool flag, const irr::core::vector3d<float>& start,
                      const irr::core::vector3d<float>& direction, irr::core::vector3d<float>& result);
    void shootProjectile(const irr::core::vector3d<float>& direction);
    void shootProjectileFromCar(const irr::core::vector3d<float>& direction);
    void shoot(bool flag, const irr::core::vector3d<float>& direction,
               irr::core::vector3d<float>& result);
#if defined(__APPLE__)
    // iPad 1.0.0 skin selection: setSilverSkin 0x803a8, setGoldSkin 0x803c8,
    // clearSkin 0x803e8; each reloads the scene (reloadSkin, 0x80244) when
    // the selection changes.
    void reloadSkin();
    // 0x7f328: rebuilds a weapon scene from a file name, keeping the old
    // node's transform and visibility and moving the muzzle flash across.
    static void replaceScene(const irr::core::string<char, irr::core::irrAllocator<char> >& name,
                             irr::scene::ISceneNode*& node, irr::scene::ISceneNode* muzzle);
    void setSilverSkin();
    void setGoldSkin();
    void clearSkin();
    // 0x7f290 and 0x7f2dc: a weapon animation's silver and gold variants.
    static int getSilverAnimation(int animation);
    static int getGoldAnimation(int animation);
    bool isSilverSkin() const { return silverSkin; }
    bool isGoldSkin() const { return goldSkin; }
#endif

private:
    friend class WeaponManager;
    int weaponType;
    int clipSize;
    int clip;
    int range;
    int cone;
    int damage;
    int shootFrequency;
    int dryShootFrequency;
    int ammoType;
    unsigned int flags;
    unsigned int lastShot;
#if defined(__APPLE__)
    // iPad 1.0.0: two skin flags before projectile (0x78 in the iPad's
    // shootProjectile, 0x74 = Android 96 + 20 without them); read by the
    // skin reload at 0x80244.
    bool silverSkin;
    bool goldSkin;
    unsigned char unknown118[2];
#endif
    LevelObject* projectile;
    irr::scene::ISceneNode* muzzle;
    irr::scene::ITimelineController* timeline;
    irr::scene::ISceneNode* secondSceneNode;
    irr::scene::ISceneNode* secondMuzzle;
    irr::scene::ITimelineController* secondTimeline;
    unsigned char unknown120;
    bool locked;
#if defined(__APPLE__)
    // iPad 1.0.0: two strings at 0x94 and 0xb4 (constructed after locked in
    // the constructor at 0x800d4); 0x94 holds the scene file name.
    irr::core::string<char, irr::core::irrAllocator<char> > sceneFileName;
    irr::core::string<char, irr::core::irrAllocator<char> > unknownName180;
#endif
};

#endif
