/*
 * Script
 *
 * Original file: Script.cpp
 * Area:          scripting
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Script.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../ai/StateMachine.h"
#include "../ai/AIManagerSingleton.h"
#endif
#include "../core/IPadBox2D.h" // operand order of _Rb_tree<LevelObject*>::find (0x5c590)
#endif
#include "../core/Sections.h"
#include "Script.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "../missions/Mission.h"
#include "ScriptManager.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../core/NativeStdio.h"
#include "../world/LevelObject.h"
#include "../meta/Race.h"
#include "../hud/MenuManager.h"
#include "../ui/Shop.h"
#include "../ai/NPC.h"
#include "../vehicles/Vehicle.h"
#include "../meta/Item.h"
#include "../combat/WeaponManager.h"
#include "../hud/CHudManager.h"
#include "../core/CameraManager.h"
#if defined(__APPLE__)
#include "../core/LibstdcxxContainers.h"
// iPad: the object actions are a std::map of Apple's libstdc++; Script.h keeps
// the layout view that the other units share.
typedef std::map<LevelObject*, int> ScriptActionMap;
static inline ScriptActionMap& scriptActionMap(ScriptActionTree& tree) { return reinterpret_cast<ScriptActionMap&>(tree); }
#endif

Script::Script(int capacity)
    : commandCapacity(capacity), commandCount(0), commandIndex(0),
#if defined(__APPLE__)
      ipadUnknown36(-1),
#endif
      commands(0),
      unknown40(-1), unknown44(false), state(State0), contextWord(-1),
      parent(0), missionId(-1), source(0), unknown72(0)
{
    if (capacity > 0) {
        commands = new Structs::ScriptCommand*[capacity];
        memset(commands, 0, commandCapacity * sizeof(*commands));
    } else {
        commandCapacity = 0;
    }
}

void Script::addCommand(Structs::ScriptCommand* command)
{
    if (commandCount < commandCapacity) {
        commands[commandCount++] = command;
        if (command->opcode == SCRIPT_OPCODE(65))
            missionId = reinterpret_cast<const Structs::MissionStart*>(command)->argument;
    }
}

int Script::getMissionId() const { return missionId; }

bool Script::isEnded() const { return commandIndex == commandCount; }

Script::State Script::getState() const { return state; }

Structs::ScriptCommand* Script::peekCommand(int offset) const
{
    const int index = commandIndex + offset;
    if (index >= 0 && index < commandCount)
        return commands[index];
    return 0;
}

void* Script::getSource() const { return source; }

void Script::setParent(Script* script) { parent = script; }

Script* Script::getParent() const { return parent; }

void Script::unlockScript(int id)
{
    ScriptManager::getInstance()->findScript(id)->setState(State2, PlayerTest::AnyContext);
}

void Script::freezeScript(int id)
{
    ScriptManager::getInstance()->findScript(id)->setState(State1, PlayerTest::AnyContext);
}

void Script::finalize()
{
    rewind();
    setState(State0, PlayerTest::AnyContext);
    Script* parentScript = getParent();
    if (parentScript)
        parentScript->setState(State2, PlayerTest::AnyContext);
    else
        ScriptManager::getInstance()->saveGame();
}

void Script::lockScript(int id)
{
    Script* script = ScriptManager::getInstance()->findScript(id);
    int opcode = script->peekCommand(0)->opcode;
    if ((opcode == SCRIPT_OPCODE(64) || opcode == SCRIPT_OPCODE(105)) && script->source) {
        ScriptManager::displayOnMinimap(script->source, false, true);
        script->unsetScriptObjectAction(script->source, MinimapObject);
        script->source->disable();
        script->unsetScriptObjectAction(script->source, ActiveObject);
        script->source = 0;
        script->unknown72 = 0;
    }
    script->setState(State0, PlayerTest::AnyContext);
}

void Script::executeSubScript(int id, int command)
{
    Script* child = ScriptManager::getInstance()->findScript(id);
    child->setParent(this);
    child->setState(State2, PlayerTest::AnyContext);
    setState(WaitingForChild, PlayerTest::AnyContext);
    if (command != -1)
        child->nextCommand(command);
}

#if defined(__APPLE__)
void Script::execute(int elapsed)
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    while (getState() == State2 && !isEnded()
           && executeCommand(commands[commandIndex], elapsed, -1)) {
        nextCommand(-1);
        events->refresh();
    }
    if (isEnded())
        finalize();
}
#else
void Script::execute(int elapsed)
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    while (getState() == State2 && !isEnded()) {
        if (!executeCommand(commands[commandIndex], elapsed, -1))
            break;
        nextCommand(-1);
        events->refresh();
    }
    if (__builtin_expect(isEnded(), 0))
        finalize();
}
#endif

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../ai/StateMachine.h"
#include "../ai/AIManagerSingleton.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_6() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_6()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_6), &__dso_handle);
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
static void _GLOBAL__I__ZN6Script16s_driveBadPointsE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6Script16s_driveBadPointsE;
static void _GLOBAL__I__ZN6Script16s_driveBadPointsE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if defined(__APPLE__)
static inline void eraseScriptActionNodes(ScriptActionTree* tree, stlp_priv::_Rb_tree_node_base*)
{
    reinterpret_cast<ScriptActionMap*>(tree)->~ScriptActionMap(); // ~_Rb_tree: _M_erase(_M_begin())
}
#else
extern "C" void eraseScriptActionNodes(
    ScriptActionTree*, stlp_priv::_Rb_tree_node_base*)
    __asm__("_ZN9stlp_priv8_Rb_treeIP11LevelObjectSt4lessIS2_ESt4pairIKS2_iENS_10_Select1stIS7_EENS_11_MapTraitsTIS7_EESaIS7_EE8_M_eraseEPNS_18_Rb_tree_node_baseE")
    __attribute__((weak));
#endif

inline void ScriptActionTree::clear()
{
    if (count != 0) {
        eraseScriptActionNodes(this, root);
        stlp_priv::_Rb_tree_node_base* header = WCH_SCRIPT_ACTION_HEADER(*this);
        left = header;
        root = 0;
        right = header;
        count = 0;
    }
}

inline ScriptActionTree::~ScriptActionTree()
{
#if defined(__APPLE__)
    eraseScriptActionNodes(this, root); // libstdc++ ~_Rb_tree: _M_erase(_M_begin())
#else
    clear();
#endif
}

Script::~Script()
{
    if (commands) {
        for (int i = 0; i < commandCount; ++i) {
            ScriptManager::cleanCommand(commands[i]);
            delete commands[i];
        }
        delete[] commands;
    }
}

void Script::clearScriptObjectAction()
{
#if defined(__APPLE__)
    scriptActionMap(objectActions).clear();
#else
    objectActions.clear();
#endif
}

#if defined(__APPLE__)
extern "C" stlp_priv::_Rb_tree_node_base* incrementScriptAction(stlp_priv::_Rb_tree_node_base*)
    __asm__("__ZSt18_Rb_tree_incrementPSt18_Rb_tree_node_base"); // iPad: libstdc++ std::map
#else
extern "C" stlp_priv::_Rb_tree_node_base* incrementScriptAction(stlp_priv::_Rb_tree_node_base*)
    __asm__("_ZN9stlp_priv10_Rb_globalIbE12_M_incrementEPNS_18_Rb_tree_node_baseE")
    __attribute__((weak));
#endif
#if defined(__APPLE__)
extern "C" void scriptManagerSetState(ScriptManager*, int)
    __asm__("__ZN13ScriptManager8setStateENS_5StateE");
#else
extern "C" void scriptManagerSetState(ScriptManager*, int)
    __asm__("_ZN13ScriptManager8setStateENS_5StateE");
#endif
extern "C" float _ZN6Script16s_driveBadPointsE;
#define scriptDriveBadPoints _ZN6Script16s_driveBadPointsE

struct ScriptRewindIterator {
    stlp_priv::_Rb_tree_node_base* _M_node;
    explicit ScriptRewindIterator(stlp_priv::_Rb_tree_node_base* node) : _M_node(node) {}
    bool operator!=(const ScriptRewindIterator& other) const { return _M_node != other._M_node; }
};

struct ScriptActionEntry : stlp_priv::_Rb_tree_node_base {
    LevelObject* first;
    int second;
};

#if defined(__APPLE__)
#define WCH_REWIND_CAMERA_BLEND 0.2f
#else
#define WCH_REWIND_CAMERA_BLEND 0.1f
#endif

void Script::rewind()
{
    if (!isEnded()) {
        Race* race = static_cast<Race*>(ScriptManager::getInstance()->getRace());
        if (race->getState() != 0)
            race->reset();
#if defined(__APPLE__)
        ScriptRewindIterator it(objectActions.left);
        MenuManager::getInstance();
        // Integer compare: keeps the retail operand order (cmp node, end).
        while (reinterpret_cast<unsigned int>(it._M_node) != reinterpret_cast<unsigned int>(WCH_SCRIPT_ACTION_HEADER(objectActions))) {
#else
        ScriptRewindIterator it(objectActions.left);
        MenuManager::getInstance();
        while (ScriptRewindIterator(reinterpret_cast<stlp_priv::_Rb_tree_node_base*>(&objectActions)) != it) {
#endif
            ScriptActionEntry* entry = static_cast<ScriptActionEntry*>(it._M_node);
#if defined(__APPLE__)
            if (entry->second & 1) {
                if (LevelObject::s_type[entry->first->getObjectType()] == 3 && !entry->first->isDead()
                    && entry->first == reinterpret_cast<LevelObject*>(PlayerTest::GetPlayer()->getVehicle())
                    && static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).isInVehicle())
                    reinterpret_cast<unsigned int*>(entry->first)[1] |= 0x400;
                else
                    entry->first->disable();
            }
#else
            if (entry->second & 1) {
                if (LevelObject::s_type[entry->first->getObjectType()] == 3 && !entry->first->isDead()
                    && entry->first == reinterpret_cast<LevelObject*>(PlayerTest::GetPlayer()->getVehicle())) {
                    PlayerTest* player = PlayerTest::GetPlayer();
                    unsigned int driving = player->flags240 & 0x400u;
                    if (driving == 0x400u && static_cast<SavePositionInterface*>(player)->getVehicle())
                        reinterpret_cast<unsigned int*>(entry->first)[1] |= 0x400;
                    else
                        entry->first->disable();
                } else {
                    entry->first->disable();
                }
            }
#endif
            if (entry->second & 2)
                entry->first->showHighlight(-1);
            if (entry->second & 4)
                ScriptManager::displayOnMinimap(entry->first, false, true);
            if (entry->second & 8)
                reinterpret_cast<Shop*>(entry->first)->unlock();
            else if (entry->second & 16)
                reinterpret_cast<Shop*>(entry->first)->lock();
            if (entry->second & 64) {
                WantedLevelManager::getInstance()->unlock();
                WantedLevelManager::getInstance()->restoreWantedLevel();
            }
            if (entry->second & 32) {
                LevelObject* object = entry->first;
#if defined(__APPLE__)
                // iPad block order follows case 5 before case 3.
                switch (LevelObject::s_type[object->getObjectType()]) {
                case 5:
                    reinterpret_cast<NPC*>(object)->tagForKill(false);
                    break;
                case 3:
                    reinterpret_cast<Vehicle*>(object)->tagForKill(false);
                    break;
                }
#else
                switch (LevelObject::s_type[object->getObjectType()]) {
                case 3:
                    reinterpret_cast<Vehicle*>(object)->tagForKill(false);
                    break;
                case 5:
                    reinterpret_cast<NPC*>(object)->tagForKill(false);
                    break;
                }
#endif
            }
            if (entry->second & 128) {
                if (Application::GetInstance()->GetWeaponManager()->getWeaponLimitedTo(PlayerTest::AnyContext) != -1)
                    Application::GetInstance()->GetHudManager()->limitToWeapon(-1);
            }
            if (entry->second & 256)
                Item::removeAllPlacedItems();
            int cinematic = entry->second & 1024;
            if (entry->second & (512 | cinematic)) {
                scriptManagerSetState(ScriptManager::getInstance(), (entry->second & 512) ? 3 : 6);
                CameraManager::getInstance()->setSceneCamera(0);
                LevelObject* vehicle = reinterpret_cast<LevelObject*>(ScriptManager::s_playerTest->getVehicle());
                if (vehicle && vehicle->isEnabled())
                    CameraManager::getInstance()->enterMode(2,
                        reinterpret_cast<LevelObject*>(ScriptManager::s_playerTest->getVehicle()), WCH_REWIND_CAMERA_BLEND, 0);
                else
                    CameraManager::getInstance()->enterMode(0, ScriptManager::s_playerTest, 0.0f, 0);
                CameraManager::getInstance()->setTouchScreenInputs(true);
            }
            it._M_node = incrementScriptAction(it._M_node);
        }
        ScriptManager::getInstance()->taggedCount = 0;
    }
#if defined(__APPLE__)
    scriptActionMap(objectActions).clear();
#else
    clearScriptObjectAction();
#endif
    commandIndex = 0;
    unknown72 = 0;
    source = 0;
    unknown40 = -1;
    if (scriptDriveBadPoints > 0.0f) {
        Application::GetInstance()->GetHudManager()->showSpyGauge(false);
        scriptDriveBadPoints = 0.0f;
    }
}


void Script::setScriptObjectAction(LevelObject* object, eScriptAction action)
{
#if defined(__APPLE__)
    scriptActionMap(objectActions)[object] |= action;
#else
    objectActions[object] |= action;
#endif
}

struct ScriptActionNode : stlp_priv::_Rb_tree_node_base {
    LevelObject* first;
    int second;
};

extern "C" unsigned int eraseUniqueScriptAction(
    ScriptActionTree*, LevelObject* const&)
    __asm__("_ZN9stlp_priv8_Rb_treeIP11LevelObjectSt4lessIS2_ESt4pairIKS2_iENS_10_Select1stIS7_EENS_11_MapTraitsTIS7_EESaIS7_EE12erase_uniqueERS6_")
    __attribute__((weak));

#if !defined(__APPLE__)
static inline stlp_priv::_Rb_tree_node_base* findScriptAction(
    const ScriptActionTree& tree, LevelObject* const& key)
{
    stlp_priv::_Rb_tree_node_base* header =
        reinterpret_cast<stlp_priv::_Rb_tree_node_base*>(const_cast<unsigned char*>(&tree.headerColor));
    stlp_priv::_Rb_tree_node_base* y = header;
    stlp_priv::_Rb_tree_node_base* x = tree.root;
    while (x != 0)
        if (!(static_cast<ScriptActionNode*>(x)->first < key))
            y = x, x = x->_M_left;
        else
            x = x->_M_right;
    if (header != y) {
        if (key < static_cast<ScriptActionNode*>(y)->first)
            y = header;
    }
    return y;
}
#endif

struct ScriptActionIterator {
    stlp_priv::_Rb_tree_node_base* _M_node;
    explicit ScriptActionIterator(stlp_priv::_Rb_tree_node_base* node) : _M_node(node) {}
    bool operator!=(const ScriptActionIterator& other) const { return _M_node != other._M_node; }
};

#if defined(__APPLE__)
void Script::unsetScriptObjectAction(LevelObject* object, eScriptAction action)
{
    ScriptActionMap& actions = scriptActionMap(objectActions);
    ScriptActionMap::iterator it = actions.find(object);
    if (it != actions.end()) {
        actions[object] &= ~action;
        if (actions[object] == 0)
            actions.erase(object);
    }
}
#else
void Script::unsetScriptObjectAction(LevelObject* object, eScriptAction action)
{
    ScriptActionIterator it(findScriptAction(objectActions, object));
    if (it != ScriptActionIterator(WCH_SCRIPT_ACTION_HEADER(objectActions))) {
        objectActions[object] &= ~action;
        if (objectActions[object] == 0)
            eraseUniqueScriptAction(&objectActions, object);
    }
}
#endif

void Script::setState(State newState, PlayerTest::eContext newContext)
{
    state = newState;
    if (newState != State2)
        return;
    if (newContext == PlayerTest::AnyContext)
        newContext = PlayerTest::GetPlayer()->context;
    else if (newContext != PlayerTest::GetPlayer()->context)
        state = State1;
    context = newContext;
}

#if defined(__APPLE__)
bool Script::nextCommand(int index)
{
    if (index == -1) {
        if (commandIndex < commandCount) {
            ScriptManager::getInstance()->printCommand(*commands[commandIndex]);
            ++commandIndex;
            unknown72 = 0;
            source = 0;
        }
        return commandIndex < commandCount;
    }

    ScriptManager* manager = ScriptManager::getInstance();
    manager->skipBlockingCommands();
    EventManager* events = Application::GetInstance()->GetEventManager();
    while (!isEnded() && getState() == State2 && commands[commandIndex]->opcode != index
           && !(static_cast<Mission*>(manager->getMission())->getState() == 0 &&
                (commands[commandIndex]->opcode == 69 || commands[commandIndex]->opcode == 110))) {
        executeCommand(commands[commandIndex], 0, index);
        events->refresh();
        nextCommand(-1);
    }
    ScriptManager::getInstance()->resumeBlockingCommands();
    if (isEnded())
        finalize();
    return commands[commandIndex]->opcode == index;
}
#else
bool Script::nextCommand(int index)
{
    if (index == -1) {
        if (commandIndex < commandCount) {
            ScriptManager::getInstance()->printCommand(*commands[commandIndex]);
            ++commandIndex;
            unknown72 = 0;
            source = 0;
        }
        return commandIndex < commandCount;
    }

    ScriptManager* manager = ScriptManager::getInstance();
    manager->skipBlockingCommands();
    EventManager* events = Application::GetInstance()->GetEventManager();
    while (!isEnded() && __builtin_expect(getState() == State2, 1) && commands[commandIndex]->opcode != index) {
        if (static_cast<Mission*>(manager->getMission())->getState() == 0 &&
            (commands[commandIndex]->opcode == 64 || commands[commandIndex]->opcode == 105))
            break;
        executeCommand(commands[commandIndex], 0, index);
        events->refresh();
        nextCommand(-1);
    }
    ScriptManager::getInstance()->resumeBlockingCommands();
    if (isEnded())
        finalize();
    return commands[commandIndex]->opcode == index;
}
#endif

// ---- executeCommand port (w3zdt): file-local script payload records ----
// Existing native script payload records, extracted without field or Read changes.
class DataStream;
namespace Structs {
struct WaitWantedLevel {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitStolen {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitShot {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitPathEnded {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitKilled {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitForStop {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitForLock {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitCheckpoint {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitCheckpointCar : WaitCheckpoint {
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct Wait {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct UnlockShop {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct UnlockScript {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct TagForKill {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct StopSfx {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct StopObject {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct StopMusic {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct StartRace {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetWantedLevel {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetPhotoTarget {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetMe {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetDecal {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct Release {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct RaiseWantedLevel {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct PlaySfx {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct PlayScript {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct PlayMusic {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};


struct MissionObjective {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct LockShop {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct LockScript {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct LimitToWeapon {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct KillNPC {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct HudHighlight {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct GiveWeapon {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct FlagAsInRace {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct FadeOut {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct FadeIn {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct DropWantedLevel {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct Disable {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct DestroyCar {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct DebugScript {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct CamDefault {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct BeQuick {
    int opcode;
    int argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetUsUpTheBomb : BeQuick {
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct AttackAsGood {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct AttackAsBad {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorStopFollow {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorLoopPath {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorGetOut {
    int opcode;
    char* argument;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitIfNotPhotographed {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct WaitEscape {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct VehicleChasePlayer {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct StayWithin {
    int opcode;
    char* argument1;
    int argument2;
    int argument3;
    void Read(DataStream& stream) __attribute__((used));
};

struct SpyTarget {
    int opcode;
    char* argument1;
    int argument2;
    int argument3;
    void Read(DataStream& stream) __attribute__((used));
};

struct ShowTutorial {
    int opcode;
    int argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetAnimSpeed {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetAnim2 {
    int opcode;
    char* argument1;
    char* argument2;
    char* argument3;
    void Read(DataStream& stream) __attribute__((used));
};

struct SetAnim {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ProtectNPC {
    int opcode;
    int argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ProtectCar {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct PlaceItem {
    int opcode;
    int argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct PhotographQuickly {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct NPCWeapon {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct MoveTo {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct Enable {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct Dialog {
    int opcode;
    int argument1;
    int argument2;
    int argument3;
    void Read(DataStream& stream) __attribute__((used));
};

struct CarSetSpeed {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct CarSetPath {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct CarDriveTo {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct CamSet {
    int opcode;
    char* argument1;
    int argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct AddRacer {
    int opcode;
    char* argument1;
    int argument2;
    char* argument3;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorWalkTo {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorWalkPath {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorRunTo {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorRunPath {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorGetIn {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorFollow {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};

struct ActorAttack {
    int opcode;
    char* argument1;
    char* argument2;
    void Read(DataStream& stream) __attribute__((used));
};
} // namespace Structs

#include "../missions/IMissionCondition.h"
#include "../missions/../core/GameEvents.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionStayBetween : public IMissionCondition, public IEventReceiver {
public:
#if defined(__APPLE__)
    // iPad: a second object (stored, unused here) precedes the two distances.
    MissionConditionStayBetween(LevelObject* target, LevelObject* other, float maxDistance, float minDistance);
#else
    MissionConditionStayBetween(LevelObject* target, float maxDistance, float minDistance);
#endif
    virtual ~MissionConditionStayBetween();
    virtual bool evaluate(int elapsed);
    virtual void draw();
    virtual void onEvent(const IEvent* event, const EventManager* manager);

private:
    LevelObject* target;
#if defined(__APPLE__)
    LevelObject* other;
#endif
    float maxDistance;
    float minDistance;
    bool targetEventReceived;
};

#include "../missions/MissionConditionBeQuick.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionSetUsUpTheBomb : public MissionConditionBeQuick {
public:
    MissionConditionSetUsUpTheBomb(int duration, Vehicle* target);
    virtual ~MissionConditionSetUsUpTheBomb();
    virtual bool evaluate(int elapsed);
    virtual void draw();

private:
    Vehicle* target;
};

#include "../missions/IMissionCondition.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionDriveWell : public IMissionCondition {
public:
    explicit MissionConditionDriveWell(Vehicle* vehicle);
    virtual ~MissionConditionDriveWell();
    virtual bool evaluate(int elapsed);
    virtual void draw();

private:
    Vehicle* vehicle;
    int vehicleHealth;
    int wantedLevel;
    float remainingScore;
    float speedPenalty;
    float jumpPenalty;
    float driftPenalty;
    float wantedOvertimePenalty;
};

#include "../missions/IMissionCondition.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionStayWithin : public IMissionCondition {
public:
    MissionConditionStayWithin(LevelObject* target, int distance, int timeLimit);
    virtual ~MissionConditionStayWithin();
    virtual bool evaluate(int elapsed);
    virtual void draw();

private:
    LevelObject* target;
    int distanceSquared;
    int timer;
    int timerLimit;
    int timeLimit;
};

#include "../missions/IMissionCondition.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionProtectCar : public IMissionCondition {
public:
    MissionConditionProtectCar(Vehicle* target, int failureCause);
    virtual ~MissionConditionProtectCar();
    virtual bool evaluate(int elapsed);
    virtual void draw();
    virtual int cause() const;

private:
    Vehicle* target;
    int failureCause;
};

#include "../missions/IMissionCondition.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionProtectNPC : public IMissionCondition {
public:
    MissionConditionProtectNPC(NPC* target, int failureCause);
    virtual ~MissionConditionProtectNPC();
    virtual bool evaluate(int elapsed);
    virtual void draw();
    virtual int cause() const;

private:
    NPC* target;
    int failureCause;
};

#include "../missions/IMissionCondition.h"
class LevelObject;
class Vehicle;
class NPC;
class MissionConditionPhotographQuickly : public IMissionCondition {
public:
    MissionConditionPhotographQuickly(LevelObject* target, int duration);
    virtual ~MissionConditionPhotographQuickly();
    virtual bool evaluate(int elapsed);
    virtual void draw();

private:
    int duration;
    bool photographed;
    LevelObject* target;
};


#include "../ai/NPC.h"
#include "../vehicles/Vehicle.h"
#include "../audio/SoundManager.h"
#include "../meta/Item.h"
#include "../combat/WeaponManager.h"
#include "../meta/Race.h"
#include "../meta/Factions.h"
#include "../meta/Achievements.h"
#include "../persistence/StringManager.h"
#include "../world/GameObjectManager.h"
#include "../world/Path.h"
#include "../ui/Shop.h"
#include "../ui/MenuState.h"
#include "../core/CameraManager.h"
#include "../core/SceneCamera.h"
#include "../core/Lock.h"
#include "../rendering/GS3DStuff.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../hud/SpyGauge.h"
#include "../hud/Gauge.h"
#include "../missions/Mission.h"
#include "../missions/Checkpoint.h"
#include "../characters/PhysicAttributes.h"
#include "../characters/NPCDespawnEvent.h"
#include "../input/CControlManager.h"
extern "C" int strcmp(const char*,const char*);
extern "C" long lrand48();
extern "C" void _ZN12EvNPCDespawnD1Ev(void*) __attribute__((weak));
class GSBlockingTutorial;
template<> GSBlockingTutorial* StateMachine::pushState<GSBlockingTutorial>() __attribute__((weak));
static const char scriptCountdownFormat[] WCH_SECTION(".rodata.script_execute_literal1") = "%d";
static const char scriptTutorial[] WCH_SECTION(".rodata.script_execute_literal2") = "Tutorial";
static const char scriptCreditDance[] WCH_SECTION(".rodata.script_execute_literal3") = "credit_dance";
static const char scriptLiteral3[] WCH_SECTION(".rodata.script_execute_literal4") = "Health penalty: %.02f)\n";
static const char scriptLiteral4[] WCH_SECTION(".rodata.script_execute_literal5") = "Run-over pedestrian penalty: %.02f)\n";
static const char scriptLiteral5[] WCH_SECTION(".rodata.script_execute_literal6") = "Wanted level penalty (gain): %.02f\n";
static const char scriptLiteral6[] WCH_SECTION(".rodata.script_execute_literal7") = "Jump penalty: %.02f\n";
static const char scriptLiteral7[] WCH_SECTION(".rodata.script_execute_literal8") = "Speed penalty: %.02f\n";
static const char scriptLiteral8[] WCH_SECTION(".rodata.script_execute_literal9") = "Wanted level penalty (OT): %.02f\n";
static const char scriptLiteral9[] WCH_SECTION(".rodata.script_execute_literal10") = "Drift penalty: %.02f\n";


// File-local layout views of fields the current headers keep private (offsets from those headers).
struct LevelObjectFieldView {
    unsigned char pad0[4];
    unsigned int unknown4;
    unsigned char pad1[12];
    irr::scene::ISceneNode* unknown20;
};
struct CharacterFieldView {
#if defined(__APPLE__)
    unsigned char ipadPrefix[24]; // the iPad object is 24 bytes longer before these fields
#endif
    unsigned char pad0[220];
    int health;
    unsigned char pad1[12];
    unsigned int movementFlags;
    unsigned char pad2[24];
    LevelObject* unknown264;
};
struct NPCFieldView {
#if defined(__APPLE__)
    unsigned char ipadPrefix[24]; // the iPad object is 24 bytes longer before these fields
#endif
    unsigned char pad0[320];
    unsigned int unknown320;
    unsigned char pad1[32];
    unsigned int flags356;
    irr::core::vector3d<float> searchOrigin;
    unsigned char pad2[52];
    int faction;
    unsigned int category428;
};
struct VehicleFieldView {
#if defined(__APPLE__)
    unsigned char ipadPrefix[20]; // the iPad object is 20 bytes longer before these fields
#endif
    unsigned char pad0[140];
    LevelObject* aiTarget;
    unsigned char pad1[44];
    float unknown188;
    unsigned char pad2[48];
    int unknown240;
    unsigned char pad3[100];
#if defined(__APPLE__)
    unsigned char ipadGap344[4]; // iPad: flags344 and later fields sit 4 bytes further on
#endif
    unsigned int flags344;
    unsigned char pad4[73];
    unsigned char explosionFlag;
    unsigned char pad5[84];
    bool unknown506;
    bool unknown507;
    bool unknown508;
    bool unknown509;
    unsigned char pad6[1];
    unsigned char unknown511;
    unsigned char pad7[136];
    float skidAmount;
    unsigned char pad8[124];
    float unknown776;
    unsigned char pad9[121];
    bool explosionFinished;
};
struct CheckpointFieldView {
#if defined(__APPLE__)
    unsigned char ipadPrefix[20]; // the iPad object is 20 bytes longer before these fields
#endif
    unsigned char pad0[88];
    int unknown88;
    int unknown92;
    bool unknown96;
};
struct MenuManagerFieldView {
#if defined(__APPLE__)
    unsigned char pad0[428]; // iPad: the field is 12 bytes further on
#else
    unsigned char pad0[416];
#endif
    int unknown416;
};
#define WCH_VIEW(Class, object) reinterpret_cast<Class##FieldView*>(object)
#if defined(__APPLE__)
// iPad: the category is read through an accessor call, which keeps the && short-circuit.
static inline unsigned int wchNpcCategory(NPC* npc) { return WCH_VIEW(NPC,npc)->category428; }
#endif
#if defined(__APPLE__)
extern "C" int rand();
// iPad 0x5c82c: the chase-flag setter is Vehicle::setChasing, weak and out of line.
#endif
// Script action bits beyond the two the header names (macros: no storage is emitted).
#define Flag2 static_cast<Script::eScriptAction>(2)
#define Flag8 static_cast<Script::eScriptAction>(8)
#define Flag16 static_cast<Script::eScriptAction>(16)
#define Flag32 static_cast<Script::eScriptAction>(32)
#define Flag64 static_cast<Script::eScriptAction>(64)
#define Flag128 static_cast<Script::eScriptAction>(128)
#define Flag256 static_cast<Script::eScriptAction>(256)
#define Flag512 static_cast<Script::eScriptAction>(512)
#define Flag1024 static_cast<Script::eScriptAction>(1024)
// Script drive-badly statics (defined with the retail Script globals).
extern "C" Vehicle* _ZN6Script17s_driveBadVehicleE;
extern "C" float _ZN6Script20s_driveBadLastHealthE;
extern "C" float _ZN6Script21s_driveBadPointsSpeedE;
extern "C" float _ZN6Script23s_driveBadPointsJumpingE;
extern "C" float _ZN6Script24s_driveBadPointsDriftingE;
extern "C" float _ZN6Script27s_driveBadPointsWantedLevelE;
extern "C" int _ZN6Script25s_driveBadLastWantedLevelE;
#define s_driveBadPoints scriptDriveBadPoints
// NPC members that the header keeps private.
extern "C" void _ZN3NPC9SetWeaponEi(NPC*, int);
extern "C" void _ZN3NPC11equipWeaponEbb(NPC*, bool, bool);

// ScriptManager/MenuManager members absent from the current headers.
extern "C" bool _ZN13ScriptManager7debugOnE;
extern "C" void _ZN11MenuManager15hideDialogArrowEv(MenuManager*);
extern "C" void _ZN11MenuManager15showDialogArrowEv(MenuManager*);
extern "C" int _ZNK11MenuManager9getTextIdENS_5eTextE(const MenuManager*, MenuManager::eText);

#if defined(__APPLE__)
namespace Structs {
// iPad-only payload records (opcodes 22, 44 and 47); the names describe the layout.
struct IPadObjectCommand { int opcode; char* argument; };
struct IPadTintIn { int opcode; unsigned int argument1; int argument2; };
struct IPadIntCommand { int opcode; int argument; };
struct IPadSpyTarget { int opcode; char* argument1; char* argument2; int argument3; int argument4; };
}
// The byte opcode 22 clears in the object it names.
struct IPadObjectFieldView { unsigned char pad0[328]; bool unknown328; };
// iPad 1.0.0 (0x5c570): whether the object's highlight node is shown
// (defined after Script::execute, as in the retail file).
bool scriptIsHighlightVisible(LevelObject* object);
// iPad 1.0.0 (0x58514): five more opcodes (22, 44-47), the rest renumbered
// (+1 from 22, +5 from 43), and the cases in the iPad source order.
bool Script::executeCommand(const Structs::ScriptCommand* command,int elapsed,int argument)
{
    // Case order is part of the match: reload1.c allocate_reload_reg rotates spill registers in insn
    // (= case source) order, so the order below reproduces the retail scratch-register choices.
    // Wanted-level clamps: __builtin_expect is a no-code block-layout hint; writing the >5 arm last
    // lets crossjumping share the single unknown8 store like the retail join.
    typedef irr::core::vector3d<float> V;
    ScriptManager::getInstance()->ipadUnknown109=false;
    switch(command->opcode) {
    case 0: {
        const Structs::SetMe& cmd=*reinterpret_cast<const Structs::SetMe*>(command);
ScriptManager::s_me=ScriptManager::findObject(cmd.argument,false); return true;
    }
    case 62: {
        const Structs::Wait& cmd=*reinterpret_cast<const Structs::Wait*>(command);
if(unknown40==-1) unknown40=ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:cmd.argument;
else unknown40-=elapsed;
if(unknown40<0 || ScriptManager::getInstance()->areBlockingCommandsSkipped()) unknown40=-1;
return unknown40==-1;
    }
    case 5: {
        const Structs::WaitForStop& cmd=*reinterpret_cast<const Structs::WaitForStop*>(command);
if(!source) source=ScriptManager::findObject(cmd.argument,false);
if(source==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
 return !(ScriptManager::s_playerTest->flags240&0xfe) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
}
switch(LevelObject::s_type[source->getObjectType()]) {
case 1: return (!(WCH_VIEW(Character,static_cast<Character*>(source))->movementFlags&0xfe)) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
case 5: return (WCH_VIEW(NPC,static_cast<NPC*>(source))->flags356&0x4000) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
case 2: case 3: return (source->GetSpeed()==0.0f) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
}
return true;
    }
    case 6: {
        const Structs::SetAnim& cmd=*reinterpret_cast<const Structs::SetAnim*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
const char* name=cmd.argument1;
if (strcmp(name,scriptCreditDance)==0) object->setAnimation(name,1,true,true,false);
else object->setAnimation(name,1,true,false,false);
return true;
    }
    case 106: {
        const Structs::WaitEscape& cmd=*reinterpret_cast<const Structs::WaitEscape*>(command);
LevelObject* original=ScriptManager::findObject(cmd.argument1,false);int minimum=cmd.argument2;LevelObject* target=original;
if(LevelObject::s_type[original->getObjectType()]==5 && (!original->isEnabled() || static_cast<Character*>(original)->isInVehicle()))
 target=static_cast<Character*>(original)->getVehicle();
if(!scriptIsHighlightVisible(original)) {
 if(LevelObject::s_type[original->getObjectType()]==5) {original->showHighlight(0);Vehicle* const car=static_cast<Character*>(original)->getVehicle();if(car){car->showHighlight(0);setScriptObjectAction(car,Flag2);}}
 else original->showHighlight(-1);
 ScriptManager::displayOnMinimap(original,true,true);setScriptObjectAction(original,Flag2);setScriptObjectAction(original,MinimapObject);
}
float distance;
if(static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).isInVehicle()) distance=PlayerTest::GetPlayer()->getVehicle()->GetPosition().getDistanceFrom(target->GetPosition());
else distance=PlayerTest::GetPlayer()->GetPosition().getDistanceFrom(target->GetPosition());
if(target->isEnabled()) {
 int type=LevelObject::s_type[target->getObjectType()];
 if(type==5) goto dead106; if(type==3) {dead106: if(target->isDead()) goto done106;}
 if(!(distance>=minimum) && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) return false;
}
done106:
original->showHighlight(-1);
if(LevelObject::s_type[original->getObjectType()]==5) {Vehicle* const car=static_cast<Character*>(original)->getVehicle();if(car){car->showHighlight(-1);unsetScriptObjectAction(car,Flag2);}}
ScriptManager::displayOnMinimap(original,false,true);unsetScriptObjectAction(original,ActiveObject);unsetScriptObjectAction(original,Flag2);unsetScriptObjectAction(original,MinimapObject);return true;
    }
    case 110:
    case 69: {
        const Structs::WaitCheckpoint* cmd=reinterpret_cast<const Structs::WaitCheckpoint*>(command);
if(!source) {
 source=ScriptManager::findObject(cmd->argument,false);
 if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
  source->enable();int type=LevelObject::s_type[source->getObjectType()];
  if(type==5) {NPC* npc=static_cast<NPC*>(source);if(wchNpcCategory(npc)!=0xffffffffu && wchNpcCategory(npc)!=6)AIManager::getInstance()->addAI(static_cast<NPC*>(source),static_cast<gameloft::ai::StateID>(0));}
  else if(type==3) {if(WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->unknown240!=-1)AIManager::getInstance()->addAI(static_cast<Vehicle*>(source),static_cast<gameloft::ai::StateID>(0));}
  else if(type==13)static_cast<Shop*>(source)->trigger(false);
  setScriptObjectAction(source,ActiveObject);
 }
}
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 // iPad: the blocked flag is tested in its own block, which jump threading copies to the end with the enable test (retail block order).
 bool blocked=false;if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState()==0) blocked=true; else if(ScriptManager::getInstance()->isInCinematic()) blocked=true;
 if(blocked) return false;
 if(source->isEnabled() && LevelObject::s_type[source->getObjectType()]!=13) {source->disable();ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,MinimapObject);unsetScriptObjectAction(source,ActiveObject);}
 ScriptManager::moveObject(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())),source);ScriptManager::getInstance()->unknown100=-1;return true;
}
LevelObject* playerObject=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(ScriptManager::s_playerTest));
if(static_cast<SavePositionInterface&>(*ScriptManager::s_playerTest).isInVehicle()) playerObject=ScriptManager::s_playerTest->getVehicle();
const float distance=playerObject->GetPosition().getDistanceFrom(source->GetPosition());
bool done;
if(LevelObject::s_type[source->getObjectType()]==13) {
 static_cast<Shop*>(source)->unlock();setScriptObjectAction(source,Flag16);
 done=static_cast<Shop*>(source)->triggered() || ScriptManager::getInstance()->areBlockingCommandsSkipped();
} else {
 const int metatype=source->GetMetatype();
 const bool inside=distance<static_cast<Checkpoint*>(source)->getRadius();
 // Declaration order (message before requirements) gives retail's register and stack slot.
 int message=-1;bool requirements=true;bool showMarker;
 switch(metatype) {
 case 23:
  {const bool inVehicle=static_cast<SavePositionInterface&>(*ScriptManager::s_playerTest).isInVehicle();
  if(command->opcode==110) {
   // unknown72 holds a LevelObject*; reading it as one keeps retail's second load and test.
   if(!reinterpret_cast<LevelObject*&>(unknown72))reinterpret_cast<LevelObject*&>(unknown72)=ScriptManager::findObject(reinterpret_cast<const Structs::WaitCheckpointCar*>(command)->argument2,false);
   LevelObject* const car=reinterpret_cast<LevelObject*&>(unknown72);
   if(car) {
    if(inVehicle && playerObject==car) {requirements=true;
     car->showHighlight(-1);ScriptManager::displayOnMinimap(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),false,true);unsetScriptObjectAction(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),Flag2);unsetScriptObjectAction(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),MinimapObject);
     if(!source->isEnabled()) {
      source->enable();int type=LevelObject::s_type[source->getObjectType()];
      if(type==5) {NPC* npc=static_cast<NPC*>(source);if(wchNpcCategory(npc)!=0xffffffffu && wchNpcCategory(npc)!=6)AIManager::getInstance()->addAI(static_cast<NPC*>(source),static_cast<gameloft::ai::StateID>(0));}
      else if(type==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->unknown240!=-1)AIManager::getInstance()->addAI(static_cast<Vehicle*>(source),static_cast<gameloft::ai::StateID>(0));
     }
    } else {requirements=false;
     car->showHighlight(1);ScriptManager::displayOnMinimap(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),true,true);setScriptObjectAction(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),Flag2);setScriptObjectAction(static_cast<LevelObject*>(reinterpret_cast<void*>(unknown72)),MinimapObject);
     if(source->isEnabled())source->disable();
    }
   } else requirements=inVehicle;
  } else requirements=inVehicle;}
  if(!requirements) {
   // The text assignment sits third among the exits: that order gives retail's registers for `message`.
   if(inside) goto inside69;
   if(command->opcode!=110) goto unmet69;
   if(ScriptManager::s_playerTest->getVehicle()) goto unmet69;
   goto objective69;
   inside69: message=0x3023;goto unmet69;
   objective69: if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()==0x3060) goto unmet69;
   ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();ScriptManager::getInstance()->missionObjective(0x3060,inside);
  unmet69: requirements=false;break;}
 if(command->opcode!=110) goto default69; if(ScriptManager::getInstance()->unknown100!=-1 && static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=ScriptManager::getInstance()->unknown100) {ScriptManager::getInstance()->missionObjective(ScriptManager::getInstance()->unknown100,false); goto default69;}
  break;
 case 34:
  requirements=!static_cast<SavePositionInterface&>(*ScriptManager::s_playerTest).isInVehicle();
  if(!requirements && inside) message=0x3024;
  break;
 default: goto default69;
 }
 // Tested as a function pointer: GCC threads this test one pass later, which puts the failed-requirement block where retail has it.
 {void (*const state)()=reinterpret_cast<void (*)()>(static_cast<int>(requirements));if(state!=0) goto req69b; goto notmet69;}
 // bit<2u is always true; it folds late, which keeps this block separate as in retail.
 default69: {const unsigned int bit=inside;requirements=bit<2u;message=-1;}
 req69b: if(inside) goto yes69;
 notmet69: if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {yes69: done=true;} else done=false;
 if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 // minimum is declared before maximum for retail's registers.
  if(done) {const int minimum=WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown88;const int maximum=WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown92;const int wanted=WantedLevelManager::getInstance()->unknown8;
 // Two flags make GCC copy the refused path to the function end, as retail does.
 const bool accepted=(maximum==-1 || maximum>=wanted) && (minimum==-1 || minimum<=wanted);const bool refused=!accepted;
 if(refused) {if(minimum>wanted) message=0x3022; else if(maximum<wanted) message=0x3021;} else {showMarker=false;goto marker69;}}
  showMarker=true;
 } else {showMarker=!done;if(!done) goto tail69;goto marker69;}
 tail69:
 if(command->opcode==110 && !requirements) {unsetScriptObjectAction(source,MinimapObject);ScriptManager::displayOnMinimap(source,requirements,true);goto fail69;}
 done=false;
 marker69:
 if(showMarker)setScriptObjectAction(source,MinimapObject);
 ScriptManager::displayOnMinimap(source,showMarker,true);
 if(!done) goto fail69;
 if(WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown96) ScriptManager::s_playerTest->Stop();
 if(LevelObject::s_type[source->getObjectType()]!=13) {source->disable();unsetScriptObjectAction(source,ActiveObject);}
 ScriptManager::getInstance()->message(-1);
 goto end69;
 fail69:
 if(message!=-1)ScriptManager::getInstance()->message(message);
 done=false;
 end69: ;
}
if(done) {
ScriptManager::getInstance()->unknown100=-1;ScriptManager::s_playerTest->unknown368=0;ScriptManager::s_playerTest->unknown312=0;ScriptManager::s_playerTest->flags240&=~0x1000;
if(ScriptManager::s_playerTest->unknown372<5) ScriptManager::s_playerTest->unknown372=0;
else if(ScriptManager::s_playerTest->unknown372!=5) ScriptManager::s_playerTest->stopDriving(playertest::PlayerCarState::MovingOut,true);
}
return69:
return done;
    }
    case 111: {
        const Structs::DestroyCar& cmd=*reinterpret_cast<const Structs::DestroyCar*>(command);
static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument,false))->explode();return true;
    }
    case 112: {
        const Structs::KillNPC& cmd=*reinterpret_cast<const Structs::KillNPC*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument,false)))->health=0;return true;
    }
    case 113: {
        const Structs::WaitForLock& cmd=*reinterpret_cast<const Structs::WaitForLock*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
if(Lock::getInstance()->target==source || ScriptManager::getInstance()->areBlockingCommandsSkipped() || source->isDead()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
 source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);return false;
    }
    case 1: {
        const Structs::PlayScript& cmd=*reinterpret_cast<const Structs::PlayScript*>(command);
executeSubScript(cmd.argument,argument); return true;
    }
    case 90: {
        const Structs::TagForKill& cmd=*reinterpret_cast<const Structs::TagForKill*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);int type=LevelObject::s_type[object->getObjectType()];
// iPad: the tagged flag is tested in its own block, which jump threading copies to the end with the tail (retail block order).
bool tagged=false;switch(type) {case 5: static_cast<NPC*>(object)->tagForKill(true); tagged=true; goto tagCheck90; case 3: static_cast<Vehicle*>(object)->tagForKill(true); tagged=true; default: tagCheck90: if(!tagged) return true;}
++ScriptManager::getInstance()->taggedCount;setScriptObjectAction(object,Flag32);return true;
    }
    case 94: {
        const Structs::WaitStolen& cmd=*reinterpret_cast<const Structs::WaitStolen*>(command);
bool done=(ScriptManager::s_playerTest->getVehicle() && ScriptManager::s_playerTest->getVehicle()->getName() && !strcmp(ScriptManager::s_playerTest->getVehicle()->getName(),cmd.argument)) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!source) {source=ScriptManager::findObject(cmd.argument,false);if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) ScriptManager::moveObject(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())),source);}
source->showHighlight(!done?1:-1);ScriptManager::displayOnMinimap(source,!done,true);
if(LevelObject::s_type[source->getObjectType()]==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->explosionFlag) ScriptManager::getInstance()->missionFail();
if(!done) {setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);}else{unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);}return done;
    }
    case 91: {
 if(!source) {
 s_driveBadPoints=1000.0f;_ZN6Script17s_driveBadVehicleE=PlayerTest::GetPlayer()->getVehicle();source=_ZN6Script17s_driveBadVehicleE;if(!_ZN6Script17s_driveBadVehicleE)return false;
 _ZN6Script20s_driveBadLastHealthE=_ZN6Script17s_driveBadVehicleE->getHealth();_ZN6Script21s_driveBadPointsSpeedE=0.0f;_ZN6Script23s_driveBadPointsJumpingE=0.0f;
 _ZN6Script25s_driveBadLastWantedLevelE=WantedLevelManager::getInstance()->unknown8;Application::GetInstance()->GetHudManager()->showSpyGauge(true);
 ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();
} wc_j1:;
if(_ZN6Script17s_driveBadVehicleE) {
 CHudManager* hud=Application::GetInstance()->GetHudManager();
 // iPad: the not-driving branch comes first (retail block order).
 if(ScriptManager::s_playerTest->getVehicle()!=_ZN6Script17s_driveBadVehicleE) {
  if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=0x3060) {
  ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();ScriptManager::getInstance()->missionObjective(0x3060,false);
  ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,true,true);_ZN6Script17s_driveBadVehicleE->showHighlight(1);ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,true,true);setScriptObjectAction(_ZN6Script17s_driveBadVehicleE,MinimapObject);hud->showSpyGauge(false);
  }
 } else {
  if(ScriptManager::s_playerTest->getVehicle()!=_ZN6Script17s_driveBadVehicleE) return false;
  if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=ScriptManager::getInstance()->unknown100) {
   ScriptManager::getInstance()->missionObjective(ScriptManager::getInstance()->unknown100,false);_ZN6Script17s_driveBadVehicleE->showHighlight(-1);ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,false,true);unsetScriptObjectAction(_ZN6Script17s_driveBadVehicleE,MinimapObject);hud->showSpyGauge(true);_ZN6Script20s_driveBadLastHealthE=_ZN6Script17s_driveBadVehicleE->getHealth();
  }
    const float health = _ZN6Script17s_driveBadVehicleE->getHealth();
    if (health != _ZN6Script20s_driveBadLastHealthE) {
        if (health < _ZN6Script20s_driveBadLastHealthE) {
            const float penalty = (_ZN6Script20s_driveBadLastHealthE - health) * 5;
            if (penalty > 0.0f) {
                printf(scriptLiteral3, penalty);
                s_driveBadPoints -= penalty;
            }
        }
        _ZN6Script20s_driveBadLastHealthE = health;
    }

    if (WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown511 & 2) {
        WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown511 &= ~2;
        printf(scriptLiteral4, 20.0);
        s_driveBadPoints -= 20.0f;
    }

    if (_ZN6Script17s_driveBadVehicleE->GetSpeed() > 75.0f) {
        const float penalty = (elapsed * 25) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script21s_driveBadPointsSpeedE += penalty;
            s_driveBadPoints -= penalty;
        }
    } else if (_ZN6Script21s_driveBadPointsSpeedE > 0.0f) {
        printf(scriptLiteral7, _ZN6Script21s_driveBadPointsSpeedE);
        _ZN6Script21s_driveBadPointsSpeedE = 0.0f;
    }

    bool airborne=!WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown506 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown507 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown508 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown509;
    if(airborne) {
        const float penalty = (elapsed * 50) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script23s_driveBadPointsJumpingE += penalty;
            s_driveBadPoints -= penalty;
        }
    }
    if (!airborne && _ZN6Script23s_driveBadPointsJumpingE > 0.0f) {
        printf(scriptLiteral6, _ZN6Script23s_driveBadPointsJumpingE);
        _ZN6Script23s_driveBadPointsJumpingE = 0.0f;
    }

     if (WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->skidAmount > 0.0f) {
        const float penalty = (elapsed * 50) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script24s_driveBadPointsDriftingE += penalty;
            s_driveBadPoints -= penalty;
        }
    } else if (_ZN6Script24s_driveBadPointsDriftingE > 0.0f) {
        printf(scriptLiteral9, _ZN6Script24s_driveBadPointsDriftingE);
        _ZN6Script24s_driveBadPointsDriftingE = 0.0f;
    } inj16:;

    const int currentWantedLevel = WantedLevelManager::getInstance()->unknown8;
    if (currentWantedLevel) {
        const float scaledElapsed = elapsed * 10;
        const float penalty = scaledElapsed / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script27s_driveBadPointsWantedLevelE += penalty;
            s_driveBadPoints += scaledElapsed / -1000.0f;
        }
    } else if (_ZN6Script27s_driveBadPointsWantedLevelE > 0.0f) {
        printf(scriptLiteral8, _ZN6Script27s_driveBadPointsWantedLevelE);
        _ZN6Script27s_driveBadPointsWantedLevelE = 0.0f;
    }

    const int previousWantedLevel = _ZN6Script25s_driveBadLastWantedLevelE;
    if (currentWantedLevel != previousWantedLevel) {
        if (currentWantedLevel > previousWantedLevel) {
            const float penalty = (currentWantedLevel - previousWantedLevel) * 100;
            if (penalty > 0.0f) {
                printf(scriptLiteral5, penalty);
                s_driveBadPoints -= penalty;
            }
        }
        _ZN6Script25s_driveBadLastWantedLevelE = currentWantedLevel;
    }


  if(s_driveBadPoints<0.0f)s_driveBadPoints=0.0f;hud->spyGauge->setPercentage(s_driveBadPoints/1000.0f);
  if((!airborne && s_driveBadPoints<=0.0f) || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {hud->showSpyGauge(false);ScriptManager::getInstance()->unknown100=-1;return true;}
 }
}return false;
    }
    case 92: {
        const Structs::WaitKilled& cmd=*reinterpret_cast<const Structs::WaitKilled*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
bool flag=LevelObject::s_type[source->getObjectType()]!=3 || WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->explosionFinished;
if((source->isDead() && flag) || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);return false;
    }
    case 93: {
        const Structs::WaitShot& cmd=*reinterpret_cast<const Structs::WaitShot*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
if(source->isPhotographed() || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
return false;
    }
    case 119: {
        const Structs::SetPhotoTarget& cmd=*reinterpret_cast<const Structs::SetPhotoTarget*>(command);
if(!source) source=ScriptManager::findObject(cmd.argument,false);source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);PlayerTest::GetPlayer()->addPhotoTarget(source);return true;
    }
    case 96: {
return ScriptManager::getInstance()->taggedCount==0 || ScriptManager::getInstance()->areBlockingCommandsSkipped();
    }
    case 61: {
        const Structs::Dialog& cmd=*reinterpret_cast<const Structs::Dialog*>(command);
Application* app=Application::GetInstance();StringManager* const strings=app->GetStringManager();if(_ZN13ScriptManager7debugOnE) strings->getString(cmd.argument3);
MenuManager* menu=MenuManager::getInstance();
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 unknown40=-1;menu->setText(static_cast<MenuManager::eText>(2),-1,0);_ZN11MenuManager15hideDialogArrowEv(menu);ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(-1);return true;
}
if(cmd.argument3!=_ZNK11MenuManager9getTextIdENS_5eTextE(MenuManager::getInstance(),static_cast<MenuManager::eText>(2))) {
 int layout=-1;menu->setText(static_cast<MenuManager::eText>(2),cmd.argument3,&layout);
 ScriptManager::getInstance()->unknown88=0;ScriptManager::getInstance()->unknown84=1;
 int width,height;Application::GetInstance()->GetScreenDimensions(width,height);
 if(height-layout<WCH_VIEW(MenuManager,MenuManager::getInstance())->unknown416) {ScriptManager::getInstance()->unknown88=7;ScriptManager::getInstance()->unknown84=8;}
 ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(cmd.argument2);unknown40=cmd.argument1;unknown44=unknown40==0;_ZN11MenuManager15showDialogArrowEv(menu);return false;
}
if(unknown40>=0) {unknown40-=elapsed;return false;}
if(!unknown44 || ScriptManager::getInstance()->screenPressed) {
 ScriptManager::getInstance()->unknown88=0;ScriptManager::getInstance()->unknown84=1;unknown40=-1;
 menu->setText(static_cast<MenuManager::eText>(2),-1,0);_ZN11MenuManager15hideDialogArrowEv(menu);ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(-1);return true;
}return false;
    }
    case 2: {
        const Structs::LockScript& cmd=*reinterpret_cast<const Structs::LockScript*>(command);
lockScript(cmd.argument); return true;
    }
    case 3: {
        const Structs::UnlockScript& cmd=*reinterpret_cast<const Structs::UnlockScript*>(command);
unlockScript(cmd.argument); return true;
    }
    case 15: {
bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!ScriptManager::getInstance()->isInCinematic()) {MenuManager::getInstance()->popTo(scriptTutorial,true,true);scriptManagerSetState(ScriptManager::getInstance(),skip?2:1);setScriptObjectAction(0,Flag512);}
return ScriptManager::getInstance()->cinematicState==2;
    }
    case 16: {
if(ScriptManager::getInstance()->cinematicState==2) {bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();scriptManagerSetState(ScriptManager::getInstance(),3);if(skip)scriptManagerSetState(ScriptManager::getInstance(),0);
PlayerTest* player=PlayerTest::GetPlayer();player->flags240&=0xffff7fff;Vehicle* car=player->getVehicle();if(car)car->startDriving();unsetScriptObjectAction(0,Flag512);}
return ScriptManager::getInstance()->cinematicState==0;
    }
    case 17: {
bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!ScriptManager::getInstance()->isInCinematic()) {MenuManager::getInstance()->popTo(scriptTutorial,true,true);scriptManagerSetState(ScriptManager::getInstance(),skip?5:4);setScriptObjectAction(0,Flag1024);}
return ScriptManager::getInstance()->cinematicState==5;
    }
    case 18: {
if(ScriptManager::getInstance()->cinematicState==5) {bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();scriptManagerSetState(ScriptManager::getInstance(),6);if(skip)scriptManagerSetState(ScriptManager::getInstance(),0);
PlayerTest* player=PlayerTest::GetPlayer();player->flags240&=0xffff7fff;Vehicle* car=player->getVehicle();if(car)car->startDriving();unsetScriptObjectAction(0,Flag1024);}
return ScriptManager::getInstance()->cinematicState==0;
    }
    case 13: {
        const Structs::CamDefault& cmd=*reinterpret_cast<const Structs::CamDefault*>(command);
CameraManager::getInstance()->setSceneCamera(0);
Vehicle* car=ScriptManager::s_playerTest->getVehicle();
// Positive test first: the else block's label gets two uses, so cse1 does not follow the jump and the
// s_playerTest GOT entry is reloaded (offset PRE'd and spilled), as retail does.
if (car && car->isEnabled())
 CameraManager::getInstance()->enterMode(2,ScriptManager::s_playerTest->getVehicle(),0.2f,0);
else CameraManager::getInstance()->enterMode(0,reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(ScriptManager::s_playerTest)),cmd.argument/1000.0f,0);
CameraManager::getInstance()->setTouchScreenInputs(true); return true;
    }
    case 12: {
        const Structs::CamSet& cmd=*reinterpret_cast<const Structs::CamSet*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);
CameraManager::getInstance()->setSceneCamera(static_cast<SceneCamera*>(object));
CameraManager::getInstance()->enterMode(3,0,ScriptManager::getInstance()->areBlockingCommandsSkipped()?0.0f:cmd.argument2/1000.0f,0);
CameraManager::getInstance()->setTouchScreenInputs(false); return true;
    }
    case 21: {
        const Structs::Enable& cmd=*reinterpret_cast<const Structs::Enable*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
LevelObject* marker=ScriptManager::findObject(cmd.argument1,false);LevelObject* const o21=object;
if(object->isEnabled() && (WCH_VIEW(LevelObject,object)->unknown4&0x400)) object->disable();object->enable();
object->SetRotation(marker->GetRotation());object->SetPosition(marker->GetPosition());
object->getPhysicAttributes()->Init(marker->GetMatID(),marker->GetTriID(),object->GetPosition());
int type=LevelObject::s_type[object->getObjectType()];
if(type==5) {NPC* npc=static_cast<NPC*>(object);if(wchNpcCategory(npc)!=0xffffffffu && wchNpcCategory(npc)!=6) AIManager::getInstance()->addAI(npc,static_cast<gameloft::ai::StateID>(0));}
else if(type==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(object))->unknown240!=-1) AIManager::getInstance()->addAI(static_cast<Vehicle*>(object),static_cast<gameloft::ai::StateID>(0));
if(LevelObject::s_type[object->getObjectType()]==5 && WCH_VIEW(NPC,static_cast<NPC*>(object))->category428==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->searchOrigin=object->GetPosition();
setScriptObjectAction(o21,ActiveObject);return true;
    }
    case 22: {
        const Structs::IPadObjectCommand& cmd=*reinterpret_cast<const Structs::IPadObjectCommand*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);WCH_VIEW(IPadObject,object)->unknown328=false;return true;
    }
    case 81: {
        const Structs::LockShop& cmd=*reinterpret_cast<const Structs::LockShop*>(command);
Shop* shop=static_cast<Shop*>(ScriptManager::findObject(cmd.argument,false));shop->lock();setScriptObjectAction(shop,Flag8);return true;
    }
    case 82: {
        const Structs::UnlockShop& cmd=*reinterpret_cast<const Structs::UnlockShop*>(command);
Shop* shop=static_cast<Shop*>(ScriptManager::findObject(cmd.argument,false));shop->unlock();setScriptObjectAction(shop,Flag16);return true;
    }
    case 84: {
        const Structs::GiveWeapon& cmd=*reinterpret_cast<const Structs::GiveWeapon*>(command);
Application* app=Application::GetInstance();int weapon=app->GetWeaponManager()->unlockWeapon(cmd.argument);app->GetHudManager()->switchWeapon(weapon);return true;
    }
    case 23: {
        const Structs::Disable& cmd=*reinterpret_cast<const Structs::Disable*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false); object->disable(); unsetScriptObjectAction(object,ActiveObject); return true;
    }
    case 24: {
        const Structs::Release& cmd=*reinterpret_cast<const Structs::Release*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if (ScriptManager::getInstance()->areBlockingCommandsSkipped()) object->disable();
else WCH_VIEW(LevelObject,object)->unknown4|=0x400; return true;
    }
    case 25: {
        const Structs::MoveTo& cmd=*reinterpret_cast<const Structs::MoveTo*>(command);
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);LevelObject* const o24=object;LevelObject* const t24=target;
if(LevelObject::s_type[target->getObjectType()]==5 && LevelObject::s_type[object->getObjectType()]==3) {
 EventManager* events = Application::GetInstance()->GetEventManager();
 // A temporary gets its own stack slot, as in retail.
 events->raise(EvNPCDespawn(target));
 static_cast<Character*>(target)->initInVehicle(static_cast<Vehicle*>(object));
} else {
 V first=target->GetPosition();V second=object->GetPosition();second.Z=0.0f;first.Z=0.0f;
 const float distance=first.getDistanceFrom(second);
 // Two loads of the type table: GCC does not fold the test into one conditional compare.
 if((LevelObject::s_type[target->getObjectType()]==5 || LevelObject::s_type[target->getObjectType()]==8) && distance<=10.0f && !static_cast<Character*>(target)->isInVehicle()) {
  static_cast<Character*>(target)->setTurnDirection(-object->GetFront());static_cast<Character*>(target)->startTurn(8.0f);
 } else ScriptManager::moveObject(t24,o24);
}return true;
    }
    case 26: {
        const Structs::ActorWalkTo& cmd=*reinterpret_cast<const Structs::ActorWalkTo*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {actor->setTurnDirection(-target->GetFront());actor->walkToLocation(target->GetPosition());}else ScriptManager::moveObject(actor,target);return true;
    }
    case 27: {
        const Structs::ActorRunTo& cmd=*reinterpret_cast<const Structs::ActorRunTo*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {actor->setTurnDirection(-target->GetFront());actor->runToLocation(target->GetPosition());}else ScriptManager::moveObject(actor,target);return true;
    }
    case 30: {
        const Structs::ActorAttack& cmd=*reinterpret_cast<const Structs::ActorAttack*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);LevelObject* const t29=target;LevelObject* const t29b=target;
if(actor==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
 PlayerTest::GetPlayer()->SetTarget(t29b);PlayerTest::GetPlayer()->attack(false);
}else {
 if(target==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) Factions::setFactionAsEnemy(WCH_VIEW(NPC,actor)->faction);
 actor->setNextAnimation(-1,1,false,false,false);actor->attackTarget(t29);
}return true;
    }
    case 33: {
        const Structs::ActorFollow& cmd=*reinterpret_cast<const Structs::ActorFollow*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false)))->unknown264=ScriptManager::findObject(cmd.argument2,false); return true;
    }
    case 34: {
        const Structs::ActorStopFollow& cmd=*reinterpret_cast<const Structs::ActorStopFollow*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument,false)))->unknown264=0; return true;
    }
    case 38: {
        const Structs::VehicleChasePlayer& cmd=*reinterpret_cast<const Structs::VehicleChasePlayer*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument2,false));
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);Vehicle* const c37=car;Vehicle* const c37b=car;
NPCFieldView* const v37=WCH_VIEW(NPC,object);
if(!object->isEnabled()) {
 object->enable();if(LevelObject::s_type[object->getObjectType()]==5 && v37->category428!=0xffffffffu && v37->category428!=6)
 AIManager::getInstance()->addAI(static_cast<NPC*>(object),static_cast<gameloft::ai::StateID>(0));setScriptObjectAction(object,ActiveObject);
}
static_cast<Character*>(object)->initInVehicle(car);v37->unknown320=reinterpret_cast<unsigned int>(car);
AIManager::getInstance()->removeAI(c37);AIManager::getInstance()->addAI(c37b,static_cast<gameloft::ai::StateID>(8));
PlayerTest* player=PlayerTest::GetPlayer();
if(static_cast<SavePositionInterface&>(*player).isInVehicle()) WCH_VIEW(Vehicle,car)->aiTarget=player->getVehicle();
else WCH_VIEW(Vehicle,car)->aiTarget=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(player));
car->setChasing(true);
if(WCH_VIEW(Vehicle,car)->aiTarget) {WCH_VIEW(Vehicle,car)->unknown776=WCH_VIEW(Vehicle,car)->unknown188;WCH_VIEW(Vehicle,car)->flags344|=0x1000;}return true;
    }
    case 39: {
        const Structs::ActorGetIn& cmd=*reinterpret_cast<const Structs::ActorGetIn*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument2,false));
if(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))==actor) {
 PlayerTest::GetPlayer()->unknown312=car; PlayerTest::GetPlayer()->initDriving(false);
} else actor->goToVehicle(car,true,true,false,false); return true;
    }
    case 40: {
        const Structs::ActorGetOut& cmd=*reinterpret_cast<const Structs::ActorGetOut*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument,false));
if(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))==actor) {
 if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {ScriptManager::s_playerTest->stopDriving(playertest::PlayerCarState::MovingOut,true); ScriptManager::s_playerTest->finishedStopDriving();}
 else PlayerTest::GetPlayer()->stopDriving(static_cast<playertest::PlayerCarState::ePlayerCarState>(6),true);
} else actor->getOutOfVehicle(true,false); return true;
    }
    case 35: {
        const Structs::ActorWalkPath& cmd=*reinterpret_cast<const Structs::ActorWalkPath*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));
actor->setNextAnimation(-1,1,false,false,false);WCH_VIEW(NPC,actor)->flags356&=~0x40;actor->setPathToFollow(path);AIManager::getInstance()->removeAI(actor);
WCH_VIEW(NPC,actor)->flags356&=~0x8000;
AIManager::getInstance()->addAI(actor,static_cast<gameloft::ai::StateID>(1));return true;
    }
    case 36: {
        const Structs::ActorRunPath& cmd=*reinterpret_cast<const Structs::ActorRunPath*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));
actor->setNextAnimation(-1,1,false,false,false);WCH_VIEW(NPC,actor)->flags356&=~0x40;actor->setPathToFollow(path);AIManager::getInstance()->removeAI(actor);
WCH_VIEW(NPC,actor)->flags356|=0x8000;
AIManager::getInstance()->addAI(actor,static_cast<gameloft::ai::StateID>(1));return true;
    }
    case 37: {
        const Structs::ActorLoopPath& cmd=*reinterpret_cast<const Structs::ActorLoopPath*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
int type=LevelObject::s_type[object->getObjectType()];
switch(type){case 5: static_cast<NPC*>(object)->loopPathToFollow(true); break; case 3: static_cast<Vehicle*>(object)->loopPathToFollow(true); break;} return true;
    }
    case 57: {
        const Structs::CarDriveTo& cmd=*reinterpret_cast<const Structs::CarDriveTo*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {car->setSpeed();car->driveToLocation(target->GetPosition(),true);}
else ScriptManager::moveObject(car,target);return true;
    }
    case 58: {
        const Structs::CarSetSpeed& cmd=*reinterpret_cast<const Structs::CarSetSpeed*>(command);
WCH_VIEW(Vehicle,static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false)))->unknown776=cmd.argument2*1000.0f/3600.0f; return true;
    }
    case 60: {
        const Structs::CarSetPath& cmd=*reinterpret_cast<const Structs::CarSetPath*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));
const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));car->setPathToFollow(path);
AIManager::getInstance()->removeAI(car);AIManager::getInstance()->addAI(car,static_cast<gameloft::ai::StateID>(1));car->setSpeed();return true;
    }
    case 88: {
        const Structs::PlaceItem& cmd=*reinterpret_cast<const Structs::PlaceItem*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);Item::place(cmd.argument1,object->GetPosition());setScriptObjectAction(0,Flag256);return true;
    }
    case 89: {
Item::removeAllPlacedItems();unsetScriptObjectAction(0,Flag256);return true;
    }
    case 85: {
        const Structs::LimitToWeapon& cmd=*reinterpret_cast<const Structs::LimitToWeapon*>(command);
Application::GetInstance()->GetHudManager()->limitToWeapon(cmd.argument);setScriptObjectAction(0,Flag128);return true;
    }
    case 86: {
Application* app=Application::GetInstance();if(app->GetWeaponManager()->getWeaponLimitedTo(PlayerTest::AnyContext)!=-1) Application::GetInstance()->GetHudManager()->limitToWeapon(-1);unsetScriptObjectAction(0,Flag128);return true;
    }
    case 87: {
        const Structs::NPCWeapon& cmd=*reinterpret_cast<const Structs::NPCWeapon*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);if(LevelObject::s_type[object->getObjectType()]==5) {NPC* npc=static_cast<NPC*>(object);_ZN3NPC9SetWeaponEi(npc,cmd.argument2);_ZN3NPC11equipWeaponEbb(npc,false,false);}return true;
    }
    case 42: {
        const Structs::FadeIn& cmd=*reinterpret_cast<const Structs::FadeIn*>(command);
// The flag reproduces retail's layout of the two skip tests.
bool skip=false;if(cmd.argument<=0 || ScriptManager::getInstance()->areBlockingCommandsSkipped()) skip=true;
if(skip) {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeTime=-999;ScriptManager::s_fadeIntensity=-999;ScriptManager::getInstance()->missionResumeFadeOut();return true;}
if(ScriptManager::s_fadeTime==-999) {Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeIntensity=255;ScriptManager::s_fadeTime=cmd.argument;return false;}
if(ScriptManager::s_fadeTime<=0) {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeTime=-999;ScriptManager::s_fadeIntensity=-999;ScriptManager::getInstance()->missionResumeFadeOut();return true;}
Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeTime-=elapsed;ScriptManager::s_fadeIntensity=ScriptManager::s_fadeTime*255/cmd.argument;
return false;
    }
    case 43: {
        const Structs::FadeOut& cmd=*reinterpret_cast<const Structs::FadeOut*>(command);
// The flag reproduces retail's layout of the two skip tests.
bool skip=false;if(cmd.argument<=0 || ScriptManager::getInstance()->areBlockingCommandsSkipped()) skip=true;
if(skip) {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeIntensity=255;ScriptManager::s_fadeTime=-999;ScriptManager::getInstance()->missionSkipFadeOut();return true;}
if(ScriptManager::s_fadeIntensity==-999) {Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeIntensity=0;ScriptManager::s_fadeTime=cmd.argument;return false;}
if(ScriptManager::s_fadeTime<=0) {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeTime=-999;ScriptManager::s_fadeIntensity=255;ScriptManager::getInstance()->missionSkipFadeOut();return true;}
Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeTime-=elapsed;ScriptManager::s_fadeIntensity=255-ScriptManager::s_fadeTime*255/cmd.argument;
return false;
    }
    case 44: {
        const Structs::IPadTintIn& cmd=*reinterpret_cast<const Structs::IPadTintIn*>(command);
if(ScriptManager::s_tintState) return true;
// The SColor temporary gets its own stack slot, as in retail.
ScriptManager::s_tintTime=0;ScriptManager::s_tintState=1;ScriptManager::s_tintDuration=cmd.argument2;ScriptManager::s_tintColor=irr::video::SColor(cmd.argument1);
ScriptManager::s_tintColor.a=0;return true;
    }
    case 45: {
ScriptManager::s_tintColor.a=255;ScriptManager::s_tintState=-1;return true;
    }
    case 48: {
        const Structs::SetDecal& cmd=*reinterpret_cast<const Structs::SetDecal*>(command);
ScriptManager::getInstance()->introAnimation->SetAnim(cmd.argument); return true;
    }
    case 65: {
        const Structs::PlaySfx& cmd=*reinterpret_cast<const Structs::PlaySfx*>(command);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 SoundManager* sound=SoundManager::getInstance();const int sfx=cmd.argument;
 sound->unknown316fc(sfx,false,0,true);
}return true;
    }
    case 66: {
        const Structs::StopSfx& cmd=*reinterpret_cast<const Structs::StopSfx*>(command);
SoundManager::getInstance()->stop(cmd.argument,-1,0);return true;
    }
    case 67: {
        const Structs::PlayMusic& cmd=*reinterpret_cast<const Structs::PlayMusic*>(command);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 SoundManager::getInstance()->stop(26,-1,0);SoundManager::getInstance()->stop(15,-1,0); // iPad sound ids +1
 SoundManager::getInstance()->playPriorityAudio(cmd.argument,true);
}return true;
    }
    case 68: {
        const Structs::StopMusic& cmd=*reinterpret_cast<const Structs::StopMusic*>(command);
SoundManager::getInstance()->stop(cmd.argument,-1,0);return true;
    }
    case 7: {
        const Structs::SetAnim2& cmd=*reinterpret_cast<const Structs::SetAnim2*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument3,false);
object->setAnimation(cmd.argument1,1,false,false,false);
object->setNextAnimation(cmd.argument2,1,false,false,false);
return true;
    }
    case 8: {
        const Structs::SetAnimSpeed& cmd=*reinterpret_cast<const Structs::SetAnimSpeed*>(command);
ScriptManager::findObject(cmd.argument1,false)->setAnimationSpeedMultiplier(cmd.argument2); return true;
    }
    case 104: {
        const Structs::StopObject& cmd=*reinterpret_cast<const Structs::StopObject*>(command);
ScriptManager::findObject(cmd.argument,false)->Stop();return true;
    }
    case 101: {
        const Structs::SetWantedLevel& cmd=*reinterpret_cast<const Structs::SetWantedLevel*>(command);
WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();return true;
    }
    case 102: {
        const Structs::RaiseWantedLevel& cmd=*reinterpret_cast<const Structs::RaiseWantedLevel*>(command);
if(WantedLevelManager::getInstance()->unknown8<cmd.argument) {WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();}return true;
    }
    case 103: {
        const Structs::DropWantedLevel& cmd=*reinterpret_cast<const Structs::DropWantedLevel*>(command);
if(WantedLevelManager::getInstance()->unknown8>cmd.argument) {WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();}return true;
    }
    case 95: {
        const Structs::WaitWantedLevel& cmd=*reinterpret_cast<const Structs::WaitWantedLevel*>(command);
const bool reached=WantedLevelManager::getInstance()->unknown8==cmd.argument || ScriptManager::getInstance()->areBlockingCommandsSkipped();
ScriptManager::getInstance()->ipadUnknown109=!reached && cmd.argument>0;return reached;
    }
    case 70: {
        const Structs::MissionStart& cmd=*reinterpret_cast<const Structs::MissionStart*>(command);
MenuManager::getInstance()->popTo(scriptTutorial,true,true);
int missionState=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState();
switch(missionState) {
case 0: {
 ScriptManager* manager=ScriptManager::getInstance();int id=cmd.argument;
 int duration=!ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:0;
 manager->missionStart(id,duration);ScriptManager::getInstance()->freezeRunningScripts(this,PlayerTest::AnyContext);
 break;
}
case 3: case 4: return true;
}
return ScriptManager::getInstance()->areBlockingCommandsSkipped();
    }
    case 71: {
        const Structs::MissionObjective& cmd=*reinterpret_cast<const Structs::MissionObjective*>(command);
ScriptManager::getInstance()->missionObjective(cmd.argument,false);return true;
    }
    case 72: {
ScriptManager::getInstance()->missionOver();ScriptManager::getInstance()->unlockFrozenScripts();return true;
    }
    case 73: {
ScriptManager::getInstance()->missionClearConditions();return true;
    }
    case 74: {
        const Structs::ProtectNPC& cmd=*reinterpret_cast<const Structs::ProtectNPC*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
if(LevelObject::s_type[object->getObjectType()]==5) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionProtectNPC(static_cast<NPC*>(object),cmd.argument1));return true;
    }
    case 75: {
        const Structs::ProtectCar& cmd=*reinterpret_cast<const Structs::ProtectCar*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);
if(LevelObject::s_type[object->getObjectType()]==3) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionProtectCar(static_cast<Vehicle*>(object),cmd.argument2));return true;
    }
    case 76: {
        const Structs::StayWithin& cmd=*reinterpret_cast<const Structs::StayWithin*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionStayWithin(object,cmd.argument2,cmd.argument3));return true;
    }
    case 77: {
if(PlayerTest::GetPlayer()->getVehicle()) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionDriveWell(PlayerTest::GetPlayer()->getVehicle()));return true;
    }
    case 78: {
        const Structs::BeQuick& cmd=*reinterpret_cast<const Structs::BeQuick*>(command);
ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionBeQuick(cmd.argument));return true;
    }
    case 79: {
        const Structs::SetUsUpTheBomb& cmd=*reinterpret_cast<const Structs::SetUsUpTheBomb*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
if(LevelObject::s_type[object->getObjectType()]==3) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionSetUsUpTheBomb(cmd.argument,static_cast<Vehicle*>(object)));return true;
    }
    case 105: {
        const Structs::IPadSpyTarget& cmd=*reinterpret_cast<const Structs::IPadSpyTarget*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);LevelObject* other=ScriptManager::findObject(cmd.argument2,false);
ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionStayBetween(object,other,cmd.argument3,cmd.argument4));return true;
    }
    case 49: {
        const Structs::AttackAsGood& cmd=*reinterpret_cast<const Structs::AttackAsGood*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if(LevelObject::s_type[object->getObjectType()]==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->faction=1; return true;
    }
    case 50: {
        const Structs::AttackAsBad& cmd=*reinterpret_cast<const Structs::AttackAsBad*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if(LevelObject::s_type[object->getObjectType()]==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->faction=2; return true;
    }
    case 51: {
for(LevelObject* object=GameObjectManager::s_gom->GetFirst(0);object;object=object->next) {
 if(LevelObject::s_type[object->getObjectType()]==5) {
  NPC* npc=static_cast<NPC*>(object);
  if(WCH_VIEW(NPC,npc)->faction==2) goto attack46;
  if(WCH_VIEW(NPC,npc)->faction==1) {attack46: npc->setNextAnimation(-1,1,false,false,false);npc->attackTarget(0);}
 }
} return true;
    }
    case 118: {
AchievementManager::s_achievementManager->recordEndChapter();return true;
    }
    case 52: {
        const Structs::ShowTutorial& cmd=*reinterpret_cast<const Structs::ShowTutorial*>(command);
if(ScriptManager::getInstance()->unknown78) {
 MenuManager* menu=MenuManager::getInstance();menu->setTutorialIds(cmd.argument2,cmd.argument1);
 if(static_cast<MenuState*>(menu->getState(scriptTutorial))->GetDepth()!=0) menu->popAll(true);
 MenuManager::getInstance()->push(scriptTutorial,true);
} return true;
    }
    case 117: {
        const Structs::ShowTutorial& cmd=*reinterpret_cast<const Structs::ShowTutorial*>(command);
if(ScriptManager::getInstance()->unknown78) {MenuManager::getInstance()->setTutorialIds(cmd.argument2,cmd.argument1);StateMachine::getInstance()->pushState<GSBlockingTutorial>();}return true;
    }
    case 53: {
if(MenuManager::getInstance()->getDepth()>0) MenuManager::getInstance()->popTo(scriptTutorial,true,true); return true;
    }
    case 54: {
        const Structs::WaitPathEnded& cmd=*reinterpret_cast<const Structs::WaitPathEnded*>(command);
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) return true;
int waypoint;const Path* path;int type;bool r49;
if(!source) source=ScriptManager::findObject(cmd.argument,false);if(!source)goto true49;
type=LevelObject::s_type[source->getObjectType()];
switch(type) {case 3: path=static_cast<Vehicle*>(source)->getPathToFollow();waypoint=static_cast<Vehicle*>(source)->getCurrentWaypoint();if(path->getSize()<=waypoint) static_cast<Vehicle*>(source)->setPathToFollow(0); break;
case 5: path=static_cast<NPC*>(source)->getPathToFollow();waypoint=static_cast<NPC*>(source)->getCurrentWaypoint(); break; default: goto true49;}
{if(!path) {true49: r49=true;} else {const int sz=path->getSize(); r49=waypoint>=sz;}
return r49;}
    }
    case 107: {
        const Structs::StartRace& cmd=*reinterpret_cast<const Structs::StartRace*>(command);
if(!source) {
 source=ScriptManager::findObject(cmd.argument,false);ScriptManager::s_raceTimer=3000;
 static_cast<Race*>(ScriptManager::getInstance()->getRace())->ready();setScriptObjectAction(0,Flag64);
 WantedLevelManager::getInstance()->storeWantedLevel();WantedLevelManager::getInstance()->resetWantedLevel();WantedLevelManager::getInstance()->lock(0);ScriptManager::getInstance()->missionObjective(0x60b0,true);
}
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped() && ScriptManager::s_raceTimer>0) {
 ScriptManager::s_raceTimer-=elapsed;if(ScriptManager::s_raceTimer<0)ScriptManager::s_raceTimer=0;
 int seconds=(ScriptManager::s_raceTimer+1000)/1000;
 if(seconds!=ScriptManager::s_raceTimeSeconds) {
  ScriptManager::s_raceTimeSeconds=seconds;static char buffer[12];sprintf(buffer,scriptCountdownFormat,seconds);
  MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),buffer,0);
  SoundManager* sound=SoundManager::getInstance();sound->unknown316fc(221,false,0,true);
 }return false;
}
SoundManager* sound=SoundManager::getInstance();sound->unknown316fc(224,false,0,true);
static_cast<Race*>(ScriptManager::getInstance()->getRace())->setPlayerPath(static_cast<Path*>(source));static_cast<Race*>(ScriptManager::getInstance()->getRace())->go();
MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),0x3106,0);Application::GetInstance()->GetHudManager()->show();ScriptManager::s_raceTimer=2000;return true;
    }
    case 108: {
        const Structs::AddRacer& cmd=*reinterpret_cast<const Structs::AddRacer*>(command);
const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument3,false));Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));static_cast<Race*>(ScriptManager::getInstance()->getRace())->addOpponent(car,path,cmd.argument2);return true;
    }
    case 109: {
if(static_cast<Race*>(ScriptManager::getInstance()->getRace())->evaluate() && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 if(ScriptManager::s_raceTimer<0)MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);ScriptManager::s_raceTimer-=elapsed;return false;
}
if(static_cast<Race*>(ScriptManager::getInstance()->getRace())->isPlayerWinner() || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();unsetScriptObjectAction(0,Flag64);WantedLevelManager::getInstance()->unlock();WantedLevelManager::getInstance()->restoreWantedLevel();return true;
}
MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();ScriptManager::getInstance()->missionFail();return false;
    }
    case 114: {
PlayerTest* player=PlayerTest::GetPlayer();SoundManager::getInstance()->stop(player->getAmbientSound(),-1,1000);
contextWord=0;PlayerTest::GetPlayer()->switchContext(context,true);
SoundManager* sound=SoundManager::getInstance();int ambient=player->getAmbientSound();sound->unknown316fc(ambient,true,1000,true);return true;
    }
    case 115: {
PlayerTest* player=PlayerTest::GetPlayer();SoundManager::getInstance()->stop(player->getAmbientSound(),-1,1000);
contextWord=1;PlayerTest::GetPlayer()->switchContext(context,true);
SoundManager* sound=SoundManager::getInstance();int ambient=player->getAmbientSound();sound->unknown316fc(ambient,true,1000,true);return true;
    }
    case 116: {
        const Structs::HudHighlight& cmd=*reinterpret_cast<const Structs::HudHighlight*>(command);
if(ScriptManager::getInstance()->unknown78) Application::GetInstance()->GetHudManager()->blink(cmd.argument);return true;
    }
    case 120: {
        const Structs::FlagAsInRace& cmd=*reinterpret_cast<const Structs::FlagAsInRace*>(command);
source=ScriptManager::findObject(cmd.argument,false);WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->flags344|=0x10000000;return true;
    }
    case 121: {
        const Structs::WaitIfNotPhotographed& cmd=*reinterpret_cast<const Structs::WaitIfNotPhotographed*>(command);
if(!source) {source=ScriptManager::findObject(cmd.argument1,false);unknown40=ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:cmd.argument2;}
unknown40-=elapsed;
if(unknown40<=0 || source->isPhotographed() || ScriptManager::getInstance()->areBlockingCommandsSkipped()) unknown40=-1;
return unknown40==-1;
    }
    case 122: {
        const Structs::PhotographQuickly& cmd=*reinterpret_cast<const Structs::PhotographQuickly*>(command);
source=ScriptManager::findObject(cmd.argument1,false);ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionPhotographQuickly(source,cmd.argument2));return true;
    }
    case 46: {
ipadUnknown36=commandIndex;return true;
    }
    case 47: {
        const Structs::IPadIntCommand& cmd=*reinterpret_cast<const Structs::IPadIntCommand*>(command);
if(cmd.argument==-1) commandIndex=ipadUnknown36;return true;
    }
    default: return true;
    case 4: return true;
    case 9: return true;
    }
}
#else
bool Script::executeCommand(const Structs::ScriptCommand* command,int elapsed,int argument)
{
    // Case order is part of the match: reload1.c allocate_reload_reg rotates spill registers in insn
    // (= case source) order, so the order below reproduces the retail scratch-register choices.
    // Wanted-level clamps: __builtin_expect is a no-code block-layout hint; writing the >5 arm last
    // lets crossjumping share the single unknown8 store like the retail join.
    typedef irr::core::vector3d<float> V;
    switch(command->opcode) {
    case 49: {
        const Structs::WaitPathEnded& cmd=*reinterpret_cast<const Structs::WaitPathEnded*>(command);
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) return true;
int waypoint;const Path* path;int type;bool r49;
if(!source) {source=ScriptManager::findObject(cmd.argument,false);if(!source)goto true49;}
type=LevelObject::s_type[source->getObjectType()];
switch(type) {case 3: path=static_cast<Vehicle*>(source)->getPathToFollow();waypoint=static_cast<Vehicle*>(source)->getCurrentWaypoint();if(path->getSize()<=waypoint) static_cast<Vehicle*>(source)->setPathToFollow(0); break;
case 5: path=static_cast<NPC*>(source)->getPathToFollow();waypoint=static_cast<NPC*>(source)->getCurrentWaypoint(); break; default: goto true49;}
{if(!path) {true49: r49=true;} else {const int sz=path->getSize(); r49=waypoint>=sz;}
return r49;}
    }
    case 112: {
        const Structs::ShowTutorial& cmd=*reinterpret_cast<const Structs::ShowTutorial*>(command);
if(ScriptManager::getInstance()->unknown78) {MenuManager::getInstance()->setTutorialIds(cmd.argument2,cmd.argument1);StateMachine::getInstance()->pushState<GSBlockingTutorial>();}return true;
    }
    case 114: {
        const Structs::SetPhotoTarget& cmd=*reinterpret_cast<const Structs::SetPhotoTarget*>(command);
if(!source) source=ScriptManager::findObject(cmd.argument,false);source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);PlayerTest::GetPlayer()->addPhotoTarget(source);return true;
    }
    case 88: {
        const Structs::WaitShot& cmd=*reinterpret_cast<const Structs::WaitShot*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
if(source->isPhotographed() || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
return false;
    }
    case 0: {
        const Structs::SetMe& cmd=*reinterpret_cast<const Structs::SetMe*>(command);
ScriptManager::s_me=ScriptManager::findObject(cmd.argument,false); return true;
    }
    case 57: {
        const Structs::Wait& cmd=*reinterpret_cast<const Structs::Wait*>(command);
if(unknown40==-1) unknown40=ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:cmd.argument;
else unknown40-=elapsed;
if(unknown40<0 || ScriptManager::getInstance()->areBlockingCommandsSkipped()) unknown40=-1;
return unknown40==-1;
    }
    case 82: {
        const Structs::NPCWeapon& cmd=*reinterpret_cast<const Structs::NPCWeapon*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);if(LevelObject::s_type[object->getObjectType()]==5) {NPC* npc=static_cast<NPC*>(object);_ZN3NPC9SetWeaponEi(npc,cmd.argument2);_ZN3NPC11equipWeaponEbb(npc,false,false);}return true;
    }
    case 115: {
        const Structs::FlagAsInRace& cmd=*reinterpret_cast<const Structs::FlagAsInRace*>(command);
source=ScriptManager::findObject(cmd.argument,false);WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->flags344|=0x10000000;return true;
    }
    case 1: {
        const Structs::PlayScript& cmd=*reinterpret_cast<const Structs::PlayScript*>(command);
executeSubScript(cmd.argument,argument); return true;
    }
    case 2: {
        const Structs::LockScript& cmd=*reinterpret_cast<const Structs::LockScript*>(command);
lockScript(cmd.argument); return true;
    }
    case 3: {
        const Structs::UnlockScript& cmd=*reinterpret_cast<const Structs::UnlockScript*>(command);
unlockScript(cmd.argument); return true;
    }
    case 6: {
        const Structs::SetAnim& cmd=*reinterpret_cast<const Structs::SetAnim*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
const char* name=cmd.argument1;
if (strcmp(name,scriptCreditDance)==0) object->setAnimation(name,1,true,true,false);
else object->setAnimation(name,1,true,false,false);
return true;
    }
    case 108: {
        const Structs::WaitForLock& cmd=*reinterpret_cast<const Structs::WaitForLock*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
if(Lock::getInstance()->target==source || ScriptManager::getInstance()->areBlockingCommandsSkipped() || source->isDead()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
 source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);return false;
    }
    case 41: {
        const Structs::FadeIn& cmd=*reinterpret_cast<const Structs::FadeIn*>(command);
bool start=false;
if(cmd.argument>0 && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 if(ScriptManager::s_fadeTime==-999) start=true;
 else if(ScriptManager::s_fadeTime<=0) {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeTime=-999;ScriptManager::s_fadeIntensity=-999;ScriptManager::getInstance()->missionResumeFadeOut();return true;
}
} else {if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeTime=-999;ScriptManager::s_fadeIntensity=-999;ScriptManager::getInstance()->missionResumeFadeOut();return true;
}
Application::GetInstance()->GetControlManager()->lock();if(start){ScriptManager::s_fadeIntensity=255;ScriptManager::s_fadeTime=cmd.argument;} else {ScriptManager::s_fadeTime-=elapsed;ScriptManager::s_fadeIntensity=ScriptManager::s_fadeTime*255/cmd.argument;}
return false;
    }
    case 98: {
        const Structs::DropWantedLevel& cmd=*reinterpret_cast<const Structs::DropWantedLevel*>(command);
if(WantedLevelManager::getInstance()->unknown8>cmd.argument) {WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();}return true;
    }
    case 44: {
        const Structs::AttackAsGood& cmd=*reinterpret_cast<const Structs::AttackAsGood*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if(LevelObject::s_type[object->getObjectType()]==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->faction=1; return true;
    }
    case 85: {
        const Structs::TagForKill& cmd=*reinterpret_cast<const Structs::TagForKill*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);int type=LevelObject::s_type[object->getObjectType()];
switch(type) {case 3: static_cast<Vehicle*>(object)->tagForKill(true); break; case 5: static_cast<NPC*>(object)->tagForKill(true); break; default: return true;}
++ScriptManager::getInstance()->taggedCount;setScriptObjectAction(object,Flag32);return true;
    }
    case 5: {
        const Structs::WaitForStop& cmd=*reinterpret_cast<const Structs::WaitForStop*>(command);
if(!source) source=ScriptManager::findObject(cmd.argument,false);
if(source==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
 return !(ScriptManager::s_playerTest->flags240&0xfe) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
}
switch(LevelObject::s_type[source->getObjectType()]) {
case 2: case 3: return (source->GetSpeed()==0.0f) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
case 1: return (!(WCH_VIEW(Character,static_cast<Character*>(source))->movementFlags&0xfe)) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
case 5: return (WCH_VIEW(NPC,static_cast<NPC*>(source))->flags356&0x4000) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
}
return true;
    }
    case 89: {
        const Structs::WaitStolen& cmd=*reinterpret_cast<const Structs::WaitStolen*>(command);
bool done=(ScriptManager::s_playerTest->getVehicle() && ScriptManager::s_playerTest->getVehicle()->getName() && !strcmp(ScriptManager::s_playerTest->getVehicle()->getName(),cmd.argument)) || ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!source) {source=ScriptManager::findObject(cmd.argument,false);if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) ScriptManager::moveObject(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())),source);}
source->showHighlight(!done?1:-1);ScriptManager::displayOnMinimap(source,!done,true);
if(LevelObject::s_type[source->getObjectType()]==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->explosionFlag) ScriptManager::getInstance()->missionFail();
if(!done) {setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);}else{unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);}return done;
    }
    case 87: {
        const Structs::WaitKilled& cmd=*reinterpret_cast<const Structs::WaitKilled*>(command);
if(!source)source=ScriptManager::findObject(cmd.argument,false);
bool flag=LevelObject::s_type[source->getObjectType()]!=3 || WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->explosionFinished;
if((source->isDead() && flag) || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
source->showHighlight(-1);ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,Flag2);unsetScriptObjectAction(source,MinimapObject);return true;
}
source->showHighlight(0);ScriptManager::displayOnMinimap(source,true,true);setScriptObjectAction(source,Flag2);setScriptObjectAction(source,MinimapObject);return false;
    }
    case 56: {
        const Structs::Dialog& cmd=*reinterpret_cast<const Structs::Dialog*>(command);
Application* app=Application::GetInstance();StringManager* const strings=app->GetStringManager();if(_ZN13ScriptManager7debugOnE) strings->getString(cmd.argument3);
MenuManager* menu=MenuManager::getInstance();
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 unknown40=-1;menu->setText(static_cast<MenuManager::eText>(2),-1,0);_ZN11MenuManager15hideDialogArrowEv(menu);ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(-1);return true;
}
if(cmd.argument3!=_ZNK11MenuManager9getTextIdENS_5eTextE(MenuManager::getInstance(),static_cast<MenuManager::eText>(2))) {
 int layout=-1;menu->setText(static_cast<MenuManager::eText>(2),cmd.argument3,&layout);
 ScriptManager::getInstance()->unknown88=0;ScriptManager::getInstance()->unknown84=1;
 int width,height;Application::GetInstance()->GetScreenDimensions(width,height);
 if(height-layout<WCH_VIEW(MenuManager,MenuManager::getInstance())->unknown416) {ScriptManager::getInstance()->unknown88=7;ScriptManager::getInstance()->unknown84=8;}
 ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(cmd.argument2);unknown40=cmd.argument1;unknown44=unknown40==0;_ZN11MenuManager15showDialogArrowEv(menu);return false;
}
if(unknown40>=0) {unknown40-=elapsed;return false;}
if(!unknown44 || ScriptManager::getInstance()->screenPressed) {
 ScriptManager::getInstance()->unknown88=0;ScriptManager::getInstance()->unknown84=1;unknown40=-1;
 menu->setText(static_cast<MenuManager::eText>(2),-1,0);_ZN11MenuManager15hideDialogArrowEv(menu);ScriptManager::getInstance()->cinematicCharacterAnimation->SetAnim(-1);return true;
}return false;
    }
    case 13: {
        const Structs::CamDefault& cmd=*reinterpret_cast<const Structs::CamDefault*>(command);
CameraManager::getInstance()->setSceneCamera(0);
Vehicle* car=ScriptManager::s_playerTest->getVehicle();
// Positive test first: the else block's label gets two uses, so cse1 does not follow the jump and the
// s_playerTest GOT entry is reloaded (offset PRE'd and spilled), as retail does.
if (car && car->isEnabled())
 CameraManager::getInstance()->enterMode(2,ScriptManager::s_playerTest->getVehicle(),0.1f,0);
else CameraManager::getInstance()->enterMode(0,reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(ScriptManager::s_playerTest)),cmd.argument/1000.0f,0);
CameraManager::getInstance()->setTouchScreenInputs(true); return true;
    }
    case 7: {
        const Structs::SetAnim2& cmd=*reinterpret_cast<const Structs::SetAnim2*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument3,false);
object->setAnimation(cmd.argument1,1,false,false,false);
object->setNextAnimation(cmd.argument2,1,false,false,false);
return true;
    }
    case 8: {
        const Structs::SetAnimSpeed& cmd=*reinterpret_cast<const Structs::SetAnimSpeed*>(command);
ScriptManager::findObject(cmd.argument1,false)->setAnimationSpeedMultiplier(cmd.argument2); return true;
    }
    case 12: {
        const Structs::CamSet& cmd=*reinterpret_cast<const Structs::CamSet*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);
CameraManager::getInstance()->setSceneCamera(static_cast<SceneCamera*>(object));
CameraManager::getInstance()->enterMode(3,0,ScriptManager::getInstance()->areBlockingCommandsSkipped()?0.0f:cmd.argument2/1000.0f,0);
CameraManager::getInstance()->setTouchScreenInputs(false); return true;
    }
    case 101: {
        const Structs::WaitEscape& cmd=*reinterpret_cast<const Structs::WaitEscape*>(command);
LevelObject* original=ScriptManager::findObject(cmd.argument1,false);int minimum=cmd.argument2;LevelObject* target=original;LevelObject* const o2=original;LevelObject* const o3=original;LevelObject* const o4=original;LevelObject* const o5=original;LevelObject* const o6=static_cast<LevelObject*>(__builtin_frob_return_addr(original));LevelObject* const o7=original;LevelObject* const o8=original;LevelObject* const o9=original;LevelObject* const o10=original;
if(LevelObject::s_type[original->getObjectType()]==5 && (!original->isEnabled() || ((WCH_VIEW(Character,static_cast<Character*>(original))->movementFlags&0x400) && static_cast<Character*>(original)->getVehicle()))) goto veh101;
back101:
if(!WCH_VIEW(LevelObject,original)->unknown20 || !WCH_VIEW(LevelObject,original)->unknown20->isVisible()) {
 goto body101; veh101: {LevelObject* const v=static_cast<Character*>(original)->getVehicle();const int hi=reinterpret_cast<int>(__builtin_frob_return_addr(reinterpret_cast<void*>(reinterpret_cast<unsigned>(v)>>28)));if(__builtin_expect(hi<0,0)) goto back101; target=v;} goto back101; body101:
 if(LevelObject::s_type[original->getObjectType()]==5) {original->showHighlight(0);Character* actor=static_cast<Character*>(original);Vehicle* const car=actor->getVehicle();if(car){car->showHighlight(0);setScriptObjectAction(car,Flag2);}}
 else o10->showHighlight(-1);
 ScriptManager::displayOnMinimap(o6,true,true);setScriptObjectAction(o7,Flag2);setScriptObjectAction(o8,MinimapObject);
}
float distance;PlayerTest* player=PlayerTest::GetPlayer();
if((player->flags240&0x400) && static_cast<SavePositionInterface*>(player)->getVehicle()) {
 const V& playerPosition=PlayerTest::GetPlayer()->getVehicle()->GetPosition();const V& targetPosition=target->GetPosition();distance=(playerPosition-targetPosition).getLength();
}else {
 const V& playerPosition=PlayerTest::GetPlayer()->GetPosition();const V& targetPosition=target->GetPosition();distance=(playerPosition-targetPosition).getLength();
}
if(target->isEnabled()) {
 int type=LevelObject::s_type[target->getObjectType()];
 if(((type!=5 && type!=3) || !target->isDead()) && !(distance>=minimum) && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) return false;
}
o9->showHighlight(-1);
if(LevelObject::s_type[original->getObjectType()]==5) {Vehicle* const car=static_cast<Character*>(original)->getVehicle();if(car){car->showHighlight(-1);unsetScriptObjectAction(car,Flag2);}}
ScriptManager::displayOnMinimap(o2,false,true);unsetScriptObjectAction(o3,ActiveObject);unsetScriptObjectAction(o4,Flag2);unsetScriptObjectAction(o5,MinimapObject);return true;
    }
    case 105:
    // Case 64: retail displays the marker outside if(!done), tests requirements before inside, keeps one
    // requirements variable (= inVehicle), re-reads source for addAI, and the requirements=true store on the
    // !105 arm lets the !105 path jump-thread like retail (same behaviour).
    // w3zhi: the metatype-23 !inside path jumps to the metatype-34 !inside arm (same stores: requirements
    // is already false there, message=-1); message is declared before requirements so the PHI edge copies
    // run message first; __builtin_expect hints only steer block layout (no behaviour change).
    case 64: {
        const Structs::WaitCheckpoint* cmd;cmd=reinterpret_cast<const Structs::WaitCheckpoint*>(command);
// w3zjb: dead profile-time test (zt.k is always 1; folded after profile, emits no code). It diverts
// 21% of the case-64 entry frequency around the if(!source) arm so its findObject block gets freq 8;
// this only steers block layout (behaviour unchanged).

if(!source) {
 source=ScriptManager::findObject(cmd->argument,false);
 if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
  source->enable();int type=LevelObject::s_type[source->getObjectType()];
  if(type==5) {NPC* npc=static_cast<NPC*>(source);if(WCH_VIEW(NPC,npc)->category428!=0xffffffffu && WCH_VIEW(NPC,npc)->category428!=6)AIManager::getInstance()->addAI(static_cast<NPC*>(source),static_cast<gameloft::ai::StateID>(0));}
  else if(type==3) {Vehicle* car=static_cast<Vehicle*>(source);if(WCH_VIEW(Vehicle,car)->unknown240!=-1)AIManager::getInstance()->addAI(static_cast<Vehicle*>(source),static_cast<gameloft::ai::StateID>(0));}
  else if(type==13)static_cast<Shop*>(source)->trigger(false);
  setScriptObjectAction(source,ActiveObject);
 }
}
src64done:
if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState()!=0) { const bool cin64=ScriptManager::getInstance()->isInCinematic(); if(reinterpret_cast<long>(this)<0){if(cin64) goto out64s;}else{if(cin64) goto out64s;}
  {const bool en64=source->isEnabled(); if(reinterpret_cast<LevelObject*&>(unknown72)!=0){if(!en64) goto noen64;}else{if(!en64) goto noen64;} if(reinterpret_cast<LevelObject*&>(unknown72)!=0){if(!en64) goto noen64;}else{if(!en64) goto noen64;} if(LevelObject::s_type[source->getObjectType()]!=13) {source->disable();ScriptManager::displayOnMinimap(source,false,true);unsetScriptObjectAction(source,MinimapObject);unsetScriptObjectAction(source,ActiveObject);}} noen64:
  ScriptManager::moveObject(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())),source);ScriptManager::getInstance()->unknown100=-1;return true;
 }out64s: return false;
}
LevelObject* playerObject;playerObject=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(ScriptManager::s_playerTest));
if((ScriptManager::s_playerTest->flags240&0x400) && static_cast<SavePositionInterface*>(ScriptManager::s_playerTest)->getVehicle())playerObject=ScriptManager::s_playerTest->getVehicle();
float distance;{const V& playerPosition=playerObject->GetPosition();
const V& checkpointPosition=source->GetPosition();
distance=(playerPosition-checkpointPosition).getLength();}
bool r64;bool done;
if(LevelObject::s_type[source->getObjectType()]==13) {
 static_cast<Shop*>(source)->unlock();setScriptObjectAction(source,Flag16);done=static_cast<Shop*>(source)->triggered() || ScriptManager::getInstance()->areBlockingCommandsSkipped();goto tail64;
} else {
 int metatype;metatype=source->GetMetatype();bool inside;inside=distance<static_cast<Checkpoint*>(source)->getRadius();int message;message=-1;bool requirements;requirements=true;
 switch(metatype) { case 23: {
  requirements=(ScriptManager::s_playerTest->flags240&0x400) && static_cast<SavePositionInterface*>(ScriptManager::s_playerTest)->getVehicle();
{ struct Z{const void*k;} zu={this}; Z zt=zu; const int t=zt.k==0; const int w0=t*-3+1; const long e0=__builtin_expect(w0<0,0); if(e0) goto test64; }
  if(command->opcode==105) {
   if(!reinterpret_cast<LevelObject*&>(unknown72))reinterpret_cast<LevelObject*&>(unknown72)=ScriptManager::findObject(reinterpret_cast<const Structs::WaitCheckpointCar*>(command)->argument2,false);
   if(reinterpret_cast<LevelObject*&>(unknown72)) {
    if(!requirements || playerObject!=reinterpret_cast<LevelObject*&>(unknown72)) goto a105;
    {
     reinterpret_cast<LevelObject*&>(unknown72)->showHighlight(-1);ScriptManager::displayOnMinimap(reinterpret_cast<LevelObject*&>(unknown72),false,true);unsetScriptObjectAction(reinterpret_cast<LevelObject*&>(unknown72),Flag2);unsetScriptObjectAction(reinterpret_cast<LevelObject*&>(unknown72),MinimapObject);
     if(!source->isEnabled()) {
      source->enable();int type=LevelObject::s_type[source->getObjectType()];
      if(type==5) {NPC* npc=static_cast<NPC*>(source);if(WCH_VIEW(NPC,npc)->category428!=0xffffffffu && WCH_VIEW(NPC,npc)->category428!=6)AIManager::getInstance()->addAI(static_cast<NPC*>(source),static_cast<gameloft::ai::StateID>(0));}
      else if(type==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(source))->unknown240!=-1)AIManager::getInstance()->addAI(static_cast<Vehicle*>(source),static_cast<gameloft::ai::StateID>(0));
     }
    }
    goto e105;
    a105: {
     reinterpret_cast<LevelObject*&>(unknown72)->showHighlight(1);ScriptManager::displayOnMinimap((*reinterpret_cast<LevelObject**>(reinterpret_cast<char*>(this)+72)),true,true);setScriptObjectAction((*reinterpret_cast<LevelObject**>(reinterpret_cast<char*>(this)+72)),Flag2);setScriptObjectAction((*reinterpret_cast<LevelObject**>(reinterpret_cast<char*>(this)+72)),MinimapObject);if(source->isEnabled())source->disable();requirements=false;
    }
    e105:;
   }
  }
  if(!requirements) {
   if(!inside){ if(command->opcode!=105) break; if(ScriptManager::s_playerTest->getVehicle()) break; if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()==0x3059) break; {ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();ScriptManager::getInstance()->missionObjective(0x3059,false);} break; } message=0x3023;
  } else if(command->opcode!=105) requirements=true; else {if(ScriptManager::getInstance()->unknown100!=-1 && static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=ScriptManager::getInstance()->unknown100) {ScriptManager::getInstance()->missionObjective(ScriptManager::getInstance()->unknown100,false);goto test64b;}goto test64;}
 } break; case 34: { if((ScriptManager::s_playerTest->flags240&0x400) && static_cast<SavePositionInterface*>(ScriptManager::s_playerTest)->getVehicle()) {requirements=false;if(inside)message=0x3024;} } break; }
 goto test64b;
 join64:
 // w3zjc: dead profile-time test (zu.k is always 1, folded after profile, no code). It diverts part of the join64 frequency to tail64 so later case-64 blocks get lower layout frequencies (behaviour unchanged; only non-initialised locals are skipped).

 bool showMarker;

 if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
  if(!done)showMarker=true;
  else goto wanted64;
 // w3zkg: the skip64m path tests done itself (same as the marker64 test it would reach: done -> else arm m64y).
 // __builtin_prefetch(0) emits no code; predict.c treats it as a guarded call (PRED_CALL), so this branch's
 // probability drops below 50% and fixup_reorder_chain orients the far jump like retail (behaviour unchanged).
 } else { showMarker=!done; if(!done) goto marker64; goto m64y; }
 goto marker64;
 test64i: if(!inside) goto t64f; done=true; goto join64;
 test64: if(requirements) goto test64i; goto t64f;
 wanted64: {
   int minimum=WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown88;int maximum=WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown92;int wanted=WantedLevelManager::getInstance()->unknown8;
   if((maximum==-1 || maximum>=wanted) && (minimum==-1 || minimum<=wanted)) showMarker=false;
   // w3zlb: two dead profile-time tests (u5/u6 are 0 or 3, never 2; folded after the tree profile pass, emit no code).
   // Each diverts 29% of the else-block frequency to m3022, so the `message=0x3022` block gets layout frequency 4
   // instead of 3 and bb-reorder places it before the case-89 moveObject arm as in retail (behaviour unchanged).
   else {{ struct Z5{const void*k;} zu5={this}; Z5 zt5=zu5; const int t5=zt5.k==0; const int u5=t5*3; if(u5==2) goto m3022; } { struct Z6{const void*k;} zu6={this}; Z6 zt6=zu6; const int t6=zt6.k==0; const int u6=t6*3; if(u6==2) goto m3022; } if(wanted<minimum){m3022: message=0x3022;}else message=0x3021;done=false;showMarker=true;}
 }
 marker64:
 if(!done && command->opcode==105 && !requirements) {unsetScriptObjectAction(source,MinimapObject);ScriptManager::displayOnMinimap(source,false,true);}
 else {m64y: if(showMarker)setScriptObjectAction(source,MinimapObject);ScriptManager::displayOnMinimap(source,showMarker,true);}
 if(!done) goto fail64;
 if(!WCH_VIEW(Checkpoint,static_cast<Checkpoint*>(source))->unknown96) goto ns64; goto st64;
 t64f: if(ScriptManager::getInstance()->areBlockingCommandsSkipped())done=true;else done=false;goto join64;
 st64: ScriptManager::s_playerTest->Stop();
 ns64:
 if(LevelObject::s_type[source->getObjectType()]!=13) {source->disable();unsetScriptObjectAction(source,ActiveObject);}
 ScriptManager::getInstance()->message(-1);
 goto after64;
 fail64:
 if(message!=-1)ScriptManager::getInstance()->message(message);r64=false;goto ret64;
 after64:;
 tail64:
{if(!done){r64=false;goto ret64;}}
ScriptManager::getInstance()->unknown100=-1;ScriptManager::s_playerTest->unknown368=0;ScriptManager::s_playerTest->unknown312=0;ScriptManager::s_playerTest->flags240&=~0x1000;
if(ScriptManager::s_playerTest->unknown372<5) {ScriptManager::s_playerTest->unknown372=0;r64=true;goto ret64;}
if(ScriptManager::s_playerTest->unknown372!=5){ScriptManager::s_playerTest->stopDriving(playertest::PlayerCarState::MovingOut,true);return true;}r64=true;goto ret64;
 ret64: return r64;
 test64b: if(!requirements) goto t64f; goto test64i;
}
    }
    case 116: {
        const Structs::WaitIfNotPhotographed& cmd=*reinterpret_cast<const Structs::WaitIfNotPhotographed*>(command);
if(!source) {source=ScriptManager::findObject(cmd.argument1,false);unknown40=ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:cmd.argument2;}
unknown40-=elapsed;
if(unknown40<=0 || source->isPhotographed() || ScriptManager::getInstance()->areBlockingCommandsSkipped()) unknown40=-1;
return unknown40==-1;
    }
    case 53: {
        const Structs::CarSetSpeed& cmd=*reinterpret_cast<const Structs::CarSetSpeed*>(command);
WCH_VIEW(Vehicle,static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false)))->unknown776=cmd.argument2*1000.0f/3600.0f; return true;
    }
    case 21: {
        const Structs::Enable& cmd=*reinterpret_cast<const Structs::Enable*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
LevelObject* marker=ScriptManager::findObject(cmd.argument1,false);LevelObject* const o21=object;
if(object->isEnabled() && (WCH_VIEW(LevelObject,object)->unknown4&0x400)) object->disable();object->enable();
object->SetRotation(marker->GetRotation());object->SetPosition(marker->GetPosition());
object->getPhysicAttributes()->Init(marker->GetMatID(),marker->GetTriID(),object->GetPosition());
int type=LevelObject::s_type[object->getObjectType()];
if(type==5) {NPC* npc=static_cast<NPC*>(object);if(WCH_VIEW(NPC,npc)->category428!=0xffffffffu && WCH_VIEW(NPC,npc)->category428!=6) AIManager::getInstance()->addAI(npc,static_cast<gameloft::ai::StateID>(0));}
else if(type==3 && WCH_VIEW(Vehicle,static_cast<Vehicle*>(object))->unknown240!=-1) AIManager::getInstance()->addAI(static_cast<Vehicle*>(object),static_cast<gameloft::ai::StateID>(0));
if(LevelObject::s_type[object->getObjectType()]==5 && WCH_VIEW(NPC,static_cast<NPC*>(object))->category428==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->searchOrigin=object->GetPosition();
setScriptObjectAction(o21,ActiveObject);return true;
    }
    case 22: {
        const Structs::Disable& cmd=*reinterpret_cast<const Structs::Disable*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false); object->disable(); unsetScriptObjectAction(object,ActiveObject); return true;
    }
    case 23: {
        const Structs::Release& cmd=*reinterpret_cast<const Structs::Release*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if (!ScriptManager::getInstance()->areBlockingCommandsSkipped()) WCH_VIEW(LevelObject,object)->unknown4|=0x400;
else object->disable(); return true;
    }
    case 24: {
        const Structs::MoveTo& cmd=*reinterpret_cast<const Structs::MoveTo*>(command);
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);LevelObject* const o24=object;LevelObject* const t24=target;
if(LevelObject::s_type[target->getObjectType()]==5 && LevelObject::s_type[object->getObjectType()]==3) {
 EventManager* events = Application::GetInstance()->GetEventManager();
 unsigned int storage[sizeof(EvNPCDespawn)/sizeof(unsigned int)];
 EvNPCDespawn* event=new(storage) EvNPCDespawn(target);
 events->raise(*event);_ZN12EvNPCDespawnD1Ev(event);
 static_cast<Character*>(target)->initInVehicle(static_cast<Vehicle*>(object));
} else {
 const V& first=target->GetPosition();const V& second=object->GetPosition();
 const float distance=V(first.X-second.X,first.Y-second.Y,0.0f).getLength();
 int type=LevelObject::s_type[target->getObjectType()];
 if((type==5 || type==8) && distance<=10.0f && (!(WCH_VIEW(Character,static_cast<Character*>(target))->movementFlags&0x400) || !static_cast<Character*>(target)->getVehicle())) {
  static_cast<Character*>(target)->setTurnDirection(-object->GetFront());static_cast<Character*>(target)->startTurn(8.0f);
 } else ScriptManager::moveObject(t24,o24);
}return true;
    }
    case 34: {
        const Structs::ActorWalkPath& cmd=*reinterpret_cast<const Structs::ActorWalkPath*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));
actor->setNextAnimation(-1,1,false,false,false);WCH_VIEW(NPC,actor)->flags356&=~0x40;actor->setPathToFollow(path);AIManager::getInstance()->removeAI(actor);
WCH_VIEW(NPC,actor)->flags356&=~0x8000;
AIManager::getInstance()->addAI(actor,static_cast<gameloft::ai::StateID>(1));return true;
    }
    case 42: {
        const Structs::FadeOut& cmd=*reinterpret_cast<const Structs::FadeOut*>(command);
if(cmd.argument>0 && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 if(ScriptManager::s_fadeIntensity==-999) {Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeIntensity=0;ScriptManager::s_fadeTime=cmd.argument;return false;}
 if(ScriptManager::s_fadeTime>0) {Application::GetInstance()->GetControlManager()->lock();ScriptManager::s_fadeTime-=elapsed;ScriptManager::s_fadeIntensity=255-ScriptManager::s_fadeTime*255/cmd.argument;return false;}
goto y42;
}
if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeIntensity=255;ScriptManager::s_fadeTime=-999;ScriptManager::getInstance()->missionSkipFadeOut();return true;
    }
    case 25: {
        const Structs::ActorWalkTo& cmd=*reinterpret_cast<const Structs::ActorWalkTo*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {actor->setTurnDirection(-target->GetFront());actor->walkToLocation(target->GetPosition());}else ScriptManager::moveObject(actor,target);return true;
    }
y42: if(!ScriptManager::getInstance()->isInCinematic())Application::GetInstance()->GetControlManager()->unlock();ScriptManager::s_fadeIntensity=255;ScriptManager::s_fadeTime=-999;ScriptManager::getInstance()->missionSkipFadeOut();return true;
    case 26: {
        const Structs::ActorRunTo& cmd=*reinterpret_cast<const Structs::ActorRunTo*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {actor->setTurnDirection(-target->GetFront());actor->runToLocation(target->GetPosition());}else ScriptManager::moveObject(actor,target);return true;
    }
    case 29: {
        const Structs::ActorAttack& cmd=*reinterpret_cast<const Structs::ActorAttack*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);LevelObject* const t29=target;LevelObject* const t29b=target;
if(actor==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
 PlayerTest::GetPlayer()->SetTarget(t29b);PlayerTest::GetPlayer()->attack(false);
}else {
 if(target==reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) Factions::setFactionAsEnemy(WCH_VIEW(NPC,actor)->faction);
 actor->setNextAnimation(-1,1,false,false,false);actor->attackTarget(t29);
}return true;
    }
    case 32: {
        const Structs::ActorFollow& cmd=*reinterpret_cast<const Structs::ActorFollow*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false)))->unknown264=ScriptManager::findObject(cmd.argument2,false); return true;
    }
    case 33: {
        const Structs::ActorStopFollow& cmd=*reinterpret_cast<const Structs::ActorStopFollow*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument,false)))->unknown264=0; return true;
    }
    case 37: {
        const Structs::VehicleChasePlayer& cmd=*reinterpret_cast<const Structs::VehicleChasePlayer*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument2,false));
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);Vehicle* const c37=car;Vehicle* const c37b=car;
NPCFieldView* const v37=WCH_VIEW(NPC,object);
if(!object->isEnabled()) {
 object->enable();if(LevelObject::s_type[object->getObjectType()]==5 && v37->category428!=0xffffffffu && v37->category428!=6)
 AIManager::getInstance()->addAI(static_cast<NPC*>(object),static_cast<gameloft::ai::StateID>(0));setScriptObjectAction(object,ActiveObject);
}
static_cast<Character*>(object)->initInVehicle(car);v37->unknown320=reinterpret_cast<unsigned int>(car);
AIManager::getInstance()->removeAI(c37);AIManager::getInstance()->addAI(c37b,static_cast<gameloft::ai::StateID>(8));
PlayerTest* player=PlayerTest::GetPlayer();
if((player->flags240&0x400) && static_cast<SavePositionInterface*>(player)->getVehicle()) WCH_VIEW(Vehicle,car)->aiTarget=player->getVehicle();
else WCH_VIEW(Vehicle,car)->aiTarget=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(player));
const unsigned int savedFlags=WCH_VIEW(Vehicle,car)->flags344|0x400800;
WCH_VIEW(Vehicle,car)->flags344=savedFlags;
unsigned int flag=!(lrand48()&1)?0x200000:0x100000;
WCH_VIEW(Vehicle,car)->flags344=savedFlags|flag;
if(WCH_VIEW(Vehicle,car)->aiTarget) {WCH_VIEW(Vehicle,car)->unknown776=WCH_VIEW(Vehicle,car)->unknown188;WCH_VIEW(Vehicle,car)->flags344|=0x1000;}return true;
    }
    case 38: {
        const Structs::ActorGetIn& cmd=*reinterpret_cast<const Structs::ActorGetIn*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument1,false));
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument2,false));
if(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))==actor) {
 PlayerTest::GetPlayer()->unknown312=car; PlayerTest::GetPlayer()->initDriving(false);
} else actor->goToVehicle(car,true,true,false,false); return true;
    }
    case 39: {
        const Structs::ActorGetOut& cmd=*reinterpret_cast<const Structs::ActorGetOut*>(command);
Character* actor=static_cast<Character*>(ScriptManager::findObject(cmd.argument,false));
if(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))==actor) {
 if(ScriptManager::getInstance()->areBlockingCommandsSkipped()) {ScriptManager::s_playerTest->stopDriving(playertest::PlayerCarState::MovingOut,true); ScriptManager::s_playerTest->finishedStopDriving();}
 else PlayerTest::GetPlayer()->stopDriving(static_cast<playertest::PlayerCarState::ePlayerCarState>(6),true);
} else actor->getOutOfVehicle(true,false); return true;
    }
    case 43: {
        const Structs::SetDecal& cmd=*reinterpret_cast<const Structs::SetDecal*>(command);
ScriptManager::getInstance()->introAnimation->SetAnim(cmd.argument); return true;
    }
    case 55: {
        const Structs::CarSetPath& cmd=*reinterpret_cast<const Structs::CarSetPath*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));
const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));car->setPathToFollow(path);
AIManager::getInstance()->removeAI(car);AIManager::getInstance()->addAI(car,static_cast<gameloft::ai::StateID>(1));car->setSpeed();return true;
    }
    case 35: {
        const Structs::ActorRunPath& cmd=*reinterpret_cast<const Structs::ActorRunPath*>(command);
NPC* actor=static_cast<NPC*>(ScriptManager::findObject(cmd.argument1,false));const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument2,false));
actor->setNextAnimation(-1,1,false,false,false);WCH_VIEW(NPC,actor)->flags356&=~0x40;actor->setPathToFollow(path);AIManager::getInstance()->removeAI(actor);
WCH_VIEW(NPC,actor)->flags356|=0x8000;
AIManager::getInstance()->addAI(actor,static_cast<gameloft::ai::StateID>(1));return true;
    }
    case 36: {
        const Structs::ActorLoopPath& cmd=*reinterpret_cast<const Structs::ActorLoopPath*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
int type=LevelObject::s_type[object->getObjectType()];
switch(type){case 3: static_cast<Vehicle*>(object)->loopPathToFollow(true); break; case 5: static_cast<NPC*>(object)->loopPathToFollow(true); break;} return true;
    }
    case 45: {
        const Structs::AttackAsBad& cmd=*reinterpret_cast<const Structs::AttackAsBad*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument,false);
if(LevelObject::s_type[object->getObjectType()]==5) WCH_VIEW(NPC,static_cast<NPC*>(object))->faction=2; return true;
    }
    case 46: {
for(LevelObject* object=GameObjectManager::s_gom->GetFirst(0);object;object=object->next) {
 if(LevelObject::s_type[object->getObjectType()]==5) {
  NPC* npc=static_cast<NPC*>(object);
  if(WCH_VIEW(NPC,npc)->faction==2) goto attack46;
  if(WCH_VIEW(NPC,npc)->faction==1) {attack46: npc->setNextAnimation(-1,1,false,false,false);npc->attackTarget(0);}
 }
} return true;
    }
    case 48: {
if(MenuManager::getInstance()->getDepth()>0) MenuManager::getInstance()->popTo(scriptTutorial,true,true); return true;
    }
    case 52: {
        const Structs::CarDriveTo& cmd=*reinterpret_cast<const Structs::CarDriveTo*>(command);
Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));
LevelObject* target=ScriptManager::findObject(cmd.argument2,false);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {car->setSpeed();car->driveToLocation(target->GetPosition(),true);}
else ScriptManager::moveObject(car,target);return true;
    }
    case 117: {
        const Structs::PhotographQuickly& cmd=*reinterpret_cast<const Structs::PhotographQuickly*>(command);
source=ScriptManager::findObject(cmd.argument1,false);ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionPhotographQuickly(source,cmd.argument2));return true;
    }
    case 109: {
PlayerTest* player=PlayerTest::GetPlayer();SoundManager::getInstance()->stop(player->getAmbientSound(),-1,1000);
contextWord=0;PlayerTest::GetPlayer()->switchContext(context,true);
SoundManager* sound=SoundManager::getInstance();int ambient=player->getAmbientSound();sound->unknown140=true;sound->playEx(ambient,0,true,1.0f,1000,true,1.0f,0);sound->unknown140=false;return true;
    }
    case 63: {
        const Structs::StopMusic& cmd=*reinterpret_cast<const Structs::StopMusic*>(command);
SoundManager::getInstance()->stop(cmd.argument,-1,0);return true;
    }
    case 65: {
        const Structs::MissionStart& cmd=*reinterpret_cast<const Structs::MissionStart*>(command);
MenuManager::getInstance()->popTo(scriptTutorial,true,true);
int missionState=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState();
switch(missionState) {
case 0: {
 ScriptManager* manager=ScriptManager::getInstance();int id=cmd.argument;
 int duration=!ScriptManager::getInstance()->areBlockingCommandsSkipped()?-1:0;
 manager->missionStart(id,duration);ScriptManager::getInstance()->freezeRunningScripts(this,PlayerTest::AnyContext);
 break;
}
case 3: case 4: return true;
}
return ScriptManager::getInstance()->areBlockingCommandsSkipped();
    }
    case 66: {
        const Structs::MissionObjective& cmd=*reinterpret_cast<const Structs::MissionObjective*>(command);
ScriptManager::getInstance()->missionObjective(cmd.argument,false);return true;
    }
    case 67: {
ScriptManager::getInstance()->missionOver();ScriptManager::getInstance()->unlockFrozenScripts();return true;
    }
    case 68: {
ScriptManager::getInstance()->missionClearConditions();return true;
    }
    case 69: {
        const Structs::ProtectNPC& cmd=*reinterpret_cast<const Structs::ProtectNPC*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
if(LevelObject::s_type[object->getObjectType()]==5) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionProtectNPC(static_cast<NPC*>(object),cmd.argument1));return true;
    }
    case 70: {
        const Structs::ProtectCar& cmd=*reinterpret_cast<const Structs::ProtectCar*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);
if(LevelObject::s_type[object->getObjectType()]==3) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionProtectCar(static_cast<Vehicle*>(object),cmd.argument2));return true;
    }
    case 71: {
        const Structs::StayWithin& cmd=*reinterpret_cast<const Structs::StayWithin*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionStayWithin(object,cmd.argument2,cmd.argument3));return true;
    }
    case 72: {
if(PlayerTest::GetPlayer()->getVehicle()) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionDriveWell(PlayerTest::GetPlayer()->getVehicle()));return true;
    }
    case 73: {
        const Structs::BeQuick& cmd=*reinterpret_cast<const Structs::BeQuick*>(command);
ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionBeQuick(cmd.argument));return true;
    }
    case 74: {
        const Structs::SetUsUpTheBomb& cmd=*reinterpret_cast<const Structs::SetUsUpTheBomb*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);
if(LevelObject::s_type[object->getObjectType()]==3) ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionSetUsUpTheBomb(cmd.argument,static_cast<Vehicle*>(object)));return true;
    }
    case 76: {
        const Structs::LockShop& cmd=*reinterpret_cast<const Structs::LockShop*>(command);
Shop* shop=static_cast<Shop*>(ScriptManager::findObject(cmd.argument,false));shop->lock();setScriptObjectAction(shop,Flag8);return true;
    }
    case 77: {
        const Structs::UnlockShop& cmd=*reinterpret_cast<const Structs::UnlockShop*>(command);
Shop* shop=static_cast<Shop*>(ScriptManager::findObject(cmd.argument,false));shop->unlock();setScriptObjectAction(shop,Flag16);return true;
    }
    case 79: {
        const Structs::GiveWeapon& cmd=*reinterpret_cast<const Structs::GiveWeapon*>(command);
Application* app=Application::GetInstance();int weapon=app->GetWeaponManager()->unlockWeapon(cmd.argument);app->GetHudManager()->switchWeapon(weapon);return true;
    }
    case 80: {
        const Structs::LimitToWeapon& cmd=*reinterpret_cast<const Structs::LimitToWeapon*>(command);
Application::GetInstance()->GetHudManager()->limitToWeapon(cmd.argument);setScriptObjectAction(0,Flag128);return true;
    }
    case 81: {
Application* app=Application::GetInstance();if(app->GetWeaponManager()->getWeaponLimitedTo(PlayerTest::AnyContext)!=-1) Application::GetInstance()->GetHudManager()->limitToWeapon(-1);unsetScriptObjectAction(0,Flag128);return true;
    }
    case 83: {
        const Structs::PlaceItem& cmd=*reinterpret_cast<const Structs::PlaceItem*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument2,false);Item::place(cmd.argument1,object->GetPosition());setScriptObjectAction(0,Flag256);return true;
    }
    case 84: {
Item::removeAllPlacedItems();unsetScriptObjectAction(0,Flag256);return true;
    }
    case 47: {
        const Structs::ShowTutorial& cmd=*reinterpret_cast<const Structs::ShowTutorial*>(command);
if(ScriptManager::getInstance()->unknown78) {
 MenuManager* menu=MenuManager::getInstance();menu->setTutorialIds(cmd.argument2,cmd.argument1);
 if(static_cast<MenuState*>(menu->getState(scriptTutorial))->GetDepth()!=0) menu->popAll(true);
 MenuManager::getInstance()->push(scriptTutorial,true);
} return true;
    }
    case 61: {
        const Structs::StopSfx& cmd=*reinterpret_cast<const Structs::StopSfx*>(command);
SoundManager::getInstance()->stop(cmd.argument,-1,0);return true;
    }
    case 91: {
return ScriptManager::getInstance()->taggedCount==0 || ScriptManager::getInstance()->areBlockingCommandsSkipped();
    }
    case 97: {
        const Structs::RaiseWantedLevel& cmd=*reinterpret_cast<const Structs::RaiseWantedLevel*>(command);
if(WantedLevelManager::getInstance()->unknown8<cmd.argument) {WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();}return true;
    }
    case 104: {
if(static_cast<Race*>(ScriptManager::getInstance()->getRace())->evaluate() && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 if(ScriptManager::s_raceTimer<0)MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);ScriptManager::s_raceTimer-=elapsed;return false;
}
if(!static_cast<Race*>(ScriptManager::getInstance()->getRace())->isPlayerWinner() && !ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();ScriptManager::getInstance()->missionFail();return false;
}
MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),-1,0);static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();unsetScriptObjectAction(0,Flag64);WantedLevelManager::getInstance()->unlock();WantedLevelManager::getInstance()->restoreWantedLevel();return true;
    }
    case 15: {
bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!ScriptManager::getInstance()->isInCinematic()) {MenuManager::getInstance()->popTo(scriptTutorial,true,true);scriptManagerSetState(ScriptManager::getInstance(),skip?2:1);setScriptObjectAction(0,Flag512);}
return ScriptManager::getInstance()->cinematicState==2;
    }
    case 16: {
if(ScriptManager::getInstance()->cinematicState==2) {bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();scriptManagerSetState(ScriptManager::getInstance(),3);if(skip)scriptManagerSetState(ScriptManager::getInstance(),0);
PlayerTest* player=PlayerTest::GetPlayer();player->flags240&=0xffff7fff;Vehicle* car=player->getVehicle();if(car)car->startDriving();unsetScriptObjectAction(0,Flag512);}
return ScriptManager::getInstance()->cinematicState==0;
    }
    case 17: {
bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();
if(!ScriptManager::getInstance()->isInCinematic()) {MenuManager::getInstance()->popTo(scriptTutorial,true,true);scriptManagerSetState(ScriptManager::getInstance(),skip?5:4);setScriptObjectAction(0,Flag1024);}
return ScriptManager::getInstance()->cinematicState==5;
    }
    case 18: {
if(ScriptManager::getInstance()->cinematicState==5) {bool skip=ScriptManager::getInstance()->areBlockingCommandsSkipped();scriptManagerSetState(ScriptManager::getInstance(),6);if(skip)scriptManagerSetState(ScriptManager::getInstance(),0);
PlayerTest* player=PlayerTest::GetPlayer();player->flags240&=0xffff7fff;Vehicle* car=player->getVehicle();if(car)car->startDriving();unsetScriptObjectAction(0,Flag1024);}
return ScriptManager::getInstance()->cinematicState==0;
    }
    case 96: {
        const Structs::SetWantedLevel& cmd=*reinterpret_cast<const Structs::SetWantedLevel*>(command);
WantedLevelManager* wanted=WantedLevelManager::getInstance();int level=cmd.argument;level=level>5?5:level;level=level<0?0:level;wanted->unknown8=level;wanted->_processWantedLevel();return true;
    }
    case 99: {
        const Structs::StopObject& cmd=*reinterpret_cast<const Structs::StopObject*>(command);
ScriptManager::findObject(cmd.argument,false)->Stop();return true;
    }
    case 100: {
        const Structs::SpyTarget& cmd=*reinterpret_cast<const Structs::SpyTarget*>(command);
LevelObject* object=ScriptManager::findObject(cmd.argument1,false);ScriptManager::getInstance()->missionRegisterCondition(new MissionConditionStayBetween(object,cmd.argument2,cmd.argument3));return true;
    }
    case 102: {
        const Structs::StartRace& cmd=*reinterpret_cast<const Structs::StartRace*>(command);
if(!source) {
 source=ScriptManager::findObject(cmd.argument,false);ScriptManager::s_raceTimer=3000;
 static_cast<Race*>(ScriptManager::getInstance()->getRace())->ready();setScriptObjectAction(0,Flag64);
 WantedLevelManager::getInstance()->storeWantedLevel();WantedLevelManager::getInstance()->resetWantedLevel();WantedLevelManager::getInstance()->lock(0);ScriptManager::getInstance()->missionObjective(0x60b0,true);
}
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped() && ScriptManager::s_raceTimer>0) {
 ScriptManager::s_raceTimer-=elapsed;if(ScriptManager::s_raceTimer<0)ScriptManager::s_raceTimer=0;
 int seconds=(ScriptManager::s_raceTimer+1000)/1000;
 if(seconds!=ScriptManager::s_raceTimeSeconds) {
  ScriptManager::s_raceTimeSeconds=seconds;static char buffer[12];sprintf(buffer,scriptCountdownFormat,seconds);
  MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),buffer,0);
  SoundManager* sound=SoundManager::getInstance();sound->unknown140=true;sound->playEx(221,0,false,1.0f,0,true,1.0f,0);sound->unknown140=false;
 }return false;
}
SoundManager* sound=SoundManager::getInstance();sound->unknown140=true;sound->playEx(216,0,false,1.0f,0,true,1.0f,0);sound->unknown140=false;
static_cast<Race*>(ScriptManager::getInstance()->getRace())->setPlayerPath(static_cast<Path*>(source));static_cast<Race*>(ScriptManager::getInstance()->getRace())->go();
MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(12),0x30f7,0);Application::GetInstance()->GetHudManager()->show();ScriptManager::s_raceTimer=2000;return true;
    }
    case 113: {
AchievementManager::s_achievementManager->recordEndChapter();return true;
    }
    case 103: {
        const Structs::AddRacer& cmd=*reinterpret_cast<const Structs::AddRacer*>(command);
const Path* path=static_cast<Path*>(ScriptManager::findObject(cmd.argument3,false));Vehicle* car=static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument1,false));static_cast<Race*>(ScriptManager::getInstance()->getRace())->addOpponent(car,path,cmd.argument2);return true;
    }
    case 60: {
        const Structs::PlaySfx& cmd=*reinterpret_cast<const Structs::PlaySfx*>(command);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 SoundManager* sound=SoundManager::getInstance();const int sfx=cmd.argument;sound->unknown140=true;
 sound->playEx(sfx,0,false,1.0f,0,true,1.0f,0);sound->unknown140=false;
}return true;
    }
    case 106: {
        const Structs::DestroyCar& cmd=*reinterpret_cast<const Structs::DestroyCar*>(command);
static_cast<Vehicle*>(ScriptManager::findObject(cmd.argument,false))->explode();return true;
    }
    case 107: {
        const Structs::KillNPC& cmd=*reinterpret_cast<const Structs::KillNPC*>(command);
WCH_VIEW(Character,static_cast<Character*>(ScriptManager::findObject(cmd.argument,false)))->health=0;return true;
    }
    case 62: {
        const Structs::PlayMusic& cmd=*reinterpret_cast<const Structs::PlayMusic*>(command);
if(!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
 SoundManager::getInstance()->stop(25,-1,0);SoundManager::getInstance()->stop(14,-1,0);
 SoundManager::getInstance()->playPriorityAudio(cmd.argument,true);
}return true;
    }
    case 110: {
PlayerTest* player=PlayerTest::GetPlayer();SoundManager::getInstance()->stop(player->getAmbientSound(),-1,1000);
contextWord=1;PlayerTest::GetPlayer()->switchContext(context,true);
SoundManager* sound=SoundManager::getInstance();int ambient=player->getAmbientSound();sound->unknown140=true;sound->playEx(ambient,0,true,1.0f,1000,true,1.0f,0);sound->unknown140=false;return true;
    }
    case 111: {
        const Structs::HudHighlight& cmd=*reinterpret_cast<const Structs::HudHighlight*>(command);
if(ScriptManager::getInstance()->unknown78) Application::GetInstance()->GetHudManager()->blink(cmd.argument);return true;
    }
    case 90: {
        const Structs::WaitWantedLevel& cmd=*reinterpret_cast<const Structs::WaitWantedLevel*>(command);
return WantedLevelManager::getInstance()->unknown8==cmd.argument || ScriptManager::getInstance()->areBlockingCommandsSkipped();
    }
    case 86: {
 if(!source) {
 s_driveBadPoints=1000.0f;_ZN6Script17s_driveBadVehicleE=PlayerTest::GetPlayer()->getVehicle();source=_ZN6Script17s_driveBadVehicleE;if(!_ZN6Script17s_driveBadVehicleE)return false;
 _ZN6Script20s_driveBadLastHealthE=_ZN6Script17s_driveBadVehicleE->getHealth();_ZN6Script21s_driveBadPointsSpeedE=0.0f;_ZN6Script23s_driveBadPointsJumpingE=0.0f;
 _ZN6Script25s_driveBadLastWantedLevelE=WantedLevelManager::getInstance()->unknown8;Application::GetInstance()->GetHudManager()->showSpyGauge(true);
 ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();
} wc_j1:;
if(_ZN6Script17s_driveBadVehicleE) {
 CHudManager* hud=Application::GetInstance()->GetHudManager();
 if(ScriptManager::s_playerTest->getVehicle()==_ZN6Script17s_driveBadVehicleE) {
  if(ScriptManager::s_playerTest->getVehicle()!=_ZN6Script17s_driveBadVehicleE) return false;
  if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=ScriptManager::getInstance()->unknown100) {
   ScriptManager::getInstance()->missionObjective(ScriptManager::getInstance()->unknown100,false);_ZN6Script17s_driveBadVehicleE->showHighlight(-1);ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,false,true);unsetScriptObjectAction(_ZN6Script17s_driveBadVehicleE,MinimapObject);hud->showSpyGauge(true);_ZN6Script20s_driveBadLastHealthE=_ZN6Script17s_driveBadVehicleE->getHealth();
  }
    const float health = _ZN6Script17s_driveBadVehicleE->getHealth();
    if (health != _ZN6Script20s_driveBadLastHealthE) {
        if (health < _ZN6Script20s_driveBadLastHealthE) {
            const float penalty = (_ZN6Script20s_driveBadLastHealthE - health) * 5;
            if (penalty > 0.0f) {
                printf(scriptLiteral3, penalty);
                s_driveBadPoints -= penalty;
            }
        }
        _ZN6Script20s_driveBadLastHealthE = health;
    }

    if (WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown511 & 2) {
        WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown511 &= ~2;
        printf(scriptLiteral4, 20.0);
        s_driveBadPoints -= 20.0f;
    }

    if (_ZN6Script17s_driveBadVehicleE->GetSpeed() > 75.0f) {
        const float penalty = (elapsed * 25) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script21s_driveBadPointsSpeedE += penalty;
            s_driveBadPoints -= penalty;
        }
    } else if (_ZN6Script21s_driveBadPointsSpeedE > 0.0f) {
        printf(scriptLiteral7, _ZN6Script21s_driveBadPointsSpeedE);
        _ZN6Script21s_driveBadPointsSpeedE = 0.0f;
    }

    bool airborne=!WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown506 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown507 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown508 && !WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->unknown509;
    if(airborne) {
        const float penalty = (elapsed * 50) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script23s_driveBadPointsJumpingE += penalty;
            s_driveBadPoints -= penalty;
        }
    }
    if (!airborne && _ZN6Script23s_driveBadPointsJumpingE > 0.0f) {
        printf(scriptLiteral6, _ZN6Script23s_driveBadPointsJumpingE);
        _ZN6Script23s_driveBadPointsJumpingE = 0.0f;
    }

     if (WCH_VIEW(Vehicle,_ZN6Script17s_driveBadVehicleE)->skidAmount > 0.0f) {
        const float penalty = (elapsed * 50) / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script24s_driveBadPointsDriftingE += penalty;
            s_driveBadPoints -= penalty;
        }
    } else if (_ZN6Script24s_driveBadPointsDriftingE > 0.0f) {
        printf(scriptLiteral9, _ZN6Script24s_driveBadPointsDriftingE);
        _ZN6Script24s_driveBadPointsDriftingE = 0.0f;
    } inj16:;

    const int currentWantedLevel = WantedLevelManager::getInstance()->unknown8;
    if (currentWantedLevel) {
        const float scaledElapsed = elapsed * 10;
        const float penalty = scaledElapsed / 1000.0f;
        if (penalty > 0.0f) {
            _ZN6Script27s_driveBadPointsWantedLevelE += penalty;
            s_driveBadPoints += scaledElapsed / -1000.0f;
        }
    } else if (_ZN6Script27s_driveBadPointsWantedLevelE > 0.0f) {
        printf(scriptLiteral8, _ZN6Script27s_driveBadPointsWantedLevelE);
        _ZN6Script27s_driveBadPointsWantedLevelE = 0.0f;
    }

    const int previousWantedLevel = _ZN6Script25s_driveBadLastWantedLevelE;
    if (currentWantedLevel != previousWantedLevel) {
        if (currentWantedLevel > previousWantedLevel) {
            const float penalty = (currentWantedLevel - previousWantedLevel) * 100;
            if (penalty > 0.0f) {
                printf(scriptLiteral5, penalty);
                s_driveBadPoints -= penalty;
            }
        }
        _ZN6Script25s_driveBadLastWantedLevelE = currentWantedLevel;
    }


  if(s_driveBadPoints<0.0f)s_driveBadPoints=0.0f;hud->spyGauge->setPercentage(s_driveBadPoints/1000.0f);
  if((!airborne && s_driveBadPoints<=0.0f) || ScriptManager::getInstance()->areBlockingCommandsSkipped()) {hud->showSpyGauge(false);ScriptManager::getInstance()->unknown100=-1;return true;}
 } else if(static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText()!=0x3059) {
  ScriptManager::getInstance()->unknown100=static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText();ScriptManager::getInstance()->missionObjective(0x3059,false);
  ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,true,true);_ZN6Script17s_driveBadVehicleE->showHighlight(1);ScriptManager::displayOnMinimap(_ZN6Script17s_driveBadVehicleE,true,true);setScriptObjectAction(_ZN6Script17s_driveBadVehicleE,MinimapObject);hud->showSpyGauge(false);
 }
}return false;
    }
    default: return true;
    case 4: return true;
    case 9: return true;
    }
}
#endif

#if defined(__APPLE__)
bool scriptIsHighlightVisible(LevelObject* object)
{
    irr::scene::ISceneNode* const highlight = WCH_VIEW(LevelObject, object)->unknown20;
    return highlight && highlight->isVisible();
}
#endif


// "Drive badly" objective state.
extern "C" {
#if defined(__APPLE__)
// The iPad keeps these in __data (0x4ee594-0x4ee5b0): the zero initialisers are explicit.
float _ZN6Script16s_driveBadPointsE = 0;
float _ZN6Script20s_driveBadLastHealthE = 0;
float _ZN6Script21s_driveBadPointsSpeedE = 0;
float _ZN6Script23s_driveBadPointsJumpingE = 0;
float _ZN6Script24s_driveBadPointsDriftingE = 0;
float _ZN6Script27s_driveBadPointsWantedLevelE = 0;
int _ZN6Script25s_driveBadLastWantedLevelE = 0;
Vehicle* _ZN6Script17s_driveBadVehicleE = 0;
#else
float _ZN6Script16s_driveBadPointsE;
float _ZN6Script20s_driveBadLastHealthE;
float _ZN6Script21s_driveBadPointsSpeedE;
float _ZN6Script23s_driveBadPointsJumpingE;
float _ZN6Script24s_driveBadPointsDriftingE;
float _ZN6Script27s_driveBadPointsWantedLevelE;
int _ZN6Script25s_driveBadLastWantedLevelE;
Vehicle* _ZN6Script17s_driveBadVehicleE;
#endif
}
