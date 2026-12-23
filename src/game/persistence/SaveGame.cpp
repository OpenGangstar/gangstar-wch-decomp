/*
 * SaveGame
 *
 * Original file: SaveGame.cpp
 * Area:          persistence
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SaveGame.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/LocalStartupText.h"
#include "SaveGame.h"
#include "../core/LocalStartupStorage.h"
#include "DataStream.h"
#include "FileSystemBase.h"
#include "FileStream.h"
#include "SaveGameInterfaces.h"
#include "../app/Application.h"
#include "../core/NativeStdio.h"

static const char filenameFormat[] WCH_SECTION(".rodata.filename_format") = "%s%s";
static const char filename[] WCH_SECTION(".rodata.save_filename") = "Gangstar2.sav";

void SaveGame::SampleObject(LevelObject*) {}

int SaveGame::BlockV3D::Size() const { return Block::Size() + 12; }
int SaveGame::BlockAmmo::Size() const { return Block::Size() + 12; }
int SaveGame::BlockWeapon::Size() const { return Block::Size() + 17; }

void SaveGame::BlockV3D::Write(DataStream* stream) const
{
    Block::Write(stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
}

void SaveGame::BlockV3D::Read(DataStream* stream)
{
    Block::Read(stream);
    x = stream->ReadFloat();
    y = stream->ReadFloat();
    z = stream->ReadFloat();
}

void SaveGame::BlockAmmo::Write(DataStream* stream) const
{
    Block::Write(stream);
    stream->WriteInt(type);
    stream->WriteInt(context);
    stream->WriteInt(count);
}

void SaveGame::BlockAmmo::Read(DataStream* stream)
{
    Block::Read(stream);
    type = stream->ReadInt();
    context = stream->ReadInt();
    count = stream->ReadInt();
}

void SaveGame::BlockWeapon::Write(DataStream* stream) const
{
    Block::Write(stream);
    stream->WriteInt(weaponId);
    stream->WriteInt(clipSize);
    stream->WriteInt(clip);
    stream->WriteInt(context);
    stream->WriteByte(locked);
}

void SaveGame::BlockWeapon::Read(DataStream* stream)
{
    Block::Read(stream);
    weaponId = stream->ReadInt();
    clipSize = stream->ReadInt();
    clip = stream->ReadInt();
    context = stream->ReadInt();
    locked = stream->ReadByte();
}

const char* SaveGame::GetDefaultFilename()
{
    static char saveGameFile[1024];
    if (!saveGameFile[0]) {
        sprintf(saveGameFile, filenameFormat, Application::GetInstance()->GetFileSystem()->getSaveFilesPath(), filename);
    }
    return saveGameFile;
}

SaveGame::~SaveGame() {}
SaveGame::SaveGame() {}

#if defined(__APPLE__)
// iPad: the flag takes the comparison result in one store.
#define WCH_SET_FLAG_IF_POSITIVE(flag, value) flag = (value) > 0
#else
#define WCH_SET_FLAG_IF_POSITIVE(flag, value) \
    do { flag = false; if ((value) > 0) flag = true; } while (0)
#endif

#if defined(__APPLE__)
// The iPad code loads this pointer as a constant (after the stores before it).
extern "C" AchievementManager* const _ZN18AchievementManager20s_achievementManagerE;
#define WCH_SAVED_ACHIEVEMENTS _ZN18AchievementManager20s_achievementManagerE
#define WCH_SAVED_WEAPONS 11 // the iPad has one more weapon
#define WCH_ACHIEVEMENT_COMPLETED(achievement) ((achievement)->flags & 2)
#else
#define WCH_SAVED_ACHIEVEMENTS AchievementManager::s_achievementManager
#define WCH_SAVED_WEAPONS 10
#define WCH_ACHIEVEMENT_COMPLETED(achievement) (reinterpret_cast<const AchievementFlags&>((achievement)->flags).completed)
#endif

bool SaveGame::LoadAndApply(const char* name)
{
    FileStream file(name, 1);
    if (!file.IsValid()) return false;
    DataStream stream(file, DataStream::LittleEndian);
    SetDataStream(&stream);
    WeaponManager* weapons = 0;
    if (GSLoading::isGameLoaded()) weapons = Application::GetInstance()->GetWeaponManager();
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    bool result = false;
    if (file.Size() > 0) {
        if (GSLoading::isGameLoaded()) {
            ScriptManager::getInstance()->resetGame(true, -1);
            weapons->lockAllWeapons();
        }
        Block header;
        result = true;
        while (result && PeekBlock(header)) {
            switch (header.id) {
            default: result = true; break;
            case -1: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 0: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    Script* script = ScriptManager::getInstance()->findScript(block.value);
                    if (script) script->setState(Script::State2, PlayerTest::AnyContext);
                }
                break;
            }
            case 1: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) PlayerTest::GetPlayer()->setCash(block.value);
                break;
            }
            case 2: {
                BlockWeapon block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    Weapon* weapon = weapons->getWeaponInList(block.weaponId, static_cast<PlayerTest::eContext>(block.context));
                    weapon->setClip(block.clip);
                    weapon->setClipSize(block.clipSize);
                    if (!block.locked) weapon->unlock();
                }
                break;
            }
            case 3: {
                BlockAmmo block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) weapons->setAmmo(block.type, block.count, static_cast<PlayerTest::eContext>(block.context));
                break;
            }
            case 4: {
                BlockV3D block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    SaveVector3 position(block.x, block.y, block.z);
                    PlayerTest::GetPlayer()->SetPosition(reinterpret_cast<const irr::core::vector3d<float>&>(position));
                    PlayerTest::GetPlayer()->Respawn();
                }
                break;
            }
            case 5: {
                BlockString block;
                result = ReadBlock(block);
                break;
            }
            case 6: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(Checkpoint::s_bTutoCallContact, block.value);
                }
                break;
            }
            case 7: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(WantedLevelManager::s_bTutoWantedLevel, block.value);
                }
                break;
            }
            case 8: {
                BlockIntPair block;
                result = ReadBlock(block);
                if (result && block.first < AchievementManager::s_statCount) {
                    AchievementManager::s_stats[block.first].value = block.second;
                    WCH_SAVED_ACHIEVEMENTS->updateStat(block.first);
                }
                break;
            }
            case 9: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(GSFailure::s_bCutsceneDie, block.value);
                }
                break;
            }
            case 10: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(GSFailure::s_bCutsceneBusted, block.value);
                }
                break;
            }
            case 11: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(GSFailure::s_bCutsceneMissionFailed, block.value);
                }
                break;
            }
            case 12: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) PlayerTest::GetPlayer()->switchContext(static_cast<PlayerTest::eContext>(block.value), false);
                break;
            }
            case 13: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) weapons->limitToWeapon(block.value, PlayerTest::AnyContext);
                break;
            }
            case 14: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) PlayerTest::GetPlayer()->flag383 = true;
                break;
            }
            case 15: {
                BlockIntPair block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    Script* script = ScriptManager::getInstance()->findScript(block.first);
                    if (script) script->setState(Script::State2, static_cast<PlayerTest::eContext>(block.second));
                }
                break;
            }
            case 16: {
                BlockInt block;
                result = ReadBlock(block);
                if (result) achievements->completeAchievement(block.value);
                break;
            }
            case 17: {
                BlockIntPair block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
#if defined(__APPLE__)
                    PlayerTest::GetPlayer()->setArmor(block.second, block.first);
#else
                    PlayerTest* player = PlayerTest::GetPlayer();
                    int& value = player->contextValues[player->context];
                    value = block.second;
                    if (value > 200) value = 200;
#endif
                }
                break;
            }
            case 18: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(CControlManager::s_cameraTutorial, block.value);
                }
                break;
            }
            case 19: {
                BlockInt block;
                result = ReadBlock(block);
                if (result && GSLoading::isGameLoaded()) {
                    WCH_SET_FLAG_IF_POSITIVE(CControlManager::s_sniperTutorial, block.value);
                }
                break;
            }
            }
        }
#if defined(__APPLE__)
        AchievementManager* completed;
        goto collect;
pop:
        completed->popCompletedAchievement();
        goto test;
collect:
        completed = AchievementManager::s_achievementManager;
test:
        if (completed->hasNewCompletedAchievements()) goto pop;
#else
        AchievementManager* completed = AchievementManager::s_achievementManager;
        while (completed->hasNewCompletedAchievements()) completed->popCompletedAchievement();
#endif
    }
    SetDataStream(0);
    file.Close();
    return result;
}

#if !defined(__APPLE__)
extern "C" AchievementManager* const _ZN18AchievementManager20s_achievementManagerE;
#endif
namespace {
struct AchievementFlags {
    unsigned int unlocked : 1;
    unsigned int completed : 1;
    unsigned int unknown2 : 30;
};
}
bool SaveGame::SampleAndSave(const char* name)
{
    if (!GSLoading::isGameLoaded()) return false;
    FileStream file(name, 32);
    if (!file.IsValid()) return false;
    DataStream stream(file, DataStream::LittleEndian);
    SetDataStream(&stream);
    WeaponManager* weapons = Application::GetInstance()->GetWeaponManager();
    AchievementManager* achievements = _ZN18AchievementManager20s_achievementManagerE;

    BlockInt version;
    version.id = -1;
#if defined(__APPLE__)
    version.value = 0x10000;
#else
    version.value = 0x30500;
#endif
    WriteBlock(version);

    BlockIntPair scriptBlock;
    scriptBlock.id = 15;
    for (int i = 0; i < ScriptManager::getInstance()->scriptCount; ++i) {
        Script* script = ScriptManager::getInstance()->findScript(i);
        if (script && !script->getParent() && script->getState() != Script::State0) {
            scriptBlock.first = i;
            scriptBlock.second = script->context;
            WriteBlock(scriptBlock);
        }
    }

    BlockInt cash;
    cash.id = 1;
    cash.value = PlayerTest::GetPlayer()->cash;
    WriteBlock(cash);

    BlockAmmo ammo;
    ammo.id = 3;
    BlockWeapon weaponBlock;
    weaponBlock.id = 2;
    for (int c = 0; c < 2; ++c) {
#if defined(__APPLE__)
        // Converting c inside the loop, before context exists, gives retail's placement of the first pass.
        for (int type = 0; type < 7; ++type) {
            ammo.type = type;
            ammo.context = static_cast<PlayerTest::eContext>(c);
            ammo.count = weapons->getAmmo(type, static_cast<PlayerTest::eContext>(c));
            WriteBlock(ammo);
        }
        PlayerTest::eContext context = static_cast<PlayerTest::eContext>(c);
#else
        PlayerTest::eContext context = static_cast<PlayerTest::eContext>(c);
        for (int type = 0; type < 7; ++type) {
            ammo.type = type;
            ammo.context = context;
            ammo.count = weapons->getAmmo(type, context);
            WriteBlock(ammo);
        }
#endif
        for (int id = 0; id < WCH_SAVED_WEAPONS; ++id) {
            Weapon* weapon = weapons->getWeaponInList(id, context);
            weaponBlock.locked = weapon->isLocked();
            weaponBlock.weaponId = id;
            weaponBlock.context = context;
            weaponBlock.clip = weapon->getClip();
            weaponBlock.clipSize = weapon->getClipSize();
            WriteBlock(weaponBlock);
        }
        BlockIntPair contextValue;
        contextValue.id = 17;
        contextValue.first = context;
        contextValue.second = PlayerTest::GetPlayer()->contextValues[c];
        WriteBlock(contextValue);
    }

    BlockV3D position;
    position.id = 4;
    irr::core::vector3d<float> value = PlayerTest::GetPlayer()->GetPosition();
    position.x = value.X;
    position.y = value.Y;
    position.z = value.Z;
    WriteBlock(position);
    for (LevelObject* object = GameObjectManager::s_gom->GetFirst(0); object; object = object->next) SampleObject(object);
    for (LevelObject* object = GameObjectManager::s_gom->GetFirst(1); object; object = object->next) SampleObject(object);

    BlockInt contact;
    contact.id = 6;
    contact.value = Checkpoint::s_bTutoCallContact;
    WriteBlock(contact);
    BlockInt wanted;
    wanted.id = 7;
    wanted.value = WantedLevelManager::s_bTutoWantedLevel;
    WriteBlock(wanted);

    BlockIntPair stat;
    stat.id = 8;
    int statCount = AchievementManager::s_statCount;
    for (int i = 0; i < statCount; ++i) {
        stat.first = i;
        stat.second = AchievementManager::s_stats[i].getValue();
        WriteBlock(stat);
    }

    BlockInt cutscene;
    cutscene.id = 9;
    cutscene.value = GSFailure::s_bCutsceneDie;
    WriteBlock(cutscene);
    cutscene.id = 10;
    cutscene.value = GSFailure::s_bCutsceneBusted;
    WriteBlock(cutscene);
    cutscene.id = 11;
    cutscene.value = GSFailure::s_bCutsceneMissionFailed;
    WriteBlock(cutscene);

    BlockInt context;
    context.id = 12;
    context.value = PlayerTest::GetPlayer()->context;
    WriteBlock(context);
    BlockInt limitedWeapon;
    limitedWeapon.id = 13;
    limitedWeapon.value = weapons->getWeaponLimitedTo(PlayerTest::AnyContext);
    WriteBlock(limitedWeapon);
    BlockInt playerFlag;
    playerFlag.id = 14;
    playerFlag.value = PlayerTest::GetPlayer()->flag383;
    WriteBlock(playerFlag);

    BlockInt achievement;
    achievement.id = 16;
    int achievementCount = AchievementManager::s_achievementCount;
    for (int i = 0; i < achievementCount; ++i) {
        unsigned int completed = WCH_ACHIEVEMENT_COMPLETED(achievements->getAchievementFromID(i));
        if (completed) {
            achievement.value = i;
            WriteBlock(achievement);
        }
    }

    BlockInt camera;
    camera.id = 18;
    camera.value = CControlManager::s_cameraTutorial;
    WriteBlock(camera);
    BlockInt sniper;
    sniper.id = 19;
    sniper.value = CControlManager::s_sniperTutorial;
    WriteBlock(sniper);
    SetDataStream(0);
    file.Close();
    return true;
}

#if defined(__APPLE__)
// iPad only, name unknown (0x8d8b0, called while the game loads): reads the save file but
// applies only the achievement statistics and the completed achievements.
bool SaveGame::unknown8d8b0(const char* name)
{
    FileStream file(name, 1);
    if (!file.IsValid()) return false;
    DataStream stream(file, DataStream::LittleEndian);
    SetDataStream(&stream);
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    bool result = false;
    if (file.Size() > 0) {
        Block header;
        result = true;
        while (result && PeekBlock(header)) {
            switch (header.id) {
            default: result = true; break;
            case -1: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 0: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 1: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 2: {
                BlockWeapon block;
                result = ReadBlock(block);
                break;
            }
            case 3: {
                BlockAmmo block;
                result = ReadBlock(block);
                break;
            }
            case 4: {
                BlockV3D block;
                result = ReadBlock(block);
                break;
            }
            case 5: {
                BlockString block;
                result = ReadBlock(block);
                break;
            }
            case 6: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 7: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 8: {
                BlockIntPair block;
                result = ReadBlock(block);
                if (result && block.first < AchievementManager::s_statCount) {
                    AchievementManager::s_stats[block.first].value = block.second;
                    _ZN18AchievementManager20s_achievementManagerE->updateStat(block.first);
                }
                break;
            }
            case 9: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 10: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 11: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 12: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 13: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 14: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 15: {
                BlockIntPair block;
                result = ReadBlock(block);
                break;
            }
            case 16: {
                BlockInt block;
                result = ReadBlock(block);
                if (result) achievements->completeAchievement(block.value);
                break;
            }
            case 17: {
                BlockIntPair block;
                result = ReadBlock(block);
                break;
            }
            case 18: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            case 19: {
                BlockInt block;
                result = ReadBlock(block);
                break;
            }
            }
        }
        AchievementManager* completed;
        goto collect;
pop:
        completed->popCompletedAchievement();
        goto test;
collect:
        completed = AchievementManager::s_achievementManager;
test:
        if (completed->hasNewCompletedAchievements()) goto pop;
    }
    SetDataStream(0);
    file.Close();
    return result;
}
#endif

void operator delete(void*) throw();
extern "C" {
static void __tcf_4() __attribute__((used));
static void __tcf_4()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        new (gameloft::ai::civ_passive) gameloft::ai::LocalTransitionList(gameloft::ai::civPassive_trans, 75);
        new (gameloft::ai::npc_scripted) gameloft::ai::LocalTransitionList(gameloft::ai::scriptedNpc_trans, 12);
        new (gameloft::ai::civ_agressive) gameloft::ai::LocalTransitionList(gameloft::ai::civAggressive_trans, 57);
        new (gameloft::ai::gang_member) gameloft::ai::LocalTransitionList(gameloft::ai::gangMember_trans, 3);
        new (gameloft::ai::cop) gameloft::ai::LocalTransitionList(gameloft::ai::cop_trans, 78);
        new (gameloft::ai::swat) gameloft::ai::LocalTransitionList(gameloft::ai::swat_trans, 3);
        new (gameloft::ai::civ_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::civ_vehicle_trans, 36);
        new (gameloft::ai::cop_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::cop_vehicle_trans, 45);
        new (gameloft::ai::guard) gameloft::ai::LocalTransitionList(gameloft::ai::guard_trans, 42);
        new (gameloft::ai::scripted_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::scripted_vehicle_trans, 21);
    }
}

extern "C" {
static void _GLOBAL__I__ZN8SaveGameC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN8SaveGameC2Ev;
static void _GLOBAL__I__ZN8SaveGameC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
