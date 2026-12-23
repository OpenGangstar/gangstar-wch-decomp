#ifndef WCH_PERSISTENCE_SAVE_GAME_H
#define WCH_PERSISTENCE_SAVE_GAME_H

#include "Persistence.h"

class LevelObject;

class SaveGame : public Persistence {
public:
    // iPad 1.0.0: these three blocks have implicit destructors.
    struct BlockV3D : public Block {
#if !defined(__APPLE__)
        virtual ~BlockV3D() {}
#endif
        virtual int Size() const;
        virtual void Write(DataStream* stream) const;
        virtual void Read(DataStream* stream);
        float x, y, z;
    };
    struct BlockAmmo : public Block {
#if !defined(__APPLE__)
        virtual ~BlockAmmo() {}
#endif
        virtual int Size() const;
        virtual void Write(DataStream* stream) const;
        virtual void Read(DataStream* stream);
        int type;
        int context;
        int count;
    };
    struct BlockWeapon : public Block {
#if !defined(__APPLE__)
        virtual ~BlockWeapon() {}
#endif
        virtual int Size() const;
        virtual void Write(DataStream* stream) const;
        virtual void Read(DataStream* stream);
        int weaponId;
        int context;
        int clipSize;
        int clip;
        char locked;
    };

    SaveGame();
    virtual ~SaveGame();
    void SampleObject(LevelObject* object);
    static const char* GetDefaultFilename();
    bool LoadAndApply(const char* name);
    bool SampleAndSave(const char* name);
#if defined(__APPLE__)
    bool unknown8d8b0(const char* name);
#endif
};

#endif
