/*
 * Achievements
 *
 * Original file: Achievements.cpp
 * Area:          meta
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Achievements.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// Retail's unit saw Box2D's headers too. These declarations emit nothing, but
// four or more of them ahead of Array.h give array<int>::reallocate (0xa3ea4)
// retail's load order.
class b2World;
class b2Joint;
class b2Contact;
class b2BroadPhase;
class b2Island;
class b2StackAllocator;
#endif
#include "../core/Sections.h"
#include "Achievements.h"
#include "AchievementListSupport.h"
#include "Item.h"
#include "../ai/NPC.h"
#include "../persistence/DataStream.h"
#include "../world/ResStream.h"
#include "../core/PlacementNew.h"
#include "../core/LocalStartupStorage.h"
#include "../persistence/StringManager.h"
#include "../app/Application.h"

extern "C" char* strcpy(char*, const char*);
extern "C" int sprintf(char*, const char*, ...);
// Preserve the retail weak destructor boundary; the SDK's inline destructor
// would otherwise be expanded here by this partial translation unit.
extern "C" void _ZN10DataStreamD1Ev(void*) __attribute__((weak));

namespace AchievementStartup {
static const char empty[] WCH_SECTION(".rodata.achievement_empty") = "";
}
#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
static void __tcf_3(void*) __attribute__((used));
static void __tcf_4(void*) __attribute__((used));
}

class GSLoading { public: static bool isGameLoaded(); };

#if defined(__APPLE__)
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): the completed-achievement queue
// is its std::list<const Achievement*>, adapted from stl_list.h/list.tcc
// (Copyright (C) 2001-2006 Free Software Foundation, Inc., GPL with the runtime
// exception). Node hook/unhook and __throw_bad_alloc come from the system
// library; the template members the iPad keeps out of line are noinline here.
void* operator new(unsigned long size);
extern "C" {
void _ZNSt15_List_node_base4hookEPS_(AchievementManager::CompletedNodeBase*, AchievementManager::CompletedNodeBase*);
void _ZNSt15_List_node_base6unhookEv(AchievementManager::CompletedNodeBase*);
void _ZSt17__throw_bad_allocv() __attribute__((noreturn));
}
namespace achievement_list_detail {
typedef AchievementManager::CompletedNodeBase NodeBase;
typedef AchievementManager::CompletedNode Node;
struct ConstIterator {
    const NodeBase* _M_node;
    explicit ConstIterator(const NodeBase* node) : _M_node(node) {}
    ConstIterator& operator++() { _M_node = _M_node->next; return *this; }
    bool operator!=(const ConstIterator& other) const { return _M_node != other._M_node; }
};
// std::distance over the list's input iterators (0xa3e40; differs only in
// retail's operand order cmp last, first).
inline __attribute__((noinline)) int distance(ConstIterator first, ConstIterator last)
{
    int count = 0;
    while (first != last) {
        ++first;
        ++count;
    }
    return count;
}
// new_allocator<_List_node<const Achievement*> >::allocate (0xa4050).
struct Allocator {
    __attribute__((noinline)) Node* allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            _ZSt17__throw_bad_allocv();
        return static_cast<Node*>(::operator new(count * sizeof(Node)));
    }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(Node); }
};
struct List : Allocator {
    NodeBase _M_node;
    void _M_init()
    {
        _M_node.next = &_M_node;
        _M_node.prev = &_M_node;
    }
    // _List_base::_M_clear (0xa3e78).
    __attribute__((noinline)) void _M_clear()
    {
        NodeBase* current = _M_node.next;
        while (current != &_M_node) {
            NodeBase* node = current;
            current = current->next;
            ::operator delete(node);
        }
    }
    void clear()
    {
        _M_clear();
        _M_init();
    }
    bool empty() const { return _M_node.next == &_M_node; }
    // size (0xa3e60).
    __attribute__((noinline)) unsigned int size() const
    {
        return distance(ConstIterator(_M_node.next), ConstIterator(&_M_node));
    }
    const AchievementManager::Achievement*& front() { return static_cast<Node*>(_M_node.next)->value; }
    // push_back (0xa4080).
    __attribute__((noinline)) void push_back(const AchievementManager::Achievement* const& value)
    {
        Node* node = allocate(1);
        // The library's placement new is throw(): it tests the address.
        const AchievementManager::Achievement** data = &node->value;
        if (data != 0)
            *data = value;
        _ZNSt15_List_node_base4hookEPS_(node, &_M_node);
    }
    // pop_front (0xa4030).
    __attribute__((noinline)) void pop_front()
    {
        NodeBase* node = _M_node.next;
        _ZNSt15_List_node_base6unhookEv(node);
        ::operator delete(node);
    }
};
}
#define WCH_COMPLETED_LIST (*reinterpret_cast<achievement_list_detail::List*>(&AchievementManager::s_completedAchievements))
#endif

AchievementManager* AchievementManager::s_achievementManager;
int AchievementManager::s_statCount;
int AchievementManager::s_ruleCount;
AchievementManager::CompletedNodeBase AchievementManager::s_completedAchievements;
int AchievementManager::s_achievementCount;
AchievementManager::Stat* AchievementManager::s_stats;
AchievementManager::AchievementRule* AchievementManager::s_rules;
AchievementManager::Achievement* AchievementManager::s_achievements;

int AchievementManager::Stat::getValue() const
{
    return value;
}

AchievementManager::Achievement* AchievementManager::getAchievementFromID(int id) const
{
    return &s_achievements[id];
}

AchievementManager::AchievementRule* AchievementManager::getAchievementRuleFromID(int id) const
{
    return &s_rules[id];
}

AchievementManager::Stat* AchievementManager::getStatFromID(int id) const
{
    return &s_stats[id];
}

// Read-only ABI view of the native four-byte getter. Keep the conservative
// member declaration for its other existing call sites.
extern "C" int _ZNK18AchievementManager4Stat8getValueEv(const AchievementManager::Stat*) __attribute__((pure));

bool AchievementManager::evaluateRule(AchievementRule& rule) const
{
#if defined(__APPLE__)
    if (rule.flags & 2)
        return true;
    // The iPad inlines getStatFromID and getValue; case order sets block order.
    Stat* stat = getStatFromID(rule.statID);
    bool result;
    switch (rule.operation) {
    case 3:
        result = stat->getValue() >= rule.threshold;
        break;
    case 5:
        result = stat->getValue() <= rule.threshold;
        break;
    case 1:
        result = stat->getValue() == rule.threshold;
        break;
    case 2:
        result = stat->getValue() > rule.threshold;
        break;
    case 4:
        result = stat->getValue() < rule.threshold;
        break;
    case 8:
        result = (rule.threshold & stat->getValue()) == rule.threshold;
        break;
    default:
        return false;
    }
    if (result)
        rule.flags |= 2;
    return result;
#else
    if (rule.flags & 2)
        return true;
    Stat* stat = getStatFromID(rule.statID);
    switch (rule.operation) {
    case 1:
        if (__builtin_expect(rule.threshold == _ZNK18AchievementManager4Stat8getValueEv(stat), 0)) break;
        return false;
    case 2:
        if (__builtin_expect(rule.threshold < _ZNK18AchievementManager4Stat8getValueEv(stat), 0)) break;
        return false;
    case 3:
        if (__builtin_expect(rule.threshold <= _ZNK18AchievementManager4Stat8getValueEv(stat), 0)) break;
        return false;
    case 4:
        if (__builtin_expect(rule.threshold > _ZNK18AchievementManager4Stat8getValueEv(stat), 0)) break;
        return false;
    case 5:
        if (__builtin_expect(rule.threshold >= _ZNK18AchievementManager4Stat8getValueEv(stat), 0)) break;
        return false;
    case 8: {
        int value = stat->getValue();
        int mask = rule.threshold;
        value &= mask;
        if (__builtin_expect(value == mask, 0)) break;
        return false;
    }
    default:
        return false;
    }
    rule.flags |= 2;
    return true;
#endif
}

bool AchievementManager::evaluate(Achievement& achievement) const
{
    for (int i = 0; i < achievement.ruleCount; ++i) {
        if (!evaluateRule(s_rules[achievement.rules[i]]))
            return false;
    }
    achievement.flags |= 2;
    return true;
}

bool AchievementManager::IsAchievementCompleted(int id)
{
    return (s_achievements[id].flags & 2) != 0;
}

int AchievementManager::GetNumAchievementCompleted()
{
    int completed = 0;
    int i = 0;
    for (; i < s_achievementCount; ++i) {
        if (s_achievements[i].flags & 2)
            ++completed;
    }
    return completed;
}

AchievementManager* AchievementManager::setup()
{
    static AchievementManager man;
    return &man;
}

void AchievementManager::updateProgressStat()
{
    int missions = s_stats[49].value;
    int completed = GetNumAchievementCompleted();
    Stat& progress = s_stats[0];
    if (missions > 63)
        missions = 63;
    float missionProgress = missions * 90 / 63.0;
    float achievementProgress = completed * 10 / double(s_achievementCount);
    progress.value = missionProgress + achievementProgress;
}

void AchievementManager::resetNumMissionStat()
{
    s_stats[24].value = 0;
    s_stats[49].value = 0;
    s_achievements[0].flags &= ~2;
    s_achievements[1].flags &= ~2;
    s_achievements[2].flags &= ~2;
    s_achievements[3].flags &= ~2;
    s_achievements[4].flags &= ~2;
    s_achievements[5].flags &= ~2;
    updateProgressStat();
}

bool AchievementManager::hasNewCompletedAchievements()
{
#if defined(__APPLE__)
    return WCH_COMPLETED_LIST.size() != 0;
#else
    unsigned int count = 0;
    for (CompletedNodeBase* node = s_completedAchievements.next; node != &s_completedAchievements; node = node->next)
        ++count;
    return count != 0;
#endif
}

extern "C" {
static void __tcf_4(void*)
{
#if defined(__APPLE__)
    WCH_COMPLETED_LIST._M_clear();
#else
    typedef stlp_priv::_List_base<const AchievementManager::Achievement*, std::allocator<const AchievementManager::Achievement*> > ListBase;
    reinterpret_cast<ListBase*>(&AchievementManager::s_completedAchievements)->clear();
#endif
}

}

#include "../core/Array.h"

void AchievementManager::init()
{
    for (int i = 0; i < s_ruleCount; ++i) {
        Stat& stat = s_stats[s_rules[i].statID];
        const int id = i;
        reinterpret_cast<irr::core::array<int>*>(&stat.rules)->push_back(id);
    }
    for (int i = 0; i < s_achievementCount; ++i) {
        Achievement& achievement = s_achievements[i];
        for (int j = 0; j < achievement.ruleCount; ++j) {
            AchievementRule& rule = s_rules[achievement.rules[j]];
            const int id = i;
            reinterpret_cast<irr::core::array<int>*>(&rule.achievements)->push_back(id);
        }
    }
}

void AchievementManager::addCompletedAchievement(Achievement* achievement)
{
#if defined(__APPLE__)
    const Achievement* value = achievement;
    WCH_COMPLETED_LIST.push_back(value);
#else
    typedef stlp_priv::_List_node<const Achievement*> Node;
    std::allocator<Node>& allocator = *reinterpret_cast<std::allocator<Node>*>(&s_completedAchievements);
    Node* node = allocator.allocate(1);
    node->_M_data = achievement;
    CompletedNodeBase* position = &s_completedAchievements;
    CompletedNodeBase* prev = position->prev;
    node->base.next = position;
    node->base.prev = prev;
    prev->next = &node->base;
    position->prev = &node->base;
#endif
    if (GSLoading::isGameLoaded())
        updateProgressStat();
}

void AchievementManager::completeAchievement(int id)
{
    Achievement& achievement = s_achievements[id];
    achievement.flags |= 2;
    addCompletedAchievement(&achievement);
}

void AchievementManager::setNextAchievementAsCompleted()
{
    for (int i = 0; i < s_achievementCount; ++i) {
        if (!(s_achievements[i].flags & 2)) {
            completeAchievement(i);
            return;
        }
    }
}

void AchievementManager::checkAchievement(int id)
{
    Achievement& achievement = s_achievements[id];
    if (!(achievement.flags & 2) && evaluate(achievement))
        addCompletedAchievement(&achievement);
}

void Structs::Stat::Read(DataStream& stream)
{
    fields[0] = stream.ReadInt();
    fields[1] = stream.ReadInt();
    fields[2] = stream.ReadInt();
}

void Structs::AchievementRule::Read(DataStream& stream)
{
    fields[0] = stream.ReadInt();
    fields[1] = stream.ReadInt();
    fields[2] = stream.ReadInt();
}

void Structs::Achievement::Read(DataStream& stream)
{
    id = stream.ReadInt();
    ruleCount = stream.ReadInt();
    rules = new int[ruleCount];
    for (int i=0; i<ruleCount; ++i)
        rules[i] = stream.ReadInt();
    unknown12 = stream.ReadInt();
    unknown16 = stream.ReadInt();
}

void AchievementManager::load(const char* name)
{
    ResStream resource(name, 1);
#if defined(__APPLE__)
    // The iPad inlines the empty DataStream destructor.
    DataStream stream(resource, DataStream::BigEndian);
#else
    unsigned int streamStorage[sizeof(DataStream) / sizeof(unsigned int)];
    DataStream& stream = *new (streamStorage) DataStream(resource, DataStream::BigEndian);
#endif
    s_ruleCount = stream.ReadInt();
    s_rules = new AchievementRule[s_ruleCount];
    for (int i = 0; i < s_ruleCount; ++i) {
        stream.ReadInt();
        reinterpret_cast<Structs::AchievementRule*>(&s_rules[i])->Read(stream);
    }
    s_achievementCount = stream.ReadInt();
    s_achievements = new Achievement[s_achievementCount];
    for (int i = 0; i < s_achievementCount; ++i) {
        stream.ReadInt();
        reinterpret_cast<Structs::Achievement*>(&s_achievements[i])->Read(stream);
    }
    s_statCount = stream.ReadInt();
    s_stats = new Stat[s_statCount];
    for (int i = 0; i < s_statCount; ++i) {
        stream.ReadInt();
        reinterpret_cast<Structs::Stat*>(&s_stats[i])->Read(stream);
    }
#if !defined(__APPLE__)
    _ZN10DataStreamD1Ev(&stream);
#endif
}

#if defined(__APPLE__)
char* AchievementManager::Stat::formatString(char* buffer) const
{
    switch (format) {
    case 0: case 1: {
        StringManager* strings = Application::GetInstance()->GetStringManager();
        strcpy(buffer, strings->formatAmount(getValue(), true, format == 1));
        break;
    }
    case 2:
        sprintf(buffer, "%i%", getValue() <= 0);
        break;
    case 3: {
        int total = getValue();
        int minutes = total / 60;
        int hours = minutes / 60;
        sprintf(buffer, "%02i:%02i:%02i", hours, minutes % 60, total % 60);
        break;
    }
    }
    return buffer;
}
#else
char* AchievementManager::Stat::formatString(char* buffer) const
{
    static const char percentFormat[] = "%i%";
    static const char timeFormat[] = "%02i:%02i:%02i";
    switch (format) {
    case 0: case 1: {
        StringManager* strings = Application::GetInstance()->GetStringManager();
        strcpy(buffer, strings->formatAmount(getValue(), true, format == 1));
        break;
    }
    case 2:
        sprintf(buffer, percentFormat, getValue() <= 0);
        break;
    case 3: {
        int total = getValue();
        int minutes = total / 60;
        int hours = minutes / 60;
        sprintf(buffer, timeFormat, hours, minutes % 60, total % 60);
        break;
    }
    }
    return buffer;
}
#endif

void AchievementManager::reset()
{
    for (int i = 0; i < s_statCount; ++i)
        s_stats[i].value = 0;
    for (int i = 0; i < s_ruleCount; ++i)
        s_rules[i].flags &= ~2;
    for (int i = 0; i < s_achievementCount; ++i)
        s_achievements[i].flags &= ~2;
#if defined(__APPLE__)
    WCH_COMPLETED_LIST.clear();
#else
    typedef stlp_priv::_List_base<const Achievement*, std::allocator<const Achievement*> > ListBase;
    reinterpret_cast<ListBase*>(&s_completedAchievements)->clear();
#endif
}

void AchievementManager::updateRule(int id)
{
    if (evaluateRule(s_rules[id])) {
        int count = s_rules[id].achievements.used;
        for (int i = 0; i < count; ++i)
            checkAchievement(s_rules[id].achievements.data[i]);
    }
}

void AchievementManager::updateStat(int id)
{
    int count = s_stats[id].rules.used;
    for (int i = 0; i < count; ++i)
        updateRule(s_stats[id].rules.data[i]);
}

void AchievementManager::setMaxStat(int id, int value)
{
    if (s_stats[id].getValue() < value) {
        s_stats[id].value = value;
        updateStat(id);
    }
}

void AchievementManager::recordJump(int value)
{
    setMaxStat(16, value);
}

void AchievementManager::recordDamage(int value)
{
    // Retail evaluates this accessor before and after updating the maximum.
    s_stats[18].getValue();
    setMaxStat(18, value);
    s_stats[18].getValue();
}

void AchievementManager::recordVehicleSpeed(int value)
{
    setMaxStat(14, value);
}

void AchievementManager::updateMaskStat(int id, int bit)
{
    s_stats[id].value |= 1 << bit;
    updateStat(id);
}

void AchievementManager::recordOnJump(int bit)
{
    updateMaskStat(41, bit);
}

void AchievementManager::recordShopCarRental(int bit)
{
    updateMaskStat(38, bit);
}

void AchievementManager::recordShopWeapon(int bit)
{
    updateMaskStat(37, bit);
}

void AchievementManager::recordWeapon(int type, bool locked)
{
    if (!locked)
        s_stats[28].value |= 1 << type;
    else
        s_stats[28].value &= ~(1 << type);
    updateStat(28);
}

void AchievementManager::recordWantedLevel(int value)
{
    s_stats[26].value = value;
    updateStat(26);
}

void AchievementManager::incrementStat(int id, int amount)
{
    s_stats[id].value += amount;
    updateStat(id);
}

void AchievementManager::recordMissionEnded()
{
    incrementStat(49, 1);
    updateProgressStat();
}

void AchievementManager::recordDeliverySideMission()
{
    incrementStat(48, 1);
}

void AchievementManager::recordAmbulanceSideMission()
{
    incrementStat(47, 1);
}

void AchievementManager::recordTaxiSideMission()
{
    incrementStat(46, 1);
}

void AchievementManager::recordEndChapter()
{
    incrementStat(24, 1);
}

void AchievementManager::recordDrift(int value)
{
    setMaxStat(15, value);
    incrementStat(43, 1);
}

void AchievementManager::recordRanOverPed()
{
    incrementStat(20, 1);
}

void AchievementManager::recordBadgesEscaped(int count)
{
    incrementStat(22, count);
}

void AchievementManager::recordNbArrests()
{
    incrementStat(23, 1);
}

void AchievementManager::recordCarStolen(int type)
{
    incrementStat(21, 1);
    s_stats[29].value |= 1 << type;
    updateStat(29);
}

void AchievementManager::recordKmDriven()
{
    incrementStat(17, 1);
}

void AchievementManager::recordRepair(int value)
{
    incrementStat(13, 1);
    setMaxStat(19, value);
}

void AchievementManager::recordDestroyedVehicle(const Vehicle&)
{
    incrementStat(12, 1);
    s_stats[12].getValue();
}

void AchievementManager::recordCashSpent(int amount)
{
    incrementStat(11, amount);
}

void AchievementManager::recordArmor(const Item& item)
{
    incrementStat(7, 1);
    updateMaskStat(40, item.getId());
}

void AchievementManager::recordHealthPack(const Item& item)
{
    incrementStat(6, 1);
    updateMaskStat(39, item.getId());
}

void AchievementManager::recordMissionCash(int amount)
{
    incrementStat(8, amount);
    incrementStat(9, amount);
}

void AchievementManager::recordDroppedCash(int amount)
{
    incrementStat(8, amount);
    incrementStat(10, amount);
}

void AchievementManager::recordDeath(Character& character)
{
    if (character.isPlayer()) {
        incrementStat(5, 1);
        return;
    }
    NPC& npc = static_cast<NPC&>(character);
#if defined(__APPLE__)
    // Case order: retail places the cop test first, then the shared stat blocks.
    switch (npc.category428) {
    case 5: case 6:
        if (npc.isCop())
            incrementStat(4, 1);
        else
            incrementStat(3, 1);
        break;
    case 3:
        incrementStat(4, 1);
        break;
    case 2:
        incrementStat(3, 1);
        break;
    case 0: case 1:
        incrementStat(2, 1);
        break;
    }
#else
    switch (npc.category428) {
    case 0: case 1:
        incrementStat(2, 1);
        break;
    case 2:
        incrementStat(3, 1);
        break;
    case 3:
        incrementStat(4, 1);
        break;
    case 5: case 6:
        if (npc.isCop())
            incrementStat(4, 1);
        else
            incrementStat(3, 1);
        break;
    }
#endif
    incrementStat(1, 1);
}

const AchievementManager::Achievement* AchievementManager::popCompletedAchievement()
{
#if defined(__APPLE__)
    const Achievement* achievement = 0;
    // The test reads the sentinel, pop_front the list view: retail loads the address twice.
    CompletedNodeBase* node = s_completedAchievements.next;
    if (node != &s_completedAchievements) {
        achievement = static_cast<CompletedNode*>(node)->value;
        WCH_COMPLETED_LIST.pop_front();
    }
    return achievement;
#else
    const Achievement* achievement = 0;
    CompletedNodeBase* node = s_completedAchievements.next;
    if (node != &s_completedAchievements) {
        achievement = static_cast<CompletedNode*>(node)->value;
        CompletedNodeBase* next = node->next;
        CompletedNodeBase* prev = node->prev;
        prev->next = next;
        next->prev = prev;
        ::operator delete(node);
    }
    return achievement;
#endif
}

#if defined(__APPLE__)
#include "../core/IPadSdkStartup.h"
// std::list's constructor: the sentinel is value-initialised, then linked to itself.
struct StartupListNode {
    struct Links { void* next; void* prev; } links;
    StartupListNode() : links()
    {
        links.next = this;
        links.prev = this;
    }
};
#endif

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_3,
        new (&AchievementManager::s_completedAchievements) StartupListNode;
        __cxa_atexit(__tcf_4, 0, &__dso_handle);
        AchievementManager::s_achievementManager = AchievementManager::setup();)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, AchievementStartup::empty);
        __aeabi_atexit(0, __tcf_3, &__dso_handle);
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
        AchievementManager::s_completedAchievements.next = &AchievementManager::s_completedAchievements;
        AchievementManager::s_completedAchievements.prev = &AchievementManager::s_completedAchievements;
        __aeabi_atexit(0, __tcf_4, &__dso_handle);
        AchievementManager::s_achievementManager = AchievementManager::setup();
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN18AchievementManager11s_statCountE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN18AchievementManager11s_statCountE;
static void _GLOBAL__I__ZN18AchievementManager11s_statCountE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}


extern "C" {
static void __tcf_3(void*)
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}

}

typedef char AchievementStatExtent[sizeof(AchievementManager::Stat) == 36 ? 1 : -1];
typedef char AchievementRuleExtent[sizeof(AchievementManager::AchievementRule) == 36 ? 1 : -1];
typedef char AchievementExtent[sizeof(AchievementManager::Achievement) == 24 ? 1 : -1];

#if !defined(__APPLE__)
// Android layouts; the iPad's differ (docs/IPAD.md) and its bytes check them.
typedef char AchievementCharacterExtent[sizeof(Character) == 296 ? 1 : -1];
typedef char AchievementNPCExtent[sizeof(NPC) == 456 ? 1 : -1];
#endif

typedef char AchievementLinkExtent[sizeof(AchievementManager::IDLinks) == 20 ? 1 : -1];

typedef char SerializedStatExtent[sizeof(Structs::Stat) == 12 ? 1 : -1];
typedef char SerializedRuleExtent[sizeof(Structs::AchievementRule) == 12 ? 1 : -1];
typedef char SerializedAchievementExtent[sizeof(Structs::Achievement) == 20 ? 1 : -1];

typedef char AchievementQueueRootExtent[sizeof(AchievementManager::CompletedNodeBase) == 8 ? 1 : -1];
typedef char AchievementQueueNodeExtent[sizeof(AchievementManager::CompletedNode) == 12 ? 1 : -1];

void AchievementManager::clear()
{
    delete[] s_stats;
    delete[] s_rules;
    delete[] s_achievements;
}
