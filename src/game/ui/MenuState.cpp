/*
 * MenuState
 *
 * Original file: MenuState.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of MenuState.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
// The button-name prefix is the retail string menufx.cpp defines.
extern const char widgetButtonPrefix[] __attribute__((visibility("hidden")));
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "../core/LocalStartupText.h"
#include "../core/NativeStdio.h"
#include "../core/NativeStrings.h"
#include "../ai/StateMachine.h"
#include "MenuDialogs.h"
#include "MainMenu.h"
#include "../hud/MenuManager.h"
#include "../hud/CHudManager.h"
#include "../meta/Achievements.h"
#include "../audio/SoundManager.h"
#include "../app/Application.h"
#include "../persistence/DataStream.h"
#include "../persistence/FileStream.h"
#include "../persistence/SaveGame.h"
#include "../world/ResStream.h"
#include "../rendering/GS3DStuff.h"
#include "../scripting/ScriptManager.h"
#include "../missions/Mission.h"
#include "../characters/PlayerTest.h"
#include "../combat/WeaponManager.h"
#if defined(__APPLE__)
#include "../rendering/CharacterVisibility.h"
#endif

#if defined(__APPLE__)
// iPad: these destructors are weak inline (coalesced, each clone a full body).
#define IPAD_DTOR inline
// iPad: the intermediate menu destructors stay out of line in their derived ones.
#define IPAD_BASE_DTOR __attribute__((noinline))
#else
#define IPAD_DTOR
#define IPAD_BASE_DTOR
#endif

extern "C" {
void _ZN11MenuManager3popEb(MenuManager* manager, bool restoreFocus);
void _ZN11MenuManager10clearFocusEv(MenuManager* manager);
void _ZN11MenuManager17allowCheatsUnlockEb(MenuManager* manager, bool allow);
void _ZN7Widgets5Title7SetIconEPKc(void* title, const char* icon);
void _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(void* menu, int button, bool active);
void _ZN7Widgets6IGMenu11HideButtonsEv(void* menu);
void _ZN7Widgets6IGMenu12SetTitleTextEi(void* menu, int text);
void _ZN7Widgets6Arrows12SetPageCountEiib(MenuWidget* arrows, int count, int page, bool enabled);
void _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(void* menu, int button, int text, bool enabled);
void _ZN7Widgets6IGMenu17SetBackButtonTextEi(void* menu, int text);
void _ZN7Widgets6IGMenu9GoToFrameEPKc(void* menu, const char* frame);
void _ZN7Widgets8BlackBox8SetStateENS0_6eStateE(void* box, int state);
extern int _ZN11MenuManager20s_CarRentalDataCountE;
bool _ZN9GSLoading12isGameLoadedEv();
void _ZN7Widgets7Volumes11SetPlaylistEi(MenuWidget* widget, int playlist);
void _ZN7Widgets10Corruption14SetWantedLevelEi(MenuWidget* widget, int level);
}

namespace Menus {
} // namespace Menus
#include "InGameMenu.h"
namespace Menus {


class Infos : public InGameMenu {
public:
    explicit Infos(const char* name);
    virtual inline ~Infos() __attribute__((used));
    virtual void GotFocus();
    virtual void Update();
    virtual bool Notify(const MenuWidget* widget, int event);

protected:
    bool unknown104;
    bool unknown105;
};

class InfoStatistics : public Infos {
public:
    InfoStatistics();
    virtual IPAD_DTOR ~InfoStatistics();
    virtual void GotFocus();
    virtual void OnFSCommand(const char* command, const char* args);
};

class InfoAchievements : public Infos {
public:
    InfoAchievements();
    virtual IPAD_DTOR ~InfoAchievements();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void OnFSCommand(const char* command, const char* args);
    virtual bool Notify(const MenuWidget* widget, int event);
};

class InfoAbout : public Infos {
public:
    InfoAbout();
    virtual IPAD_DTOR ~InfoAbout();
    virtual void GotFocus();
    virtual void OnFSCommand(const char* command, const char* args);
};

class InfoHelp : public Infos {
public:
    InfoHelp();
    virtual IPAD_DTOR ~InfoHelp();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

struct HelpCategory {
    int title;
    int firstPage;
    int endPage;
};

static const HelpCategory s_helpCategories[] = {
#if defined(__APPLE__)
    // iPad text ids (table at 0x48fed4).
    {4192, 4193, 4194},
    {4195, 4196, 4199},
    {4200, 4201, 4204},
    {4205, 4206, 4207},
    {4208, 4209, 4211},
    {4218, 4219, 4220},
#else
    {4193, 4194, 4195},
    {4196, 4197, 4200},
    {4201, 4202, 4205},
    {4206, 4207, 4208},
    {4209, 4210, 4212},
    {4219, 4220, 4221},
#endif
};
static int s_helpPageCount;

} // namespace Menus
#include "OptionGameSettings.h"
namespace Menus {


class OptionLanguage : public Options {
public:
    OptionLanguage();
    virtual IPAD_DTOR ~OptionLanguage();
    virtual void GotFocus();
};

class OptionControls : public Options {
public:
    OptionControls();
    virtual IPAD_DTOR ~OptionControls();
    virtual void GotFocus();
#if defined(__APPLE__)
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
    void Refresh();

private:
    int unknown104;
#endif
};

class OptionVolumes : public Options {
public:
    OptionVolumes();
    virtual IPAD_DTOR ~OptionVolumes();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);

protected:
    int selectedChannel;
};

class Services : public InGameMenu {
public:
    explicit Services(const char* name);
    virtual inline ~Services() __attribute__((used)) IPAD_BASE_DTOR;
    virtual void GotFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

class ServiceCorruption : public Services {
public:
    ServiceCorruption();
    virtual IPAD_DTOR ~ServiceCorruption();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

class ServiceMissions : public Services {
public:
    ServiceMissions();
    virtual IPAD_DTOR ~ServiceMissions();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

class Tutorial : public MenuState {
public:
    explicit Tutorial(const char* name);
    virtual inline ~Tutorial();
    virtual void Show();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};



class Splash : public MenuState {
public:
    Splash();
    virtual IPAD_DTOR ~Splash();
};

#if defined(__APPLE__)
// iPad-only in-game controls state ("IGControlsMenu", widget 32).
class IGControlsMenu : public MenuState {
public:
    IGControlsMenu();
    virtual inline ~IGControlsMenu();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};
#endif

class ServiceCarRental : public Services {
public:
    explicit ServiceCarRental(const char* name);
    virtual inline ~ServiceCarRental() __attribute__((used));
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void Update();
    virtual bool Notify(const MenuWidget* widget, int event);

protected:
    float scale;
    int selectedVehicle;
};

class ServiceWeaponShop : public Services {
public:
    explicit ServiceWeaponShop(const char* name);
    void Refresh();
#if defined(__APPLE__)
    int GetEntryIndex(int item);
    int UpdateAvailability();
#endif
    virtual inline ~ServiceWeaponShop() __attribute__((used));
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void Update();
    virtual bool Notify(const MenuWidget* widget, int event);

protected:
    float scale;
    bool inGame;
    int selectedWeapon;
};

class Map : public InGameMenu {
public:
    Map();
    virtual IPAD_DTOR ~Map();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void Update();
    virtual void OnEvent(RenderFX::Event& event);
    virtual bool Notify(const MenuWidget* widget, int event);

protected:
    bool unknown104;
    bool unknown105;
    int inputDelay;
};

class Achievement : public MenuState {
public:
    Achievement();
    void SetAchievement(const AchievementManager::Achievement* achievement);
    virtual IPAD_DTOR ~Achievement();
    virtual void Show();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void Update();

protected:
    int displayTime;
};

class BlockingTutorial : public Tutorial {
public:
    BlockingTutorial();
    virtual IPAD_DTOR ~BlockingTutorial();
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

class InGameCarRental : public ServiceCarRental {
public:
    InGameCarRental();
    virtual IPAD_DTOR ~InGameCarRental();
    virtual void Hide();
    virtual void GotFocus();
};

class InGameWeaponShop : public ServiceWeaponShop {
public:
    InGameWeaponShop();
    virtual IPAD_DTOR ~InGameWeaponShop();
    virtual void Hide();
    virtual void GotFocus();
};

class CopBribe : public ConfirmPayment {
public:
    CopBribe();
#if !defined(__APPLE__)  // implicit on the iPad
    virtual ~CopBribe();
#endif
};

class CarRepair : public ConfirmPayment {
public:
    CarRepair();
#if !defined(__APPLE__)  // implicit on the iPad
    virtual ~CarRepair();
#endif
};
}

Menus::InGameMenu::InGameMenu(const char* name)
    : MenuState(name)
{
#if defined(__APPLE__)
    // Aggregate initialiser: retail copies the pair from a constant.
    int ids[2] = {27, 1};
#else
    int ids[2];
    ids[0] = 27;
    ids[1] = 1;
#endif
    widgetIds.append(ids, 2);
}

Menus::Infos::Infos(const char* name)
    : InGameMenu(name), unknown104(false)
{
#if defined(__APPLE__)
    // The iPad's info menus have no widget 19.
    int widgetId = 17;
    widgetIds.append(&widgetId, 1);
#else
    int ids[2];
    ids[0] = 17;
    ids[1] = 19;
    widgetIds.append(ids, 2);
#endif
}

static const char infoStatisticsName[] = "InfoStatistics";

Menus::InfoStatistics::InfoStatistics()
    : Infos(infoStatisticsName)
{
    unknown105 = true;
    const int widgetId = 12;
    widgetIds.append(&widgetId, 1);
}

static const char infoAchievementsName[] = "InfoAchievements";

Menus::InfoAchievements::InfoAchievements()
    : Infos(infoAchievementsName)
{
    unknown105 = true;
#if defined(__APPLE__)
    int ids[] = {11, 18, 15}; // The iPad copies the ids from __const.
#else
    int ids[3];
    ids[0] = 11;
    ids[1] = 18;
    ids[2] = 15;
#endif
    widgetIds.append(ids, 3);
}

static const char infoAboutName[] = "InfoAbout";

Menus::InfoAbout::InfoAbout()
    : Infos(infoAboutName)
{
    unknown105 = true;
    const int widgetId = 14;
    widgetIds.append(&widgetId, 1);
}

static const char infoHelpName[] = "InfoHelp";

Menus::InfoHelp::InfoHelp()
    : Infos(infoHelpName)
{
#if defined(__APPLE__)
    int ids[] = {18, 15, 13}; // The iPad copies the ids from __const.
#else
    int ids[3];
    ids[0] = 18;
    ids[1] = 15;
    ids[2] = 13;
#endif
    widgetIds.append(ids, 3);
    if (s_helpPageCount == 0) {
        for (unsigned i = 0; i < sizeof(s_helpCategories) / sizeof(s_helpCategories[0]); ++i)
            s_helpPageCount += s_helpCategories[i].endPage - s_helpCategories[i].firstPage;
    }
}

Menus::Options::Options(const char* name)
    : InGameMenu(name)
{
#if defined(__APPLE__)
    // The iPad has no widget 19.
    int widgetId = 17;
    widgetIds.append(&widgetId, 1);
#else
    int ids[2];
    ids[0] = 17;
    ids[1] = 19;
    widgetIds.append(ids, 2);
#endif
}

static const char optionGameSettingsName[] = "OptionGameSettings";
static const char scriptChapterStartupPath[] = "./ScriptChapterStartup.array";

Menus::OptionGameSettings::OptionGameSettings()
    : Options(optionGameSettingsName)
{
#if defined(__APPLE__)
    int ids[2] = { 18, 26 };
#else
    int ids[2];
    ids[0] = 18;
    ids[1] = 26;
#endif
    widgetIds.append(ids, 2);
    memset(selections, 0, sizeof(selections));
    ResStream resource(scriptChapterStartupPath, 1);
    DataStream stream(resource, DataStream::BigEndian);
    const int count = stream.ReadInt();
#if defined(__APPLE__)
    for (int i = 0; i < count; ++i)
        chapterStartup[i] = stream.ReadInt();
#else
    int* chapter = chapterStartup;
    for (int i = 0; i < count; ++i)
        *chapter++ = stream.ReadInt();
#endif
    stream.Stream::Close();
}

static const char optionLanguageName[] = "OptionLanguage";

Menus::OptionLanguage::OptionLanguage()
    : Options(optionLanguageName)
{
    const int widgetId = 9;
    widgetIds.append(&widgetId, 1);
}

static const char optionControlsName[] = "OptionControls";

Menus::OptionControls::OptionControls()
    : Options(optionControlsName)
{
#if defined(__APPLE__)
    int ids[] = {8, 18};
    widgetIds.append(ids, 2);
    unknown104 = 0;
#else
    const int widgetId = 8;
    widgetIds.append(&widgetId, 1);
#endif
}

static const char optionVolumesName[] = "OptionVolumes";

Menus::OptionVolumes::OptionVolumes()
    : Options(optionVolumesName), selectedChannel(-2)
{
    const int widgetId = 7;
    widgetIds.append(&widgetId, 1);
}

Menus::Services::Services(const char* name)
    : InGameMenu(name)
{
#if defined(__APPLE__)
    // The iPad has no widget 19.
    int widgetId = 17;
    widgetIds.append(&widgetId, 1);
#else
    int ids[2];
    ids[0] = 17;
    ids[1] = 19;
    widgetIds.append(ids, 2);
#endif
}

static const char serviceCorruptionName[] = "ServiceCorruption";

Menus::ServiceCorruption::ServiceCorruption()
    : Services(serviceCorruptionName)
{
#if defined(__APPLE__)
    int ids[] = {16, 5}; // The iPad copies the ids from __const.
#else
    int ids[2];
    ids[0] = 16;
    ids[1] = 5;
#endif
    widgetIds.append(ids, 2);
}

static const char serviceMissionsName[] = "ServiceMissions";

Menus::ServiceMissions::ServiceMissions()
    : Services(serviceMissionsName)
{
#if defined(__APPLE__)
    int ids[] = {6, 18, 15}; // The iPad copies the ids from __const.
#else
    int ids[3];
    ids[0] = 6;
    ids[1] = 18;
    ids[2] = 15;
#endif
    widgetIds.append(ids, 3);
}

Menus::Tutorial::Tutorial(const char* name)
    : MenuState(name)
{
    const int widgetId = 23;
    widgetIds.append(&widgetId, 1);
}

namespace {
inline int findWidgetId(const gameswf::array<int>& ids, int id)
{
    for (int i = 0; i < ids.size; ++i) {
        if (ids.elements[i] == id)
            return i;
    }
    return -1;
}
}

static const char mainMenuName[] = "MainMenu";

bool Menus::MainMenu::GameContinue() const
{
    return unknown104;
}

#if defined(__APPLE__)
// iPad (0xc88ac): only widget 0, and unknown106 stays uninitialized.
Menus::MainMenu::MainMenu()
    : MenuState(mainMenuName), unknown104(false), unknown105(false)
{
    const int widgetId = 0;
    widgetIds.append(&widgetId, 1);
}
#else
Menus::MainMenu::MainMenu()
    : MenuState(mainMenuName), unknown104(false), unknown105(false), unknown106(false)
{
    int ids[2];
    ids[0] = 0;
    ids[1] = 20;
    widgetIds.append(ids, 2);
}
#endif

static const char splashName[] = "Splash";

Menus::Splash::Splash()
    : MenuState(splashName)
{
    const int widgetId = 25;
    widgetIds.append(&widgetId, 1);
}

Menus::ServiceCarRental::ServiceCarRental(const char* name)
    : Services(name), scale(1.0f), selectedVehicle(-1)
{
#if defined(__APPLE__)
    int ids[] = {16, 3, 18};
#else
    int ids[3];
    ids[0] = 16;
    ids[1] = 3;
    ids[2] = 18;
#endif
    widgetIds.append(ids, 3);
}

Menus::ServiceWeaponShop::ServiceWeaponShop(const char* name)
    : Services(name), scale(1.0f), inGame(false), selectedWeapon(-1)
{
    int ids[] = {17, 16, 3, 18};
    widgetIds.append(ids, 4);
}

static const char mapName[] = "Map";

Menus::Map::Map()
    : InGameMenu(mapName), unknown104(false), unknown105(false), inputDelay(0)
{
#if defined(__APPLE__)
    int ids[2] = { 2, 4 };
#else
    int ids[2];
    ids[0] = 2;
    ids[1] = 4;
#endif
    widgetIds.append(ids, 2);
}

static const char achievementName[] = "Achievement";

Menus::Achievement::Achievement()
    : MenuState(achievementName), displayTime(0)
{
    const int widgetId = 10;
    widgetIds.append(&widgetId, 1);
}

static const char blockingTutorialName[] = "BlockingTutorial";

#if defined(__APPLE__)
namespace Menus {
inline __attribute__((noinline)) bool removeWidgetId(gameswf::array<int>* ids, const int& value);
}

// iPad (0xc937c): removes widget 23 through the weak helper (0xcd340).
Menus::BlockingTutorial::BlockingTutorial()
    : Tutorial(blockingTutorialName)
{
    gameswf::array<int>* ids = &widgetIds;
    const int tutorialId = 23;
    removeWidgetId(ids, tutorialId);
    const int widgetId = 24;
    ids->append(&widgetId, 1);
}
#else
Menus::BlockingTutorial::BlockingTutorial()
    : Tutorial(blockingTutorialName)
{
    gameswf::array<int>* ids = &widgetIds;
    const int index = findWidgetId(*ids, 23);
    if (index >= 0)
        ids->remove(index);
    const int widgetId = 24;
    ids->append(&widgetId, 1);
}
#endif

static const char inGameCarRentalName[] = "InGameCarRental";

Menus::InGameCarRental::InGameCarRental()
    : ServiceCarRental(inGameCarRentalName)
{
#if !defined(__APPLE__)
    // The iPad keeps widget 19 (iPad C2 0xc9100).
    gameswf::array<int>* ids = &widgetIds;
    const int index = findWidgetId(*ids, 19);
    if (index >= 0)
        ids->remove(index);
#endif
    scale = 0.75f;
}

static const char inGameWeaponShopName[] = "InGameWeaponShop";

Menus::InGameWeaponShop::InGameWeaponShop()
    : ServiceWeaponShop(inGameWeaponShopName)
{
#if !defined(__APPLE__)
    // The iPad keeps widget 19 (iPad C2 0xc91b0).
    gameswf::array<int>* ids = &widgetIds;
    const int index = findWidgetId(*ids, 19);
    if (index >= 0)
        ids->remove(index);
#endif
    scale = 0.75f;
    inGame = true;
}

static const char copBribeName[] = "CopBribe";

Menus::CopBribe::CopBribe()
    : ConfirmPayment(copBribeName)
{
}

static const char carRepairName[] = "CarRepair";


Menus::CarRepair::CarRepair()
    : ConfirmPayment(carRepairName)
{
}

#if defined(__APPLE__)
static const char igControlsMenuName[] = "IGControlsMenu";

Menus::IGControlsMenu::IGControlsMenu()
    : MenuState(igControlsMenuName)
{
    const int widgetId = 32;
    widgetIds.append(&widgetId, 1);
}
#endif

IPAD_DTOR Menus::MainMenu::~MainMenu()
{
}

IPAD_DTOR Menus::Splash::~Splash()
{
}

#if defined(__APPLE__)
inline Menus::IGControlsMenu::~IGControlsMenu()
{
}
#endif

#if !defined(__APPLE__)
inline Menus::ServiceCarRental::~ServiceCarRental()
{
}
#endif

inline Menus::ServiceWeaponShop::~ServiceWeaponShop()
{
}

IPAD_DTOR Menus::Map::~Map()
{
}

IPAD_DTOR Menus::Achievement::~Achievement()
{
}

IPAD_DTOR Menus::InGameCarRental::~InGameCarRental()
{
}

IPAD_DTOR Menus::InGameWeaponShop::~InGameWeaponShop()
{
}

#if !defined(__APPLE__)
Menus::CopBribe::~CopBribe()
{
}

Menus::CarRepair::~CarRepair()
{
}
#endif

inline Menus::InGameMenu::~InGameMenu()
{
}

#if !defined(__APPLE__)
inline Menus::Infos::~Infos()
{
}
#endif

inline Menus::Options::~Options()
{
}

inline Menus::Services::~Services()
{
}

inline Menus::Tutorial::~Tutorial()
{
}

IPAD_DTOR Menus::BlockingTutorial::~BlockingTutorial()
{
}

void MenuState::Show()
{
    depth = MenuManager::getInstance()->getDepth();
}

void Menus::Tutorial::Show()
{
    MenuState::Show();
    SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
    sound->unknown316fc(213, false, 0, true);
#else
    sound->unknown140 = true;
    sound->playEx(213, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
}

IPAD_DTOR Menus::InfoStatistics::~InfoStatistics()
{
}

IPAD_DTOR Menus::InfoAchievements::~InfoAchievements()
{
}

IPAD_DTOR Menus::InfoHelp::~InfoHelp()
{
}

IPAD_DTOR Menus::InfoAbout::~InfoAbout()
{
}

IPAD_DTOR Menus::OptionGameSettings::~OptionGameSettings()
{
}

IPAD_DTOR Menus::OptionLanguage::~OptionLanguage()
{
}

#if defined(__APPLE__)
// iPad: these two are defined here because the inliner breaks ties by definition order.
inline Menus::ServiceCarRental::~ServiceCarRental()
{
}
#endif

IPAD_DTOR Menus::OptionControls::~OptionControls()
{
}

IPAD_DTOR Menus::OptionVolumes::~OptionVolumes()
{
}

#if defined(__APPLE__)
inline Menus::Infos::~Infos()
{
}
#endif

IPAD_DTOR Menus::ServiceCorruption::~ServiceCorruption()
{
}

IPAD_DTOR Menus::ServiceMissions::~ServiceMissions()
{
}

void MenuFX::State::Create()
{
}

MenuState::~MenuState()
{
#if defined(__APPLE__)
    // iPad: release_buffer is inline here.
    widgetIds.resize(0);
    widgetIds.reserve(0);
#else
    widgetIds.release_buffer();
#endif
}

inline Menus::Dialog::~Dialog()
{
}

#if !defined(__APPLE__)
inline Menus::Confirm::~Confirm()
{
}

inline Menus::ConfirmPayment::~ConfirmPayment()
{
}
#endif

inline MenuFX::State::State(const char* stateName)
{
    __builtin_strcpy(name, stateName);
    firstCharacter.set_ref(0);
    secondCharacter.set_ref(0);
    unknown80 = 0;
}

MenuState::MenuState(const char* name)
    : MenuFX::State(name), widgetIds(), unknown96(false), depth(0)
{
}

Menus::Dialog::Dialog(const char* name)
    : MenuState(name)
{
}

Menus::Confirm::Confirm(const char* name)
    : Dialog(name), confirmed(false)
{
    const int widgetId = 21;
    widgetIds.append(&widgetId, 1);
}

#if defined(__APPLE__)
namespace Menus {
// iPad: out-of-line weak helper (0xcd340) removing the first element equal to value.
inline __attribute__((noinline)) bool removeWidgetId(gameswf::array<int>* ids, const int& value)
{
    for (int i = 0; i < ids->size; ++i) {
        if (ids->elements[i] == value) {
            ids->remove(i);
            return true;
        }
    }
    return false;
}
}

Menus::ConfirmPayment::ConfirmPayment(const char* name)
    : Confirm(name)
{
    gameswf::array<int>* ids = &widgetIds;
    const int confirmId = 21;
    removeWidgetId(ids, confirmId);
    const int widgetId = 28;
    ids->append(&widgetId, 1);
}
#else
Menus::ConfirmPayment::ConfirmPayment(const char* name)
    : Confirm(name)
{
    gameswf::array<int>* ids = &widgetIds;
    int index = -1;
    for (int i = 0; i < ids->size; ++i) {
        if (ids->elements[i] == 21) {
            index = i;
            break;
        }
    }
    if (index >= 0)
        ids->remove(index);
    const int widgetId = 28;
    ids->append(&widgetId, 1);
}
#endif

void MenuFX::State::Show()
{
}

void MenuFX::State::Hide()
{
}

void MenuFX::State::GotFocus()
{
}

void MenuFX::State::LostFocus()
{
}

void MenuFX::State::Update()
{
}

void MenuFX::State::Update(int)
{
    Update();
}

void MenuFX::State::OnEvent(RenderFX::Event&)
{
}

void MenuFX::State::OnFSCommand(const char*, const char*)
{
}

bool MenuFX::State::CanHandleEvent(RenderFX::Event&)
{
    return true;
}

bool MenuState::IsModal() const
{
    return false;
}

bool Menus::Confirm::IsModal() const
{
    return true;
}

bool MenuState::Notify(const MenuWidget*, int)
{
    return false;
}

int MenuState::GetDepth() const
{
    return depth;
}

void MenuState::Update()
{
}

void MenuState::Create()
{
}

void MenuState::LostFocus()
{
}

namespace {
struct MenuWidgetTable {
#if defined(__APPLE__)
    // The iPad's MenuManager keeps its widget array at +0x1d8 (MenuManager.h).
    unsigned char prefix[0x1d8];
#else
    unsigned char prefix[0x1a4];
#endif
    void** widgets;
    int count;
};

inline void* getWidgetByIndex(MenuManager* manager, int index)
{
    const MenuWidgetTable& table =
        *reinterpret_cast<const MenuWidgetTable*>(manager);
#if defined(__APPLE__)
    // iPad: the lower bound is visible only where the index is not constant (OnEvent).
    return index >= 0 && index < table.count ? table.widgets[index] : 0;
#else
    return index < table.count ? table.widgets[index] : 0;
#endif
}

inline void* getWidgetByIndex(int index)
{
    return getWidgetByIndex(MenuManager::getInstance(), index);
}
}

void Menus::InGameMenu::GotFocus()
{
    MenuState::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(1))->SetListener(this);
}

void Menus::InfoStatistics::GotFocus()
{
    Infos::GotFocus();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(1), 1, true);
}

void Menus::InfoAchievements::GotFocus()
{
    Infos::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(this);
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, 3, 0, !unknown104);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 0, true);
}

void Menus::InfoAbout::GotFocus()
{
    Infos::GotFocus();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(1), 3, true);
}

void Menus::InfoHelp::GotFocus()
{
    Infos::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(this);
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, s_helpPageCount, 0, !unknown104);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 2, true);
}

static const char fourButtonMenuFrame[] = "Show4";
static const char infosMenuFrame[] = "Show5";

namespace {
template <int first, int second, int third, int fourth, int title, bool showFifthSlot>
inline void configureFourButtonMenu(MenuManager* manager)
{
    void* menu = getWidgetByIndex(manager, 1);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 0, first, true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 1, second, true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 2, third, true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 3, fourth, true);
    _ZN7Widgets6IGMenu12SetTitleTextEi(menu, title);
    _ZN7Widgets6IGMenu17SetBackButtonTextEi(menu, PLATFORM_TEXT_ID(0x1027, 0x1025));
    _ZN7Widgets6IGMenu9GoToFrameEPKc(menu, showFifthSlot ? infosMenuFrame : fourButtonMenuFrame);
    _ZN7Widgets8BlackBox8SetStateENS0_6eStateE(getWidgetByIndex(manager, 27), 0);
}
}

void Menus::Infos::GotFocus()
{
#if defined(__APPLE__)
    g_infosGotFocus = true;
    InGameMenu::GotFocus();
    g_infosGotFocus = false;
#else
    InGameMenu::GotFocus();
#endif
    MenuManager* manager = MenuManager::getInstance();
    static_cast<MenuState*>(manager->getState(mapName))->GetDepth();
    configureFourButtonMenu<PLATFORM_TEXT_ID(0x105e, 0x105d), PLATFORM_TEXT_ID(0x105f, 0x105e), PLATFORM_TEXT_ID(0x1060, 0x105f), PLATFORM_TEXT_ID(0x100e, 0x100f), PLATFORM_TEXT_ID(0x1037, 0x1035), true>(manager);
}

void Menus::Options::GotFocus()
{
    InGameMenu::GotFocus();
    configureFourButtonMenu<PLATFORM_TEXT_ID(0x1011, 0x1012), 0x100d, 0x1000, PLATFORM_TEXT_ID(0x1017, 0x1018), PLATFORM_TEXT_ID(0x1036, 0x1034), false>(MenuManager::getInstance());
}

void Menus::Services::GotFocus()
{
    InGameMenu::GotFocus();
    configureFourButtonMenu<PLATFORM_TEXT_ID(0x103d, 0x103b), PLATFORM_TEXT_ID(0x1039, 0x1037), PLATFORM_TEXT_ID(0x103a, 0x1038), PLATFORM_TEXT_ID(0x103c, 0x103a), PLATFORM_TEXT_ID(0x1035, 0x1033), false>(MenuManager::getInstance());
}

namespace {
inline __attribute__((always_inline)) int settingsPageCount(const MenuManager* manager)
{
#if defined(__APPLE__)
    // The iPad's game settings have one more page.
    return _ZN9GSLoading12isGameLoadedEv() && manager->areCheatsUnlocked() ? 8 : 2;
#else
    return _ZN9GSLoading12isGameLoadedEv() && manager->areCheatsUnlocked() ? 7 : 1;
#endif
}
}

Menus::OptionGameSettings::stGameSetting::eOrientation Menus::OptionGameSettings::GetOrientation()
{
    if (GS3DStuff::b_isAutoOri)
        return stGameSetting::OrientationAuto;
    return GS3DStuff::s_orientation == 3 ? stGameSetting::Orientation0 : stGameSetting::Orientation1;
}

#if defined(__APPLE__)
// iPad (0xc8578): the player chooses the orientation or automatic rotation.
void Menus::OptionGameSettings::SetOrientation(stGameSetting::eOrientation orientation)
{
    switch (orientation) {
    case stGameSetting::Orientation0:
        GS3DStuff::SetCurrentOrientation(irr::video::OrthoOrientation3);
        GS3DStuff::b_isAutoOri = false;
        break;
    case stGameSetting::Orientation1:
        GS3DStuff::SetCurrentOrientation(irr::video::OrthoOrientation1);
        GS3DStuff::b_isAutoOri = false;
        break;
    case stGameSetting::OrientationAuto:
        GS3DStuff::b_isAutoOri = true;
        break;
    }
}
#else
void Menus::OptionGameSettings::SetOrientation(stGameSetting::eOrientation)
{
    GS3DStuff::SetCurrentOrientation(irr::video::OrthoOrientation0);
    GS3DStuff::b_isAutoOri = false;
}
#endif

void Menus::OptionGameSettings::SetOrientation(int orientation)
{
    SetOrientation(static_cast<stGameSetting::eOrientation>(orientation));
}

void Menus::OptionGameSettings::Refresh()
{
    MenuManager* manager = MenuManager::getInstance();
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, settingsPageCount(manager), 0, true);
}

void Menus::OptionGameSettings::GotFocus()
{
    Options::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    _ZN11MenuManager17allowCheatsUnlockEb(manager, true);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 3, true);
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(this);
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, settingsPageCount(manager), 0, true);
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 26))->SetListener(this);
}

void Menus::OptionLanguage::GotFocus()
{
    Options::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 2, true);
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 9))->SetListener(this);
}

#if defined(__APPLE__)
// iPad: GS3DStuff.cpp __data byte at 0x4ee140, not yet named.
extern "C" bool unknown4ee140;

void Menus::OptionControls::Refresh()
{
    MenuManager* manager = MenuManager::getInstance();
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    if (unknown4ee140) {
        arrows->Hide(true);
        _ZN7Widgets6Arrows12SetPageCountEiib(arrows, 1, 0, true);
    } else {
        _ZN7Widgets6Arrows12SetPageCountEiib(arrows, 2, 0, true);
    }
    setCharacterVisible(getMenu()->Find("widgetControls.btnOk"), false);
}

void Menus::OptionControls::GotFocus()
{
    Options::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 18))->SetListener(this);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 1, true);
    Refresh();
}

void Menus::OptionControls::LostFocus()
{
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

bool Menus::OptionControls::Notify(const MenuWidget* widget, int event)
{
    // Retail keeps a real branch here. Restoring the stack pointer to its own
    // value emits nothing, but its memory clobbers cannot be predicated (ce3).
    if (!Options::Notify(widget, event)) {
        void* const stack = __builtin_stack_save();
        __builtin_stack_restore(stack);
        // No-code hint: both arms are empty after reload; the dead compare keeps
        // this block from being skipped as a forwarder before the epilogue.
        if (stack != __builtin_frame_address(0))
            __builtin_stack_restore(stack);
        return false;
    }
    // No-code hint: keeps this block after the false one.
    __builtin_stack_restore(__builtin_stack_save());
    return true;
}
#else
void Menus::OptionControls::GotFocus()
{
    Options::GotFocus();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(1), 1, true);
}
#endif

void Menus::OptionVolumes::GotFocus()
{
    MenuManager* manager = MenuManager::getInstance();
    MenuWidget* volumes = static_cast<MenuWidget*>(getWidgetByIndex(manager, 7));
    _ZN7Widgets7Volumes11SetPlaylistEi(volumes, selectedChannel);
    volumes->SetListener(this);
    Options::GotFocus();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 0, true);
}

// Items on one shop page: the iPad's shop shows eight.
#if defined(__APPLE__)
#define SHOP_PAGE_ITEMS 8
#else
#define SHOP_PAGE_ITEMS 4
#endif

namespace {
template <int button, int& itemCount>
inline void configureShopWidgets(MenuState* state, const int& selectedItem)
{
    MenuManager* manager = MenuManager::getInstance();
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 3))->SetListener(state);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), button, true);
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(state);
    const int count = itemCount;
    const int page = selectedItem < 0 ? 0 : selectedItem / SHOP_PAGE_ITEMS;
    const int pages = (count - 1) / SHOP_PAGE_ITEMS + 1;
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, pages, page, true);
}
}

void Menus::ServiceCorruption::GotFocus()
{
    Services::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 3, true);
    MenuWidget* corruption = static_cast<MenuWidget*>(getWidgetByIndex(manager, 5));
    corruption->SetListener(this);
    _ZN7Widgets10Corruption14SetWantedLevelEi(corruption, WantedLevelManager::getInstance()->unknown8);
}

void Menus::ServiceCarRental::GotFocus()
{
    Services::GotFocus();
    configureShopWidgets<2, _ZN11MenuManager20s_CarRentalDataCountE>(this, selectedVehicle);
}

void Menus::ServiceWeaponShop::GotFocus()
{
    Services::GotFocus();
#if defined(__APPLE__)
    // The iPad pages only the unlocked entries.
    MenuManager* manager = MenuManager::getInstance();
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 3))->SetListener(this);
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 1, true);
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(this);
    const int count = UpdateAvailability();
    const int page = selectedWeapon < 0 ? 0 : selectedWeapon / SHOP_PAGE_ITEMS;
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, (count + SHOP_PAGE_ITEMS - 1) / SHOP_PAGE_ITEMS, page, true);
#else
    configureShopWidgets<1, MenuManager::s_WeaponShopDataCount>(this, selectedWeapon);
#endif
}

void Menus::InGameCarRental::GotFocus()
{
    ServiceCarRental::GotFocus();
    void* menu = getWidgetByIndex(1);
    _ZN7Widgets6IGMenu11HideButtonsEv(menu);
    _ZN7Widgets6IGMenu12SetTitleTextEi(menu, PLATFORM_TEXT_ID(0x103a, 0x1038));
}

void Menus::InGameWeaponShop::GotFocus()
{
    ServiceWeaponShop::GotFocus();
    void* menu = getWidgetByIndex(1);
    _ZN7Widgets6IGMenu11HideButtonsEv(menu);
    _ZN7Widgets6IGMenu12SetTitleTextEi(menu, 0x3020);
}

void Menus::Achievement::GotFocus()
{
    MenuState::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(10))->SetListener(this);
}

void Menus::OptionVolumes::LostFocus()
{
    Options::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(7))->SetListener(0);
}

#if defined(__APPLE__)
void Menus::IGControlsMenu::GotFocus()
{
    MenuState::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(32))->SetListener(this);
    MenuState::Show();
}

void Menus::IGControlsMenu::LostFocus()
{
    static_cast<MenuWidget*>(getWidgetByIndex(32))->SetListener(0);
    MenuState::Hide();
}

bool Menus::IGControlsMenu::Notify(const MenuWidget*, int)
{
    return false;
}
#endif

extern "C" void _ZN7Widgets8MainMenu13SetButtonInfoENS0_7eButtonEibb(void*, int, int, bool, bool);

void MenuState::GotFocus()
{
    const int count = widgetIds.size;
    MenuManager* manager = MenuManager::getInstance();
    const bool animate = manager->areAnimsEnabled();
    for (int index = 0; index < MENU_WIDGET_SLOTS; ++index) {
        MenuWidget* widget = manager->getWidgetByIndex(index);
        if (widget->IsVisible()) {
#if defined(__APPLE__)
            int entry;
            for (entry = 0; entry < count; ++entry) {
                if (widgetIds.elements[entry] == index) {
                    widget->Enable();
                    break;
                }
            }
            if (entry < count)
                continue;
            if (IsModal())
                widget->Disable();
            else if (widget->AutoHide())
                widget->Hide(animate);
#else
            bool included = false;
            for (int entry = 0; entry < count; ++entry) {
                if (widgetIds.elements[entry] == index) {
                    included = true;
                    break;
                }
            }
            if (included)
                widget->Enable();
            else if (IsModal())
                widget->Disable();
            else if (widget->AutoHide())
                widget->Hide(animate);
#endif
        }
    }
    for (int entry = 0; entry < count; ++entry) {
        const int index = widgetIds.elements[entry];
        const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
        MenuWidget* widget = index >= 0 && index < table.count
            ? static_cast<MenuWidget*>(table.widgets[index]) : 0;
        if (!widget->IsVisible())
            widget->Show();
    }
}

void Menus::MainMenu::GotFocus()
{
    MenuState::GotFocus();
    MenuWidget* menu = static_cast<MenuWidget*>(getWidgetByIndex(0));
    menu->SetListener(this);
    _ZN7Widgets8MainMenu13SetButtonInfoENS0_7eButtonEibb(menu, 0, PLATFORM_TEXT_ID(0x1025, 0x1023), FileStream::Exist(SaveGame::GetDefaultFilename()), true);
    _ZN7Widgets8MainMenu13SetButtonInfoENS0_7eButtonEibb(menu, 1, PLATFORM_TEXT_ID(0x1022, 0x1020), true, true);
    _ZN7Widgets8MainMenu13SetButtonInfoENS0_7eButtonEibb(menu, 2, PLATFORM_TEXT_ID(0x102e, 0x102c), true, true);
    _ZN7Widgets8MainMenu13SetButtonInfoENS0_7eButtonEibb(menu, 3, PLATFORM_TEXT_ID(0x101d, 0x1011), true, true);
}

extern "C" {
void nativeNotifyPause();
void nativeExit();
void _ZN11Application4QuitEv(Application*);
void* _ZN12StateMachine11getInstanceEv() __attribute__((weak));
void* _ZN12StateMachine11switchStateI9GSLoadingEEPT_v(void*) __attribute__((weak));
}

namespace {
const char confirmMenuName[] WCH_SECTION(".rodata.main_menu_confirm") = "Confirm";
}
#if defined(__APPLE__)
extern "C" bool unknown4ee238;
// iPad (0xc9494): only the new-game confirmation remains; a confirmed new
// game sets the __data flag 0x4ee238 instead of switching to GSLoading.
void Menus::MainMenu::Update()
{
    MenuState::Update();
    if (unknown105) {
        unknown105 = false;
        Confirm* confirmation = static_cast<Confirm*>(MenuManager::getInstance()->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            unknown104 = false;
            SoundManager::getInstance()->unknown316fc(214, false, 0, true);
            unknown4ee238 = true;
        } else {
            SoundManager::getInstance()->unknown316fc(219, false, 0, true);
        }
    }
}
#else
void Menus::MainMenu::Update()
{
    MenuState::Update();
    if (unknown105) {
        unknown105 = false;
        Confirm* confirmation = static_cast<Confirm*>(MenuManager::getInstance()->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            unknown104 = false;
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(214, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            _ZN12StateMachine11switchStateI9GSLoadingEEPT_v(_ZN12StateMachine11getInstanceEv());
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
    }
    if (unknown106) {
        unknown106 = false;
        Confirm* confirmation = static_cast<Confirm*>(MenuManager::getInstance()->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(214, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            _ZN11Application4QuitEv(Application::GetInstance());
            nativeExit();
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
    } else if (paused) {
        paused = false;
        MenuManager::getInstance()->getState(confirmMenuName);
        nativeNotifyPause();
    }
}
#endif

void Menus::MainMenu::SetPause(bool value)
{
    paused = value;
}

void Menus::MainMenu::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(0))->SetListener(0);
}

void Menus::ServiceMissions::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

void Menus::Map::LostFocus()
{
    MenuState::LostFocus();
    MenuManager::getInstance()->cleanupMap();
}

void Menus::InGameMenu::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(1))->SetListener(0);
}

void Menus::InfoAchievements::LostFocus()
{
    _ZN7Widgets5Title7SetIconEPKc(getWidgetByIndex(15), 0);
    InGameMenu::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

void Menus::InfoHelp::LostFocus()
{
    InGameMenu::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

void Menus::OptionGameSettings::LostFocus()
{
    InGameMenu::LostFocus();
    MenuManager* manager = MenuManager::getInstance();
    _ZN11MenuManager17allowCheatsUnlockEb(manager, false);
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 18))->SetListener(0);
    static_cast<MenuWidget*>(getWidgetByIndex(manager, 26))->SetListener(0);
}

void Menus::ServiceCorruption::LostFocus()
{
    InGameMenu::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(5))->SetListener(0);
}

void Menus::ServiceCarRental::LostFocus()
{
    InGameMenu::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

void Menus::ServiceWeaponShop::LostFocus()
{
    InGameMenu::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(18))->SetListener(0);
}

void Menus::Achievement::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(10))->SetListener(0);
}

void Menus::Tutorial::GotFocus()
{
    MenuState::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(23))->SetListener(this);
}

void Menus::Tutorial::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(23))->SetListener(0);
}

void Menus::BlockingTutorial::GotFocus()
{
    MenuState::GotFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(24))->SetListener(this);
}

void Menus::BlockingTutorial::LostFocus()
{
    MenuState::LostFocus();
    static_cast<MenuWidget*>(getWidgetByIndex(24))->SetListener(0);
}

bool Menus::Tutorial::Notify(const MenuWidget* widget, int event)
{
    if (MenuState::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
#if defined(__APPLE__)
    // Positive test: retail places the handled path first, the false return last.
    if (getWidgetByIndex(manager, 23) == widget && event == 1) {
        _ZN11MenuManager3popEb(manager, true);
        SoundManager::getInstance()->unknown316fc(210, false, 0, true);
        return true;
    }
    return false;
#else
    if (getWidgetByIndex(manager, 23) != widget || event != 1)
        return false;

    _ZN11MenuManager3popEb(manager, true);
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(210, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
    return true;
#endif
}

bool Menus::BlockingTutorial::Notify(const MenuWidget* widget, int event)
{
#if defined(__APPLE__)
    if (Tutorial::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    if (widget == getWidgetByIndex(manager, 24)) {
        // Single-case switch: retail orders the event and widget registers so.
        switch (event) {
        case 1:
            _ZN11MenuManager3popEb(manager, true);
            SoundManager::getInstance()->unknown316fc(210, false, 0, true);
            return true;
        }
    }
    return false;
#else
    if (Tutorial::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    if (getWidgetByIndex(manager, 24) != widget || event != 1)
        return false;

    _ZN11MenuManager3popEb(manager, true);
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(210, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
    return true;
#endif
}

bool Menus::Confirm::Confirmed() const
{
    return confirmed;
}

Widgets::ConfirmPayment* Menus::ConfirmPayment::GetWidget()
{
    return static_cast<Widgets::ConfirmPayment*>(getWidgetByIndex(28));
}

Widgets::Confirm* Menus::Confirm::GetWidget()
{
    return static_cast<Widgets::Confirm*>(getWidgetByIndex(21));
}

void Menus::Dialog::SetMessage(int id)
{
    GetWidget()->SetMessage(id);
}

#if defined(__APPLE__)
// iPad (0xc9420): nested tests; the button is read through the state's widget.
bool Menus::Confirm::Notify(const MenuWidget* widget, int event)
{
    MenuState::Notify(widget, event);
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidget* dialog = GetWidget();
    if (widget == dialog) {
        if (event == 1) {
            confirmed = static_cast<const Widgets::Dialog*>(dialog)->GetPressedButton() == 11;
            _ZN11MenuManager3popEb(manager, true);
            return true;
        }
    }
    return false;
}
#else
bool Menus::Confirm::Notify(const MenuWidget* widget, int event)
{
    MenuState::Notify(widget, event);
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidget* dialog = GetWidget();
    if (widget == dialog && event == 1) {
        confirmed = static_cast<const Widgets::Dialog*>(widget)->GetPressedButton() == 11;
        _ZN11MenuManager3popEb(manager, true);
        return true;
    }
    return false;
}
#endif

void Menus::Dialog::GotFocus()
{
    MenuState::GotFocus();
    GetWidget()->SetListener(this);
    _ZN11MenuManager10clearFocusEv(MenuManager::getInstance());
}

void Menus::Confirm::GotFocus()
{
    Dialog::GotFocus();
#if defined(__APPLE__)
    // iPad (0xcb448): outside the in-game menu the menu buttons are hidden.
    void* menu = getWidgetByIndex(1);
    if (!MenuManager::getInstance()->isInGameMenu())
        _ZN7Widgets6IGMenu11HideButtonsEv(menu);
#endif
    confirmed = false;
}

void Menus::Dialog::LostFocus()
{
    MenuState::LostFocus();
    GetWidget()->SetListener(0);
}

void Menus::ConfirmPayment::SetPrice(int amount)
{
    Widgets::ConfirmPayment* widget =
        static_cast<Widgets::ConfirmPayment*>(getWidgetByIndex(28));
    widget->SetPrice(amount);
}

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
static void _GLOBAL__I__ZN9MenuStateC2EPKc() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN9MenuStateC2EPKc;
static void _GLOBAL__I__ZN9MenuStateC2EPKc()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void MenuState::UpdateLocalization()
{
    const int count = widgetIds.size;
    MenuManager* manager = MenuManager::getInstance();
    for (int i = 0; i < count; ++i) {
        const int index = widgetIds.elements[i];
#if defined(__APPLE__)
        MenuWidget* widget = static_cast<MenuWidget*>(index >= 0 && index < reinterpret_cast<const MenuWidgetTable*>(manager)->count
            ? reinterpret_cast<const MenuWidgetTable*>(manager)->widgets[index] : 0);
#else
        MenuWidget* widget = static_cast<MenuWidget*>(index < 0 ? 0 : getWidgetByIndex(manager, index));
#endif
        widget->UpdateLocalization();
    }
}

void Menus::InGameCarRental::Hide()
{
    MenuState::Hide();
    StateMachine::getInstance()->popState();
}

void Menus::InGameWeaponShop::Hide()
{
    MenuState::Hide();
    StateMachine::getInstance()->popState();
}

void Menus::Map::OnEvent(RenderFX::Event& event)
{
    if (inputDelay > 0)
        event.consumed = true;
    else
        MenuState::OnEvent(event);
}

extern "C" const char* _ZN8RenderFX5Event16GetCharacterPathEv(RenderFX::Event* event)
    __attribute__((long_call));
struct MenuStateFXView {
    void* vtable;
    MenuFX* menu;
};
#if defined(__APPLE__)
// iPad: the loop tests the flag through an inline accessor; its boolean result
// decides retail's block order.
static inline bool isConsumed(const RenderFX::Event& event)
{
    return event.consumed;
}

void MenuState::OnEvent(RenderFX::Event& event)
{
    const int count = widgetIds.size;
    MenuManager* manager = MenuManager::getInstance();
    bool focusedButton = false;
    if (event.type == 8
        && strstr(event.characterName, "btn") == event.characterName) {
        reinterpret_cast<MenuStateFXView*>(this)->menu->SetFocus(_ZN8RenderFX5Event16GetCharacterPathEv(&event), 0);
        focusedButton = true;
    }
    for (int index = 0; index < count && !isConsumed(event); ++index) {
        MenuWidget* widget = static_cast<MenuWidget*>(getWidgetByIndex(manager, widgetIds.elements[index]));
        if (widget->IsVisible())
            widget->OnEvent(event);
    }
    if (event.consumed) {
        manager->consumeCursor();
    } else if (focusedButton) {
        event.consumed = true;
        manager->consumeCursor();
    }
}
#else
void MenuState::OnEvent(RenderFX::Event& event)
{
    const int count = widgetIds.size;
    MenuManager* manager = MenuManager::getInstance();
    bool focusedButton = false;
    if (event.type == 8
        && strstr(event.characterName, widgetButtonPrefix) == event.characterName) {
        reinterpret_cast<MenuStateFXView*>(this)->menu->SetFocus(_ZN8RenderFX5Event16GetCharacterPathEv(&event), 0);
        focusedButton = true;
    }
    for (int index = 0; index < count; ++index) {
        if (event.consumed) {
            manager->consumeCursor();
            return;
        }
        const int id = widgetIds.elements[index];
        const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
        MenuWidget* widget = id >= 0 && id < table.count ? static_cast<MenuWidget*>(table.widgets[id]) : 0;
        if (widget->IsVisible())
            widget->OnEvent(event);
    }
    if (!event.consumed && !focusedButton)
        return;
    if (event.consumed) {
        manager->consumeCursor();
        return;
    }
    event.consumed = true;
    manager->consumeCursor();
}
#endif

extern "C" void launchTwitter();

void Menus::Infos::Update()
{
    MenuState::Update();
    MenuManager* manager = MenuManager::getInstance();
    if (unknown104) {
        unknown104 = false;
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            launchTwitter();
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
    }
}

namespace {
const char updateStatisticsCommand[] WCH_SECTION(".rodata.menu_update_statistics") = "UpdateStatistics";
const char updateAchievementsCommand[] WCH_SECTION(".rodata.menu_update_achievements") = "UpdateAchievements";
const char updateAboutCommand[] WCH_SECTION(".rodata.menu_update_about") = "UpdateAbout";

template<void (*Update)(void*, bool)>
inline void updateInfoWidget(const char* command, const char* updateCommand, int index, bool& pending)
{
    if (strcmp(command, updateCommand) == 0) {
        void* widget = getWidgetByIndex(index);
        Update(widget, pending);
        pending = false;
    }
}
}

extern "C" {
void _ZN7Widgets10Statistics6UpdateEb(void*, bool);
void _ZN7Widgets12Achievements6UpdateEb(void*, bool);
void _ZN7Widgets5About6UpdateEb(void*, bool);
}

void Menus::InfoStatistics::OnFSCommand(const char* command, const char*)
{
    updateInfoWidget<_ZN7Widgets10Statistics6UpdateEb>(command, updateStatisticsCommand, 12, unknown105);
}

void Menus::InfoAchievements::OnFSCommand(const char* command, const char*)
{
    updateInfoWidget<_ZN7Widgets12Achievements6UpdateEb>(command, updateAchievementsCommand, 11, unknown105);
}

void Menus::InfoAbout::OnFSCommand(const char* command, const char*)
{
    updateInfoWidget<_ZN7Widgets5About6UpdateEb>(command, updateAboutCommand, 14, unknown105);
}

extern "C" void _ZN7Widgets9Objective16SetObjectiveTextEi(void*, int);
extern "C" void* _ZN12StateMachine11switchStateI10GSMainMenuEEPT_v(StateMachine*) __attribute__((weak));

#if defined(__APPLE__)
// iPad-only Objective-C helpers (wrapper), unnamed: 0x210b8 and 0x210f4.
extern "C" void unknown210b8();
extern "C" void unknown210f4();
#endif

void Menus::Map::GotFocus()
{
    InGameMenu::GotFocus();
    inputDelay = 250;
    unknown105 = true;
    MenuManager* manager = MenuManager::getInstance();
    void* menu = getWidgetByIndex(manager, 1);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 0, PLATFORM_TEXT_ID(0x102d, 0x102b), true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 1, PLATFORM_TEXT_ID(0x102e, 0x102c), true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 2, PLATFORM_TEXT_ID(0x102f, 0x102d), true);
    _ZN7Widgets6IGMenu13SetButtonInfoENS0_7eButtonEib(menu, 3, 0x1009, true);
    _ZN7Widgets6IGMenu12SetTitleTextEi(menu, PLATFORM_TEXT_ID(0x1051, 0x104f));
    _ZN7Widgets6IGMenu17SetBackButtonTextEi(menu, PLATFORM_TEXT_ID(0x1026, 0x1024));
    _ZN7Widgets6IGMenu9GoToFrameEPKc(menu, fourButtonMenuFrame);

    void* objective = getWidgetByIndex(manager, 2);
    if (static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText() != -1) {
        _ZN7Widgets9Objective16SetObjectiveTextEi(objective,
            static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getLastObjectiveText());
    } else {
        _ZN7Widgets9Objective16SetObjectiveTextEi(objective, PLATFORM_TEXT_ID(0x1055, 0x1053));
    }
    manager->initMap();
    _ZN7Widgets8BlackBox8SetStateENS0_6eStateE(getWidgetByIndex(manager, 27), 1);
#if defined(__APPLE__)
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(menu, 10, false);
    unknown210f4();
#else
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(menu, 5, false);
#endif
}

#if defined(__APPLE__)
// iPad placeholders: two __data state words of GS3DStuff.cpp (0x4ee228, 0x4ee234).
extern "C" void _ZN9GSLoading13setGameLoadedEb(bool);
extern "C" void _ZN7Vehicle14_cleanupSoundsEv(Vehicle*);
extern "C" int unknown4ee228;
extern "C" int unknown4ee234;

// iPad (0xc95a0): confirming resets the running game in place instead of
// unloading the city and switching to the main menu state.
void Menus::Map::Update()
{
    MenuState::Update();
    inputDelay = static_cast<int>(inputDelay - StateMachine::getInstance()->getTimeStamp());
    MenuManager* manager = MenuManager::getInstance();
    if (unknown104) {
        unknown104 = false;
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            if (static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() != 4) {
                SaveGame save;
                save.SampleAndSave(SaveGame::GetDefaultFilename());
            }
            _ZN9GSLoading13setGameLoadedEb(false);
            if (PlayerTest::GetPlayer()->getVehicle()) {
                SoundManager::getInstance()->stopRadio();
                _ZN7Vehicle14_cleanupSoundsEv(PlayerTest::GetPlayer()->getVehicle());
                PlayerTest::GetPlayer()->stopDriving(static_cast<playertest::PlayerCarState::ePlayerCarState>(6), true);
            }
            unknown4ee234 = 2;
            PlayerTest::GetPlayer()->switchContext(PlayerTest::Context0, false);
            for (int i = 0; i < 17; ++i)
                manager->setText(static_cast<MenuManager::eText>(i), -1, 0);
            manager->enableAnims(false);
            manager->popAll(false);
            GS3DStuff::unknown2ab5c();
            SoundManager::getInstance()->endCutscene();
            unknown4ee228 = 3;
            SoundManager::getInstance()->playLowFpsMusic(30, true);
            return;
        } else {
            SoundManager::getInstance()->unknown316fc(219, false, 0, true);
        }
    }
    if (static_cast<int>(manager->consumedCursors()) <= 0) {
        manager->updateMap(inputDelay);
        manager->updateMarkers();
    }
}
#else
void Menus::Map::Update()
{
    MenuState::Update();
    inputDelay = static_cast<int>(inputDelay - StateMachine::getInstance()->getTimeStamp());
    MenuManager* manager = MenuManager::getInstance();
    if (unknown104) {
        unknown104 = false;
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            if (static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() != 4) {
                SaveGame save;
                save.SampleAndSave(SaveGame::GetDefaultFilename());
            }
            PlayerTest::GetPlayer()->switchContext(PlayerTest::Context0, false);
            for (int i = 0; i < 17; ++i)
                manager->setText(static_cast<MenuManager::eText>(i), -1, 0);
            manager->enableAnims(false);
            manager->popAll(false);
            while (StateMachine::getInstance()->hasStates())
                StateMachine::getInstance()->popState();
            SoundManager::getInstance()->endCutscene();
            GS3DStuff::unload();
            _ZN12StateMachine11switchStateI10GSMainMenuEEPT_v(StateMachine::getInstance());
            return;
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
    }
    if (static_cast<int>(manager->consumedCursors()) <= 0) {
        manager->updateMap();
        manager->updateMarkers();
    }
}
#endif

namespace Widgets { class Achievement; }
extern "C" void _ZN7Widgets11Achievement8SetTitleEi(Widgets::Achievement*, int);
extern "C" void _ZN7Widgets11Achievement7SetIconEPKc(Widgets::Achievement*, const char*);
namespace retail_achievement_menu {
struct IconEntry {
    int textId;
    const char* icon;
};
// Achievement categories: title text id and icon frame.
static const char storyIcon[] = "story";
static const char discoveryIcon[] = "discovery";
static const char performanceIcon[] = "performance";
const IconEntry icons[3] = {
    { PLATFORM_TEXT_ID(0x308d, 0x3096), storyIcon },
    { PLATFORM_TEXT_ID(0x309a, 0x30a3), discoveryIcon },
    { PLATFORM_TEXT_ID(0x30a1, 0x30aa), performanceIcon },
};
}
#if defined(__APPLE__)
namespace retail_achievement_menu {
static const char txtAchievement[] = "widgetAchievement.anim.txtAchievement";
static const char txtName[] = "widgetAchievement.anim.txtName";
static const char txtName2[] = "widgetAchievement.anim.txtName2";
static const char icon[] = "widgetAchievement.anim.icon";
static const char berettaSilver[] = "beretta_silver_sel";
static const char uziSilver[] = "uzi_silver_sel";
static const char ak47Silver[] = "ak47_silver_sel";
static const char berettaGold[] = "beretta_gold_sel";
static const char uziGold[] = "uzi_gold_sel";
static const char ak47Gold[] = "ak47_gold_sel";
}
// iPad (0xca578): categories above 2 are weapon skin unlocks, shown with the
// second name field and the weapon's icon chosen by the title text id.
void Menus::Achievement::SetAchievement(const AchievementManager::Achievement* achievement)
{
    using namespace retail_achievement_menu;
    Widgets::Achievement* widget = static_cast<Widgets::Achievement*>(
        getWidgetByIndex(MenuManager::getInstance(), 10));
    _ZN7Widgets11Achievement8SetTitleEi(widget, achievement->titleId);
    if (achievement->unknown0 <= 2) {
        getMenu()->SetVisible(txtAchievement, true);
        getMenu()->SetVisible(txtName, true);
        getMenu()->SetVisible(txtName2, false);
        getMenu()->SetVisible(icon, true);
        _ZN7Widgets11Achievement7SetIconEPKc(widget, icons[achievement->unknown0].icon);
    } else {
        getMenu()->SetVisible(txtAchievement, false);
        getMenu()->SetVisible(txtName, false);
        getMenu()->SetVisible(txtName2, true);
        getMenu()->SetVisible(icon, true);
        const char* name;
        if (achievement->titleId == 0x30d1)
            name = berettaSilver;
        else if (achievement->titleId == 0x30d2)
            name = uziSilver;
        else if (achievement->titleId == 0x30d3)
            name = ak47Silver;
        else if (achievement->titleId == 0x30d4)
            name = berettaGold;
        else if (achievement->titleId == 0x30d5)
            name = uziGold;
        else
            name = ak47Gold;
        _ZN7Widgets11Achievement7SetIconEPKc(widget, name);
    }
}
#else
void Menus::Achievement::SetAchievement(const AchievementManager::Achievement* achievement)
{
    Widgets::Achievement* widget = static_cast<Widgets::Achievement*>(
        getWidgetByIndex(MenuManager::getInstance(), 10));
    _ZN7Widgets11Achievement8SetTitleEi(widget, achievement->titleId);
    _ZN7Widgets11Achievement7SetIconEPKc(widget, retail_achievement_menu::icons[achievement->unknown0].icon);
}
#endif

void Menus::Achievement::Update()
{
    displayTime = static_cast<int>(displayTime -
        static_cast<StateMachine*>(_ZN12StateMachine11getInstanceEv())->getTimeStamp());
    ScriptManager* scripts = ScriptManager::getInstance();
    if (displayTime < 0 || scripts->isInCinematic() ||
        (static_cast<const Mission*>(scripts->getMission())->getState() != 0 &&
         static_cast<const Mission*>(scripts->getMission())->getState() != 4) ||
        Application::GetInstance()->GetHudManager()->isAnyMessageDisplayed()) {
        _ZN11MenuManager3popEb(MenuManager::getInstance(), true);
    }
}

void Menus::Achievement::Show()
{
    MenuState::Show();
    SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
    sound->unknown316fc(217, false, 0, true);
#else
    sound->unknown140 = true;
    sound->playEx(217, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
    displayTime = 5000;
}

bool Menus::InGameMenu::Notify(const MenuWidget* widget, int event)
{
#if defined(__APPLE__)
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidget* menu = static_cast<const MenuWidget*>(getWidgetByIndex(manager, 1));
    // Nested positive tests: retail places the handled path first.
    if (widget == menu) {
        if (event == 1) {
            if (manager->isInGameMenu() < GetDepth())
                SoundManager::getInstance()->unknown316fc(219, false, 0, true);
            _ZN11MenuManager3popEb(manager, false);
            return true;
        }
    }
    return false;
#else
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidget* menu = static_cast<const MenuWidget*>(getWidgetByIndex(manager, 1));
    if (!(widget == menu && event == 1))
        return false;

    if (manager->isInGameMenu() < GetDepth()) {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = event;
        sound->playEx(219, 0, false, 1.0f, 0, event, 1.0f, 0);
        sound->unknown140 = false;
    }
    _ZN11MenuManager3popEb(manager, false);
    return true;
#endif
}

namespace Widgets {
class Arrows : public MenuWidget { public: int GetCurrentPage() const; };
class Title : public MenuWidget { public: void SetTextId(int); void SetIcon(const char*); };
class Help : public MenuWidget { public: void SetTextId(int); void SetIcon(const char*); };
}
namespace Menus {
struct HelpSpecializedEntry {
    int textId;
    const char* icon;
};
// Help pages with their own icon frame, by text id.
static const char helpControlsIcon[] = "controle";
static const char helpGetInIcon[] = "getin";
static const char helpCarControlBIcon[] = "carControlB";
static const char helpCarControlAIcon[] = "carControlA";
static const char helpAttackIcon[] = "Attack";
static const char helpWeaponIcon[] = "weapon";
static const char helpRepairIcon[] = "repair";
static const char helpRadioIcon[] = "Radio";
static const char helpCBIcon[] = "CB";
static const char helpWantedIcon[] = "wanted";
const HelpSpecializedEntry s_helpSpecializedEntries[10] = {
#if defined(__APPLE__)
    { 0x1061, helpControlsIcon },
    { 0x1064, helpGetInIcon },
    { 0x1065, helpCarControlBIcon },
    { 0x1066, helpCarControlAIcon },
    { 0x106a, helpAttackIcon },
    { 0x106b, helpWeaponIcon },
    { 0x106e, helpRepairIcon },
    { 0x1071, helpRadioIcon },
    { 0x1072, helpCBIcon },
    { 0x107b, helpWantedIcon },
#else
    { 0x1062, helpControlsIcon },
    { 0x1065, helpGetInIcon },
    { 0x1066, helpCarControlBIcon },
    { 0x1067, helpCarControlAIcon },
    { 0x106b, helpAttackIcon },
    { 0x106c, helpWeaponIcon },
    { 0x106f, helpRepairIcon },
    { 0x1072, helpRadioIcon },
    { 0x1073, helpCBIcon },
    { 0x107c, helpWantedIcon },
#endif
};
}
static const char helpEmptyIcon[] = "empty";

#if defined(__APPLE__)
typedef unsigned int HelpPageOffset; // unsigned: retail adds it as the second operand
#else
typedef int HelpPageOffset;
#endif
bool Menus::InfoHelp::Notify(const MenuWidget* widget, int event)
{
    if (Infos::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
#if defined(__APPLE__)
    // Member lookup: retail passes the looked-up arrows (r0) to GetCurrentPage.
    const Widgets::Arrows* arrows = static_cast<const Widgets::Arrows*>(manager->getWidgetByIndex(18));
#else
    const Widgets::Arrows* arrows = static_cast<const Widgets::Arrows*>(getWidgetByIndex(manager, 18));
#endif
    if (widget != arrows || (event != 1 && event != 2))
        return false;
    const int page = arrows->GetCurrentPage();
    int firstPage = 0;
    unsigned int category = 0;
    for (; category < sizeof(s_helpCategories) / sizeof(s_helpCategories[0]); ++category) {
        const int pageCount = s_helpCategories[category].endPage - s_helpCategories[category].firstPage;
        const HelpPageOffset categoryPage = page - firstPage;
        if (static_cast<int>(categoryPage) < pageCount) {
            Widgets::Title* title = static_cast<Widgets::Title*>(getWidgetByIndex(manager, 15));
            title->SetTextId(s_helpCategories[category].title);
            title->UpdateLocalization();
            const int textId = categoryPage + s_helpCategories[category].firstPage;
            Widgets::Help* help = static_cast<Widgets::Help*>(getWidgetByIndex(manager, 13));
            help->SetTextId(textId);
            const char* icon = helpEmptyIcon;
            for (int entry = 0; entry < 10; ++entry) {
                if (s_helpSpecializedEntries[entry].textId == textId) {
                    icon = s_helpSpecializedEntries[entry].icon;
                    break;
                }
            }
            help->SetIcon(icon);
            help->UpdateLocalization();
            break;
        }
        firstPage += pageCount;
    }
    return true;
}

#include "../core/PointerVector.h"
#include "../scripting/Script.h"
// Android only: the iPad keeps the default first/last/limit store order.
#if !defined(__APPLE__)
namespace stlp_priv {
template<>
inline _Vector_base<Script*, std::allocator<Script*> >::_Vector_base()
{
    first = 0;
    limit = 0;
    last = 0;
}
}
#endif
void Menus::ServiceMissions::GotFocus()
{
    Services::GotFocus();
    MenuManager* manager = MenuManager::getInstance();
    _ZN7Widgets6IGMenu15SetActiveButtonENS0_7eButtonEb(getWidgetByIndex(manager, 1), 0, true);
    ScriptManager* scripts = ScriptManager::getInstance();
    std::vector<Script*> available;
    scripts->getAvailableMissionScripts(available);
    const Mission* mission = static_cast<const Mission*>(ScriptManager::getInstance()->getMission());
    Application::GetInstance();
#if defined(__APPLE__)
    int count = 0;
    // Unsigned loop index: retail compares index against size (cmp index, size; blo).
    for (unsigned index = 0; index < available.size(); ++index)
        if (mission->mission(available[index]->getMissionId()))
            ++count;
#else
    int index = 0;
    int count = 0;
    for (; index < available.size(); ++index)
        if (mission->mission(available[index]->getMissionId()))
            ++count;
#endif
    MenuWidget* arrows = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows->SetListener(this);
    _ZN7Widgets6Arrows12SetPageCountEiib(arrows, count, 0, true);
}

void MenuState::Hide()
{
    MenuManager* manager = MenuManager::getInstance();
    bool animate = manager->areAnimsEnabled();
    if (depth == 1) {
        for (int index = 0; index < MENU_WIDGET_SLOTS; ++index) {
            MenuWidget* widget = manager->getWidgetByIndex(index);
            if (widget && widget->IsVisible() && widget->AutoHide()) {
                widget->Hide(animate);
            }
        }
    }
    depth = 0;
}

namespace Widgets {
class Achievements : public MenuWidget { public: void SetCategory(int); void Reset(); };
}

bool Menus::InfoAchievements::Notify(const MenuWidget* widget, int event)
{
    if (Infos::Notify(widget, event))
        return true;
    const Widgets::Arrows* arrows = static_cast<const Widgets::Arrows*>(
        getWidgetByIndex(MenuManager::getInstance(), 18));
    if (widget != arrows || (event != 1 && event != 2))
        return false;
    // Keep the native title-null fallback in the cold tail.
    MenuManager* titleManager = MenuManager::getInstance();
    const MenuWidgetTable& titleTable =
        *reinterpret_cast<const MenuWidgetTable*>(titleManager);
    Widgets::Title* title = static_cast<Widgets::Title*>(
        __builtin_expect(15 < titleTable.count, 1) ? titleTable.widgets[15] : 0);
    title->SetTextId(
        retail_achievement_menu::icons[arrows->GetCurrentPage()].textId);
    title->SetIcon(
        retail_achievement_menu::icons[arrows->GetCurrentPage()].icon);
    title->UpdateLocalization();
    // This native successful-load tail follows the title-null tail.
    MenuManager* achievementsManager = MenuManager::getInstance();
    const MenuWidgetTable& achievementsTable =
        *reinterpret_cast<const MenuWidgetTable*>(achievementsManager);
    Widgets::Achievements* achievements = static_cast<Widgets::Achievements*>(
        __builtin_expect(11 < achievementsTable.count, 0)
            ? achievementsTable.widgets[11] : 0);
    achievements->SetCategory(arrows->GetCurrentPage());
    if (event == 1) {
        achievements->Reset();
        achievements->UpdateLocalization();
    }
    return true;
}

namespace Widgets { class IGMenu : public MenuWidget { public: int GetLastPressedButton() const; }; }

extern "C" void _ZN11MenuManager8switchToEPKcb(MenuManager*, const char*, bool);

bool Menus::Options::Notify(const MenuWidget* widget, int event)
{
    if (InGameMenu::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
#if defined(__APPLE__)
    // Retail tests widget and event with separate branches (no cmpeq).
    if (widget != menu)
        return false;
    switch (event) {
    case 2:
        break;
    default:
        return false;
    }
    SoundManager::getInstance()->unknown316fc(222, false, 0, true);
#else
    if (widget != menu || event != 2)
        return false;
    SoundManager* sound = SoundManager::getInstance();
    bool& playbackOverride = sound->unknown140;
    playbackOverride = true;
    sound->playEx(222, 0, false, 1.0f, 0, true, 1.0f, 0);
    playbackOverride = false;
#endif
    switch (menu->GetLastPressedButton()) {
    case 0:
        _ZN11MenuManager8switchToEPKcb(manager, optionVolumesName, false);
        break;
    case 1:
        _ZN11MenuManager8switchToEPKcb(manager, optionControlsName, false);
        break;
    case 2:
        _ZN11MenuManager8switchToEPKcb(manager, optionLanguageName, false);
        break;
    case 3:
        _ZN11MenuManager8switchToEPKcb(manager, optionGameSettingsName, false);
        break;
    }
    return true;
}

struct OptionGameSettingEntryView {
    int id;
    int type;
    int titleId;
    const char* title;
    int count;
};
struct OptionGameSettingPreferencesView {
    void* vtable;
    int data;
};
extern "C" {
extern const OptionGameSettingEntryView _ZN5Menus18OptionGameSettings14s_gameSettingsE[];
void _ZN7Widgets11GameSetting8SetTitleEPKc(void*, const char*);
void _ZN7Widgets11GameSetting10SetTitleIdEi(void*, int);
void _ZN7Widgets11GameSetting10SetValueIdEi(void*, int);
void _ZN7Widgets11GameSetting8SetValueEPKc(void*, const char*);
void _ZN7Widgets11GameSetting13ShowSelectionEv(void*);
void _ZN7Widgets11GameSetting13HideSelectionEv(void*);
void _ZN7Widgets11GameSetting12ShowButtonOkEv(void*);
void _ZN7Widgets11GameSetting12HideButtonOkEv(void*);
void _ZN11PreferencesC1Ev(OptionGameSettingPreferencesView*);
void _ZN11PreferencesD1Ev(OptionGameSettingPreferencesView*);
const char* _ZN11Preferences18GetDefaultFilenameEv();
bool _ZN11Preferences13SampleAndSaveEPKc(OptionGameSettingPreferencesView*, const char*);
}

// Game settings pages: id, widget type (0 toggle, 1 action, 2 list), title
// text id (-1: literal title) and the number of values.
static const char ogsShowTutorials[] = "Show Tutorials";
static const char ogsCheatGodMode[] = "CHEAT\nGOD Mode";
static const char ogsCheatInfiniteAmmo[] = "CHEAT\nInfinite Ammo";
static const char ogsCheatInfiniteMoney[] = "CHEAT\nInfinite Money";
static const char ogsCheatWeapons[] = "CHEAT\nWeapons";
static const char ogsCheatRestartMission[] = "CHEAT\nRestart Mission";
static const char ogsCheatJumpTo[] = "CHEAT\nJump To";
#if defined(__APPLE__)
// The iPad adds the orientation page; the later ids move up by one.
const OptionGameSettingEntryView _ZN5Menus18OptionGameSettings14s_gameSettingsE[8] = {
    { 0, 0, 0x100b, ogsShowTutorials, 2 },
    { 1, 2, 0x102f, "Orientation", 3 },
    { 2, 0, -1, ogsCheatGodMode, 2 },
    { 3, 0, -1, ogsCheatInfiniteAmmo, 2 },
    { 4, 0, -1, ogsCheatInfiniteMoney, 2 },
    { 5, 2, -1, ogsCheatWeapons, 2 },
    { 7, 1, -1, ogsCheatRestartMission, 0 },
    { 8, 2, -1, ogsCheatJumpTo, 6 },
};
#else
const OptionGameSettingEntryView _ZN5Menus18OptionGameSettings14s_gameSettingsE[7] = {
    { 0, 0, 0x100b, ogsShowTutorials, 2 },
    { 1, 0, -1, ogsCheatGodMode, 2 },
    { 2, 0, -1, ogsCheatInfiniteAmmo, 2 },
    { 3, 0, -1, ogsCheatInfiniteMoney, 2 },
    { 4, 2, -1, ogsCheatWeapons, 2 },
    { 6, 1, -1, ogsCheatRestartMission, 0 },
    { 7, 2, -1, ogsCheatJumpTo, 6 },
};
#endif

// Retail strings shared through the merged string pool; placed by the linker.
extern const char ogsNone[] __attribute__((visibility("hidden")));
static const char ogsChapterOne[] = "Chapter 1";
static const char ogsChapterFormat[] = "Chapter %d";
extern const char ogsAll[] __attribute__((visibility("hidden")));

inline void* ogsWidget26(MenuManager* manager, int index)
{
    const MenuWidgetTable& table =
        *reinterpret_cast<const MenuWidgetTable*>(manager);
    if (__builtin_expect(index < table.count, 1)) {
        return table.widgets[index];
    }
    return 0;
}
#if defined(__APPLE__)
// iPad (0xcc1d4): one more page (the orientation, id 1), later ids up by one.
bool Menus::OptionGameSettings::Notify(const MenuWidget* widget, int event)
{
    MenuManager* manager;
    MenuWidget* arrowsWidget;
    Widgets::Arrows* arrows;
    MenuWidget* setting;
    char text[16];
    int id;
    if (Options::Notify(widget, event))
        goto handled;
    manager = MenuManager::getInstance();
    arrowsWidget = static_cast<MenuWidget*>(getWidgetByIndex(manager, 18));
    arrows = static_cast<Widgets::Arrows*>(arrowsWidget);
    setting = static_cast<MenuWidget*>(getWidgetByIndex(manager, 26));
    id = _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].id;
    if (widget == arrowsWidget) {
        if (event != 1 && event != 2)
            return false;
        _ZN7Widgets11GameSetting8SetTitleEPKc(setting, _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].title);
        _ZN7Widgets11GameSetting10SetTitleIdEi(setting, _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].titleId);
        switch (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].type) {
        case 0:
            _ZN7Widgets11GameSetting13ShowSelectionEv(setting);
            _ZN7Widgets11GameSetting12HideButtonOkEv(setting);
            switch (id) {
            case 0:
                selections[0] = ScriptManager::getInstance()->unknown78;
                break;
            case 2:
                selections[2] = PlayerTest::GetPlayer()->damageDisabled;
                break;
            case 3:
                selections[3] = Application::GetInstance()->GetWeaponManager()->areAmmoUnlimited();
                break;
            case 4:
                selections[4] = PlayerTest::GetPlayer()->isRichAsCroesus();
                break;
            }
            _ZN7Widgets11GameSetting10SetValueIdEi(setting, selections[id] ? 0x1027 : 0x1028);
            break;
        case 1:
            _ZN7Widgets11GameSetting13HideSelectionEv(setting);
            _ZN7Widgets11GameSetting12ShowButtonOkEv(setting);
            break;
        case 2:
            selections[id] = 0;
            _ZN7Widgets11GameSetting13ShowSelectionEv(setting);
            _ZN7Widgets11GameSetting12ShowButtonOkEv(setting);
            switch (id) {
            case 1:
                if (GS3DStuff::b_isAutoOri) {
                    selections[1] = 2;
                    _ZN7Widgets11GameSetting10SetValueIdEi(setting, 0x1032);
                } else {
                    int value;
                    if (GS3DStuff::s_orientation == 3) {
                        selections[1] = 0;
                        value = 0x1030;
                    } else {
                        selections[1] = 1;
                        value = 0x1031;
                    }
                    _ZN7Widgets11GameSetting10SetValueIdEi(setting, value);
                }
                break;
            case 5:
                _ZN7Widgets11GameSetting8SetValueEPKc(setting, "None");
                break;
            case 8:
                _ZN7Widgets11GameSetting8SetValueEPKc(setting, ogsChapterOne);
                break;
            }
            break;
        }
        arrows->UpdateLocalization();
        setting->UpdateLocalization();
        goto handled;
    }
    if (widget != setting)
        return false;
    int step;
    switch (event) {
    case 3:
        step = 1;
        break;
    case 1:
        switch (id) {
        case 5:
            if (selections[5])
                Application::GetInstance()->GetWeaponManager()->unlockAllWeapons();
            else
                Application::GetInstance()->GetWeaponManager()->lockAllWeapons();
            break;
        case 8:
            ScriptManager::getInstance()->resetGame(false, chapterStartup[selections[8]]);
            break;
        case 6:
            ScriptManager::getInstance()->reachRunningCommand(3);
            break;
        case 7:
            ScriptManager::getInstance()->rewindRunningScripts();
            break;
        case 1:
            SetOrientation(static_cast<stGameSetting::eOrientation>(selections[1]));
            break;
        }
    handled:
        // Retail has one "return true" block, here. Restoring the stack pointer
        // to its own value emits nothing but keeps the tree passes from copying it.
        __builtin_stack_restore(__builtin_stack_save());
        return true;
    case 2:
        step = -1;
        break;
    default:
        step = 0;
        break;
    }
    if (step != 0) {
    if (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count > 0) {
        selections[id] += step;
        if (selections[id] >= _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count)
            selections[id] = 0;
        else if (selections[id] < 0)
            selections[id] = _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count - 1;
    }
    switch (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].type) {
    case 0:
        _ZN7Widgets11GameSetting10SetValueIdEi(setting, selections[id] ? 0x1027 : 0x1028);
        switch (id) {
        case 0:
            if (selections[0])
                ScriptManager::getInstance()->unknown78 = true;
            else
                ScriptManager::getInstance()->unknown78 = false;
            break;
        case 2:
            PlayerTest::GetPlayer()->damageDisabled = selections[2] != 0;
            break;
        case 3:
            Application::GetInstance()->GetWeaponManager()->unlimitedAmmo(selections[3] != 0);
            break;
        case 4:
            PlayerTest::GetPlayer()->richAsCroesus(selections[4] != 0);
            break;
        }
        break;
    case 2:
        switch (id) {
        case 1:
            switch (selections[1]) {
            case 0:
                _ZN7Widgets11GameSetting10SetValueIdEi(setting, 0x1030);
                break;
            case 1:
                _ZN7Widgets11GameSetting10SetValueIdEi(setting, 0x1031);
                break;
            case 2:
                _ZN7Widgets11GameSetting10SetValueIdEi(setting, 0x1032);
                break;
            }
            break;
        case 5:
            _ZN7Widgets11GameSetting8SetValueEPKc(setting, selections[5] ? "All" : "None");
            break;
        case 8:
            sprintf(text, ogsChapterFormat, selections[8] + 1);
            _ZN7Widgets11GameSetting8SetValueEPKc(setting, text);
            break;
        }
        break;
    }
    setting->UpdateLocalization();
    goto handled;
    }
    {
    OptionGameSettingPreferencesView preferences;
    _ZN11PreferencesC1Ev(&preferences);
    _ZN11Preferences13SampleAndSaveEPKc(&preferences, _ZN11Preferences18GetDefaultFilenameEv());
    _ZN11PreferencesD1Ev(&preferences);
    }
    return false;
}
#else
bool Menus::OptionGameSettings::Notify(const MenuWidget* widget, int event)
{
    if (Options::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    int id;
    const unsigned int arrowsKey = reinterpret_cast<unsigned int>(getWidgetByIndex(manager, 18));
    // Defined before arrows so PRE orders the zero-path copies as retail.
    const MenuWidget* const arrowsWidget = reinterpret_cast<const MenuWidget*>(arrowsKey);
    const Widgets::Arrows* arrows = reinterpret_cast<const Widgets::Arrows*>(arrowsKey);
    const unsigned int settingKey = reinterpret_cast<unsigned int>(ogsWidget26(manager, 26));
    MenuWidget* setting = reinterpret_cast<MenuWidget*>(settingKey);
    char text[16];
    id = _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].id;
    if (widget == arrowsWidget) {
        // No-code branch-probability hint: the aggregate copy hides the range
        // test from the opcode heuristic until SRA folds it back.
        struct EventGate { int open; };
        const EventGate gate = { static_cast<unsigned int>(event - 1) <= 1u };
        const EventGate copy = gate;
        if (copy.open != 1) {
            // No-code hint: the guarded no-op call cancels the call heuristic.
            __builtin_prefetch(widget);
            return false;
        }
        _ZN7Widgets11GameSetting8SetTitleEPKc(setting, _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].title);
        _ZN7Widgets11GameSetting10SetTitleIdEi(setting, _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].titleId);
        switch (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].type) {
        case 0:
            _ZN7Widgets11GameSetting13ShowSelectionEv(setting);
            _ZN7Widgets11GameSetting12HideButtonOkEv(setting);
            switch (id) {
            case 0:
                selections[0] = ScriptManager::getInstance()->unknown78;
                break;
            case 1:
                selections[1] = PlayerTest::GetPlayer()->damageDisabled;
                break;
            case 2:
                selections[2] = Application::GetInstance()->GetWeaponManager()->areAmmoUnlimited();
                break;
            case 3:
                selections[3] = PlayerTest::GetPlayer()->isRichAsCroesus();
                break;
            }
            _ZN7Widgets11GameSetting10SetValueIdEi(setting, selections[id] ? PLATFORM_TEXT_ID(0x1029, 0x1027) : PLATFORM_TEXT_ID(0x102a, 0x1028));
            break;
        case 1:
            _ZN7Widgets11GameSetting13HideSelectionEv(setting);
            _ZN7Widgets11GameSetting12ShowButtonOkEv(setting);
            break;
        case 2:
            selections[id] = 0;
            _ZN7Widgets11GameSetting13ShowSelectionEv(setting);
            _ZN7Widgets11GameSetting12ShowButtonOkEv(setting);
            switch (id) {
            case 4:
                _ZN7Widgets11GameSetting8SetValueEPKc(setting, ogsNone);
                break;
            case 7:
                _ZN7Widgets11GameSetting8SetValueEPKc(setting, ogsChapterOne);
                break;
            }
            break;
        }
        const_cast<Widgets::Arrows*>(arrows)->UpdateLocalization();
        setting->UpdateLocalization();
        return true;
    }
    __builtin_prefetch(arrows);
    if (reinterpret_cast<unsigned int>(widget) != settingKey)
        return false;
    int step;
    switch (event) {
    case 3:
        step = 1;
        break;
    case 1:
        switch (id) {
        case 4:
            // No-code hint: dead test (known false here) raises the target's
            // estimated frequency at profile time; folded by DOM after SRA.
            if (__builtin_expect(({ struct L { int k; } u = { id }; L t = u; t.k != 4; }), 0))
                goto reach;
            if (selections[4])
                Application::GetInstance()->GetWeaponManager()->unlockAllWeapons();
            else
                Application::GetInstance()->GetWeaponManager()->lockAllWeapons();
            break;
        case 5:
        reach:
            ScriptManager::getInstance()->reachRunningCommand(3);
            break;
        case 6:
            ScriptManager::getInstance()->rewindRunningScripts();
            break;
        case 7:
            ScriptManager::getInstance()->resetGame(false, chapterStartup[selections[7]]);
            break;
        }
        return true;
    case 2:
        step = -1;
        break;
    default: {
        OptionGameSettingPreferencesView preferences;
        // No-code allocation hint: the identical arms are cross-jumped after
        // reload and the test is deleted, but the extra settingKey reference
        // lowers its global-alloc priority below arrowsKey (retail sl/r9).
        if (reinterpret_cast<unsigned int>(this) == settingKey)
            _ZN11PreferencesC1Ev(&preferences);
        else
            _ZN11PreferencesC1Ev(&preferences);
        const char* const filename = _ZN11Preferences18GetDefaultFilenameEv();
        _ZN11Preferences13SampleAndSaveEPKc(&preferences, filename);
        _ZN11PreferencesD1Ev(&preferences);
        return false;
    }
    }
    if (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count > 0) {
        int& selection = selections[id];
        selection += step;
        if (selection >= _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count)
            selection = 0;
        else {
            // No-code hint: guarded no-op call lowers this arm's frequency.
            __builtin_prefetch(widget);
            if (selection < 0)
                selection = _ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].count - 1;
        }
    }
    switch (_ZN5Menus18OptionGameSettings14s_gameSettingsE[arrows->GetCurrentPage()].type) {
    case 0:
        _ZN7Widgets11GameSetting10SetValueIdEi(setting, selections[id] ? PLATFORM_TEXT_ID(0x1029, 0x1027) : PLATFORM_TEXT_ID(0x102a, 0x1028));
        switch (id) {
        case 0:
            if (selections[0])
                ScriptManager::getInstance()->unknown78 = true;
            else
                ScriptManager::getInstance()->unknown78 = false;
            break;
        case 1:
        case1:
            PlayerTest::GetPlayer()->damageDisabled = selections[1] != 0;
            break;
        case 2:
            Application::GetInstance()->GetWeaponManager()->unlimitedAmmo(selections[2] != 0);
            break;
        case 3:
            // No-code hint: dead test (known false here) raises the target's
            // estimated frequency at profile time; folded by DOM after SRA.
            if (__builtin_expect(({ struct L { int k; } u = { id }; L t = u; t.k != 3; }), 0))
                goto case1;
            PlayerTest::GetPlayer()->richAsCroesus(selections[3] != 0);
            break;
        }
        break;
    case 2:
        switch (id) {
        case 4:
            _ZN7Widgets11GameSetting8SetValueEPKc(setting, selections[4] ? ogsAll : ogsNone);
            break;
        case 7:
            sprintf(text, ogsChapterFormat, selections[7] + 1);
            _ZN7Widgets11GameSetting8SetValueEPKc(setting, text);
            break;
        }
        break;
    }
    setting->UpdateLocalization();
    return true;
}
#endif

extern "C" {
int _ZNK7Widgets6IGMenu20GetLastPressedButtonEv(const void*);
void _ZN11MenuManager8switchToEPKcb(MenuManager*, const char*, bool);
}
static const char servicesWeaponShopName[] = "ServiceWeaponShop";
static const char servicesCarRentalName[] = "ServiceCarRental";
bool Menus::Services::Notify(const MenuWidget* widget, int event)
{
    if (InGameMenu::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
#if defined(__APPLE__)
    // Retail tests widget and event with separate branches (no cmpeq).
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    if (widget == menu) if (event == 2) {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown316fc(222, false, 0, true);
#else
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    if (widget == menu && event == 2) {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(222, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        switch (menu->GetLastPressedButton()) {
        case 0: _ZN11MenuManager8switchToEPKcb(manager, serviceMissionsName, false); break;
        case 1: _ZN11MenuManager8switchToEPKcb(manager, servicesWeaponShopName, false); break;
        case 2: _ZN11MenuManager8switchToEPKcb(manager, servicesCarRentalName, false); break;
        case 3: _ZN11MenuManager8switchToEPKcb(manager, serviceCorruptionName, false); break;
        }
        return true;
    }
    return false;
}

namespace Widgets {
class Volumes : public MenuWidget {
public:
    Volumes();
    virtual void Show();
    virtual void Hide(bool);
    virtual void OnEvent(RenderFX::Event&);
    virtual void UpdateLocalization();
    void SetPlaylist(int playlist);

private:
    static int s_playlist;
    int selectedPlaylist;
};
}

#if defined(__APPLE__)
// iPad (0xcc810): plain re-reads of the member, no default case.
bool Menus::OptionVolumes::Notify(const MenuWidget* widget, int event)
{
    if (Options::Notify(widget, event))
        return true;
    Widgets::Volumes* volumes = static_cast<Widgets::Volumes*>(getWidgetByIndex(MenuManager::getInstance(), 7));
    if (widget == volumes) {
        const int previous = selectedChannel;
        switch (event) {
        case 1:
            if (--selectedChannel < -2)
                selectedChannel = SoundManager::getInstance()->getPlaylistCount() - 1;
            break;
        case 2:
            if (++selectedChannel >= SoundManager::getInstance()->getPlaylistCount())
                selectedChannel = -2;
            break;
        }
        if (selectedChannel != previous) {
            volumes->SetPlaylist(selectedChannel);
            volumes->UpdateLocalization();
            return true;
        }
    }
    return false;
}
#else
bool Menus::OptionVolumes::Notify(const MenuWidget* widget, int event)
{
    if (Options::Notify(widget, event))
        return true;
    Widgets::Volumes* volumes = static_cast<Widgets::Volumes*>(MenuManager::getInstance()->getWidgetByIndex(7));
    if (widget != volumes)
        return false;
    const int previous = selectedChannel;
    int playlist;
    if (event == 1) {
        playlist = --selectedChannel;
        if (playlist < -2)
            playlist = selectedChannel = SoundManager::getInstance()->getPlaylistCount() - 1;
    } else if (event == 2) {
        ++selectedChannel;
        if (selectedChannel >= SoundManager::getInstance()->getPlaylistCount())
            playlist = selectedChannel = -2;
        else
            playlist = selectedChannel;
    } else {
        return false;
    }
    if (previous == playlist)
        return false;
    volumes->SetPlaylist(playlist);
    volumes->UpdateLocalization();
    return true;
}
#endif

bool Menus::Infos::Notify(const MenuWidget* widget, int event)
{
#if defined(__APPLE__)
    if (InGameMenu::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    if (widget == menu) {
        // iPad: event 3 runs the Android button-4 path; buttons are 0-3 only.
        switch (event) {
        case 2:
            SoundManager::getInstance()->unknown316fc(222, false, 0, true);
            switch (menu->GetLastPressedButton()) {
            case 0:
                _ZN11MenuManager8switchToEPKcb(manager, infoAchievementsName, false);
                break;
            case 1:
                _ZN11MenuManager8switchToEPKcb(manager, infoStatisticsName, false);
                break;
            case 2:
                _ZN11MenuManager8switchToEPKcb(manager, infoHelpName, false);
                break;
            case 3:
                _ZN11MenuManager8switchToEPKcb(manager, infoAboutName, false);
                break;
            }
            return true;
        case 3:
            _ZN11MenuManager10clearFocusEv(manager);
            if (_ZN9GSLoading12isGameLoadedEv()) {
                unknown104 = true;
                Dialog* confirmation = static_cast<Dialog*>(manager->getState(confirmMenuName));
                confirmation->SetMessage(static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4
                    ? PLATFORM_TEXT_ID(0x1021, 0x101f) : PLATFORM_TEXT_ID(0x1020, 0x101e));
                manager->push(confirmMenuName, false);
            } else {
                launchTwitter();
            }
            break;
        }
    }
    return false;
#else
    if (InGameMenu::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    if (!(widget == menu && event == 2))
        return false;

    SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
    sound->unknown316fc(222, false, 0, true);
#else
    sound->unknown140 = true;
    sound->playEx(222, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif

    switch (menu->GetLastPressedButton()) {
    case 0:
        _ZN11MenuManager8switchToEPKcb(manager, infoAchievementsName, false);
        break;
    case 1:
        _ZN11MenuManager8switchToEPKcb(manager, infoStatisticsName, false);
        break;
    case 2:
        _ZN11MenuManager8switchToEPKcb(manager, infoHelpName, false);
        break;
    case 3:
        _ZN11MenuManager8switchToEPKcb(manager, infoAboutName, false);
        break;
    case 4:
        _ZN11MenuManager10clearFocusEv(manager);
        if (_ZN9GSLoading12isGameLoadedEv()) {
            unknown104 = true;
            Dialog* confirmation = static_cast<Dialog*>(manager->getState(confirmMenuName));
            confirmation->SetMessage(static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4
                ? PLATFORM_TEXT_ID(0x1021, 0x101f) : PLATFORM_TEXT_ID(0x1020, 0x101e));
            manager->push(confirmMenuName, false);
        } else {
            launchTwitter();
        }
        break;
    }
    return true;
#endif
}

namespace Widgets {
class Shop : public MenuWidget {
public:
    Shop();
    void SetAvailabilityText(int id);
    int GetSelectedItem() const;
    void Reset();
    void SetItem(int index, int textId, int value, const char* frame, int flags);
#if defined(__APPLE__)
    void SetItem(int index, int textId, int value, const char* frame, bool owned, int flags);
#endif
    virtual void OnEvent(RenderFX::Event& event);
    virtual void UpdateLocalization();

private:
    struct Item {
        Item() : textId(-1), value(0), flags(0) {}
        int textId;
        int value;
        int flags;
    };
    Item items[4];
    int selectedItem;
    int availabilityTextId;
};
}


struct CarRentalOffer {
    const char* name;
    int textId;
    int price;
};
extern "C" { extern CarRentalOffer** _ZN11MenuManager15s_CarRentalDataE; }
// Retail shares "%s%s" with MenuWidget at 0x00419e70; the linker binds it there.
extern const char carRentalTutorialPartFormat[] __attribute__((visibility("hidden")));
static const char carRentalSelectedSuffix[] = "_sel";

#if defined(__APPLE__)
// iPad (0xccac0): eight cars per page.
bool Menus::ServiceCarRental::Notify(const MenuWidget* widget, int event)
{
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    Widgets::Arrows* arrows = static_cast<Widgets::Arrows*>(manager->getWidgetByIndex(18));
    Widgets::Shop* shop = static_cast<Widgets::Shop*>(manager->getWidgetByIndex(3));
    void* menu = manager->getWidgetByIndex(1);
    if (widget == arrows) {
        switch (event) {
        case 1:
        case 2:
            break;
        default:
            return false;
        }
        if (!manager->isInGameMenu())
            _ZN7Widgets6IGMenu11HideButtonsEv(menu);
        shop->SetAvailabilityText(0x1039);
        shop->Reset();
        PlayerTest* player = PlayerTest::GetPlayer();
        for (int i = 0; i < 8; ++i) {
            int index = arrows->GetCurrentPage() * 8 + i;
            if (index >= _ZN11MenuManager20s_CarRentalDataCountE)
                break;
            int price = _ZN11MenuManager15s_CarRentalDataE[index]->price * scale;
            const char* name;
            const char* suffix;
            int flags;
            if (player->contextWord == 0 && (player->isRichAsCroesus() || price <= player->cash)) {
                flags = 7;
                name = _ZN11MenuManager15s_CarRentalDataE[index]->name;
                suffix = carRentalSelectedSuffix;
            } else {
                flags = 6;
                name = _ZN11MenuManager15s_CarRentalDataE[index]->name;
                suffix = "";
            }
            char frame[32];
            sprintf(frame, "%s%s", name, suffix);
            shop->SetItem(i, _ZN11MenuManager15s_CarRentalDataE[index]->textId, price, frame, false, flags);
        }
        UpdateLocalization();
        return true;
    }
    if (widget == shop) {
        switch (event) {
        case 1:
            // Single-case switch: retail returns the tested event register.
        int selected = shop->GetSelectedItem();
        selectedVehicle = arrows->GetCurrentPage() * 8 + selected;
        static_cast<Dialog*>(manager->getState(confirmMenuName))->SetMessage(0x101e);
        manager->push(confirmMenuName, false);
        return true;
        }
    }
    return false;
}
#else
bool Menus::ServiceCarRental::Notify(const MenuWidget* widget, int event)
{
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    Widgets::Arrows* arrows = static_cast<Widgets::Arrows*>(manager->getWidgetByIndex(18));
    Widgets::Shop* shop = static_cast<Widgets::Shop*>(manager->getWidgetByIndex(3));
    if (widget == arrows) {
        switch (event) {
        case 1:
        case 2:
            break;
        default:
            return false;
        }
        shop->SetAvailabilityText(0x103b);
        shop->Reset();
        PlayerTest* player = PlayerTest::GetPlayer();
        for (int i = 0; i < 4; ++i) {
            int index = arrows->GetCurrentPage() * 4 + i;
            if (index >= _ZN11MenuManager20s_CarRentalDataCountE)
                break;
            int price = _ZN11MenuManager15s_CarRentalDataE[index]->price * scale;
            const char* name;
            const char* suffix;
            int flags;
            if (player->contextWord == 0 && (player->isRichAsCroesus() || price <= player->cash)) {
                flags = 7;
                name = _ZN11MenuManager15s_CarRentalDataE[index]->name;
                suffix = carRentalSelectedSuffix;
            } else {
                flags = 6;
                name = _ZN11MenuManager15s_CarRentalDataE[index]->name;
                suffix = localStartupEmptyText;
            }
            char frame[32];
            sprintf(frame, carRentalTutorialPartFormat, name, suffix);
            shop->SetItem(i, _ZN11MenuManager15s_CarRentalDataE[index]->textId, price, frame, flags);
        }
        UpdateLocalization();
        return true;
    }
    if (widget == shop && event == 1) {
        int selected = shop->GetSelectedItem();
        selectedVehicle = arrows->GetCurrentPage() * 4 + selected;
        static_cast<Dialog*>(manager->getState(confirmMenuName))->SetMessage(PLATFORM_TEXT_ID(0x1020, 0x101e));
        manager->push(confirmMenuName, false);
        return true;
    }
    return false;
}
#endif

bool Menus::ServiceWeaponShop::Notify(const MenuWidget* widget, int event)
{
#if defined(__APPLE__)
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    Widgets::Arrows* arrows = static_cast<Widgets::Arrows*>(manager->getWidgetByIndex(18));
    Widgets::Shop* shop = static_cast<Widgets::Shop*>(manager->getWidgetByIndex(3));
    if (widget == arrows) {
        if (static_cast<unsigned int>(event) - 1u > 1u)
            return false;
        Refresh();
        return true;
    } else if (widget == shop) {
        // One-case switch: retail keeps a separate event branch (no cmpeq).
        switch (event) {
        case 1: {
            const int selected = shop->GetSelectedItem();
            // The iPad shop page holds 8 items.
            selectedWeapon = arrows->GetCurrentPage() * 8 + selected;
            static_cast<Dialog*>(manager->getState(confirmMenuName))->SetMessage(PLATFORM_TEXT_ID(0x1024, 0x1022));
            manager->push(confirmMenuName, false);
            return true;
        }
        }
    }
    return false;
#else
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    Widgets::Arrows* arrows = static_cast<Widgets::Arrows*>(manager->getWidgetByIndex(18));
    Widgets::Shop* shop = static_cast<Widgets::Shop*>(manager->getWidgetByIndex(3));
    if (widget == arrows) {
        if (static_cast<unsigned int>(event) - 1u > 1u)
            return false;
        Refresh();
        return true;
    }
    if (widget == shop && event == 1) {
        const int selected = shop->GetSelectedItem();
        selectedWeapon = arrows->GetCurrentPage() * 4 + selected;
        static_cast<Dialog*>(manager->getState(confirmMenuName))->SetMessage(PLATFORM_TEXT_ID(0x1024, 0x1022));
        manager->push(confirmMenuName, false);
        return true;
    }
    return false;
#endif
}

struct WeaponShopEntry {
    int price;
    union { int code; unsigned short category; };
    int textId;
    const char* frame;
#if defined(__APPLE__)
    // The iPad's 24-byte entries add the selected frame; +0x15 marks an entry unlocked for the shop.
    const char* selectedFrame;
    bool contextRestricted;
    bool available;
#else
    bool contextRestricted;
#endif
};
extern "C" { extern WeaponShopEntry _ZN11MenuManager16s_WeaponShopDataE[]; }

#if defined(__APPLE__)
// iPad: the shop index of the item'th unlocked entry, or -1.
int Menus::ServiceWeaponShop::GetEntryIndex(int item)
{
    int visible = 0;
    for (int index = 0; index < MenuManager::s_WeaponShopDataCount; ++index) {
        if (_ZN11MenuManager16s_WeaponShopDataE[index].available) {
            if (visible == item)
                return index;
            ++visible;
        }
    }
    return -1;
}

// iPad: unlocks the score-gated entries (types 198 and 199) and counts the unlocked ones.
int Menus::ServiceWeaponShop::UpdateAvailability()
{
    PlayerTest* player = PlayerTest::GetPlayer();
    int available = 0;
    const int count = MenuManager::s_WeaponShopDataCount;
    for (int index = 0; index < count; ++index) {
        WeaponShopEntry& entry = _ZN11MenuManager16s_WeaponShopDataE[index];
        const int type = entry.code & 0xffff;
        const int value = entry.code >> 16;
        int required = type == 199 && value == 1 ? 30000 : 0;
        if (type == 199 && value == 5)
            required = 40000;
        if (type == 199 && value == 3)
            required = 50000;
        if (value == 1 && type == 198)
            required = 60000;
        if (value == 5 && type == 198)
            required = 70000;
        if (value == 3 && type == 198)
            required = 80000;
        const int score = AchievementManager::s_achievementManager->getStatFromID(8)->getValue();
        if (player->isRichAsCroesus() || required <= score) {
            ++available;
            entry.available = true;
        } else {
            entry.available = false;
        }
    }
    return available;
}
#endif

#if defined(__APPLE__)
// WeaponManager::ownsWeapon (0x80b0c): whether the weapon, or its silver or gold skin, is owned.
extern "C" bool _ZN13WeaponManager10ownsWeaponEibb(WeaponManager* weapons, int weapon, bool silver, bool gold);

void Menus::ServiceWeaponShop::Refresh()
{
    int score;
    Widgets::Shop* shop;
    WeaponManager* weapons;
    PlayerTest* player;
    int i;
    Widgets::Arrows* arrows;
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
    shop = static_cast<Widgets::Shop*>(3 < table.count ? table.widgets[3] : 0);
    if (18 < table.count)
        arrows = static_cast<Widgets::Arrows*>(table.widgets[18]);
    else
        arrows = 0;
    weapons = Application::GetInstance()->GetWeaponManager();
    void* menu = getWidgetByIndex(1);
    if (!MenuManager::getInstance()->isInGameMenu())
        _ZN7Widgets6IGMenu11HideButtonsEv(menu);
    shop->Reset();
    shop->SetAvailabilityText(weapons->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 ? 0x1039 : 0x1048);
    player = PlayerTest::GetPlayer();
    for (i = 0; i != 8; ++i) {
        const int index = GetEntryIndex(arrows->GetCurrentPage() * 8 + i);
        if (index >= MenuManager::s_WeaponShopDataCount || index < 0)
            break;
        WeaponShopEntry& entry = _ZN11MenuManager16s_WeaponShopDataE[index];
        const int price = static_cast<int>(entry.price * scale);
        const int type = entry.code & 0xffff;
        const int value = entry.code >> 16;
        int flags;
        if (weapons->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 && (inGame || !entry.contextRestricted))
            flags = 6 | (player->contextWord == 0 && (player->isRichAsCroesus() || price <= player->cash));
        else
            flags = 4;
        bool owned;
        if (type == 165) {
            owned = _ZN13WeaponManager10ownsWeaponEibb(weapons, value, false, false);
        } else if (type == 198 || type == 199) {
            int required = type == 199 && value == 1 ? 30000 : 0;
            if (type == 199 && value == 5)
                required = 40000;
            if (type == 199 && value == 3)
                required = 50000;
            if (value == 1 && type == 198)
                required = 60000;
            if (value == 5 && type == 198)
                required = 70000;
            if (value == 3 && type == 198)
                required = 80000;
            score = AchievementManager::s_achievementManager->getStatFromID(8)->getValue();
            if ((inGame || !entry.contextRestricted) && (player->isRichAsCroesus() || required <= score))
                flags |= 1;
            else
                flags &= ~1;
            owned = _ZN13WeaponManager10ownsWeaponEibb(weapons, value, type == 198, type == 199);
        } else {
            owned = false;
        }
        if (type == 75) {
            switch (value) {
            case 2:
                if (player->getMaxHealth() == player->getHealth()) {
                    flags &= ~1;
                    owned = true;
                }
                break;
            case 1:
                if (player->getContextArmor() == 200) {
                    flags &= ~1;
                    owned = true;
                }
                break;
            }
        }
        shop->SetItem(i, entry.textId, price, (flags & 1) ? entry.selectedFrame : entry.frame, owned, flags);
    }
    UpdateLocalization();
}
#else
void Menus::ServiceWeaponShop::Refresh()
{
    int count;
    WeaponManager* weapons;
    PlayerTest* player;
    int price;
    Widgets::Shop* shop;
    Widgets::Arrows* arrows;
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
    shop = static_cast<Widgets::Shop*>(3 < table.count ? table.widgets[3] : 0);
    // Retail places the missing-arrows block after __stack_chk_fail.
    arrows = static_cast<Widgets::Arrows*>(__builtin_expect(18 < table.count, 1) ? table.widgets[18] : 0);
    weapons = Application::GetInstance()->GetWeaponManager();
    shop->Reset();
    shop->SetAvailabilityText(
        weapons->getWeaponLimitedTo(PlayerTest::AnyContext) != -1 ? 0x104a : 0x103b);
    player = PlayerTest::GetPlayer();
    count = MenuManager::s_WeaponShopDataCount;
    for (int i = 0; i != 4; ++i) {
        int index = arrows->GetCurrentPage() * 4 + i;
        if (i >= count)
            break;
        price = static_cast<int>(_ZN11MenuManager16s_WeaponShopDataE[index].price * scale);
        int flags;
        if (weapons->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 && (inGame || !_ZN11MenuManager16s_WeaponShopDataE[index].contextRestricted))
            flags = (player->contextWord == 0 && (player->isRichAsCroesus() || price <= player->cash)) ? 7 : 6;
        else
            flags = 4;
        int code = _ZN11MenuManager16s_WeaponShopDataE[index].code;
        switch (_ZN11MenuManager16s_WeaponShopDataE[index].category) {
        case 73:
            switch (code >> 16) {
            case 2:
                if (player->getMaxHealth() == player->getHealth())
                    flags &= ~1;
                break;
            case 1:
                if (player->getContextArmor() == 200)
                    flags &= ~1;
                break;
            }
            break;
        }
        char frame[32];
        sprintf(frame, carRentalTutorialPartFormat, _ZN11MenuManager16s_WeaponShopDataE[index].frame,
                (flags & 1) ? carRentalSelectedSuffix : localStartupEmptyText);
        shop->SetItem(i, _ZN11MenuManager16s_WeaponShopDataE[index].textId, price, frame, flags);
    }
    UpdateLocalization();
}
#endif

#include "../missions/MissionData.h"
namespace Widgets {
class Mission : public MenuWidget {
public:
    Mission();
    virtual void Show();
    virtual void OnEvent(RenderFX::Event&);
    virtual void UpdateLocalization();
    void SetScript(const Script* value);

private:
    const Script* script;
};
}

#if defined(__APPLE__)
// iPad (0xcce34)
bool Menus::ServiceMissions::Notify(const MenuWidget* widget, int event)
{
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    Widgets::Arrows* arrows = static_cast<Widgets::Arrows*>(getWidgetByIndex(manager, 18));
    if (widget == arrows) {
        switch (event) {
        case 1:
        case 2: {
            ScriptManager* scriptManager = ScriptManager::getInstance();
            std::vector<Script*> scripts;
            scriptManager->getAvailableMissionScripts(scripts);
            Mission* mission = static_cast<Mission*>(ScriptManager::getInstance()->getMission());
            Application::GetInstance();
            const Script* chosen = 0;
            const Structs::Mission* record = 0;
            int valid = 0;
            for (unsigned int i = 0; i < scripts.size() && valid <= arrows->GetCurrentPage(); ++i) {
                record = mission->mission(scripts[i]->getMissionId());
                if (record) {
                    // Shift instead of an index: keeps this read separate from the one above.
                    chosen = *reinterpret_cast<Script**>(reinterpret_cast<char*>(&*scripts.begin()) + (i << 2));
                    ++valid;
                }
            }
            Widgets::Mission* missionWidget = static_cast<Widgets::Mission*>(getWidgetByIndex(manager, 6));
            missionWidget->SetScript(chosen);
            missionWidget->UpdateLocalization();
            Widgets::Title* title = static_cast<Widgets::Title*>(getWidgetByIndex(manager, 15));
            if (record)
                title->SetTextId(record->unknown16);
            else
                title->SetTextId(0x1048);
            title->UpdateLocalization();
            return true;
        }
        }
    }
    return false;
}
#else
bool Menus::ServiceMissions::Notify(const MenuWidget* widget, int event)
{
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
    void* pageSlot = 18 < table.count ? table.widgets[18] : 0;
    const MenuWidget* pageWidget = static_cast<const MenuWidget*>(pageSlot);
    const Widgets::Arrows* arrows = static_cast<const Widgets::Arrows*>(pageSlot);
    if (widget != pageWidget)
        return false;
    switch (event) {
    case 1:
    case 2:
        break;
    default:
        return false;
    }
    ScriptManager* scriptManager = ScriptManager::getInstance();
    std::vector<Script*> scripts;
    scriptManager->getAvailableMissionScripts(scripts);
    Mission* mission = static_cast<Mission*>(ScriptManager::getInstance()->getMission());
    Application::GetInstance();
    const Script* chosen = 0;
    const Structs::Mission* record = 0;
    int valid = 0;
#if defined(__APPLE__)
    // Unsigned loop index: retail compares index against size (cmp index, size; bhs).
    for (unsigned i = 0; i < scripts.size() && valid <= arrows->GetCurrentPage(); ++i) {
#else
    for (int i = 0; i < scripts.size() && valid <= arrows->GetCurrentPage(); ++i) {
#endif
        record = mission->mission(scripts[i]->getMissionId());
        if (record) {
            chosen = scripts[i];
            ++valid;
        }
    }
    Widgets::Mission* missionWidget;
    if (table.count <= 6)
        missionWidget = 0;
    else
        missionWidget = static_cast<Widgets::Mission*>(table.widgets[6]);
    missionWidget->SetScript(chosen);
    missionWidget->UpdateLocalization();
    Widgets::Title* title = static_cast<Widgets::Title*>(15 < table.count ? table.widgets[15] : 0);
    if (record)
        title->SetTextId(record->unknown16);
    else
        title->SetTextId(PLATFORM_TEXT_ID(0x104a, 0x1048));
    title->UpdateLocalization();
    return true;
}
#endif


namespace Widgets { class Corruption : public MenuWidget { public: void SetWantedLevel(int level); }; }

bool Menus::ServiceCorruption::Notify(const MenuWidget* widget, int event)
{
    if (Services::Notify(widget, event))
        return true;
    MenuManager* manager = MenuManager::getInstance();
#if defined(__APPLE__)
    Widgets::Corruption* corruption = static_cast<Widgets::Corruption*>(manager->getWidgetByIndex(5));
    // Retail tests widget and event with separate branches (no cmpeq).
    if (widget == corruption) if (event == 1) {
#else
    Widgets::Corruption* corruption = static_cast<Widgets::Corruption*>(getWidgetByIndex(manager, 5));
    if (widget == corruption && event == 1) {
#endif
        int level = WantedLevelManager::getInstance()->unknown8;
        PlayerTest* player = PlayerTest::GetPlayer();
        if (level > 0 && (player->isRichAsCroesus() || player->cash >= 1500)) {
            --level;
            WantedLevelManager* wanted = WantedLevelManager::getInstance();
            wanted->unknown8 = level < 0 ? 0 : (level > 5 ? 5 : level);
            wanted->_processWantedLevel();
            player->subCash(1500);
            corruption->SetWantedLevel(level);
            UpdateLocalization();
            return true;
        }
    }
    return false;
}

bool Menus::Map::Notify(const MenuWidget* widget, int event)
{
#if defined(__APPLE__)
    if (InGameMenu::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    // Retail tests widget and event with separate branches (no cmpeq).
    if (widget != menu)
        return false;
    switch (event) {
    case 2:
        break;
    default:
        return false;
    }

    // iPad: every button but 3 first calls the Objective-C helper.
    if (menu->GetLastPressedButton() != 3)
        unknown210b8();
    switch (menu->GetLastPressedButton()) {
    case 0:
        manager->push(serviceMissionsName, false);
        break;
    case 1:
        manager->push(optionVolumesName, false);
        break;
    case 2:
        manager->push(infoAchievementsName, false);
        break;
    case 3:
        unknown104 = true;
        Dialog* confirmation = static_cast<Dialog*>(manager->getState(confirmMenuName));
        confirmation->SetMessage(static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4
            ? PLATFORM_TEXT_ID(0x1021, 0x101f) : PLATFORM_TEXT_ID(0x1020, 0x101e));
        manager->push(confirmMenuName, false);
        break;
    }
    return true;
#else
    if (InGameMenu::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    const Widgets::IGMenu* menu = static_cast<const Widgets::IGMenu*>(manager->getWidgetByIndex(1));
    if (!(widget == menu && event == 2))
        return false;

    switch (menu->GetLastPressedButton()) {
    case 1:
        manager->push(optionVolumesName, false);
        break;
    case 2:
        manager->push(infoAchievementsName, false);
        break;
    case 0:
        manager->push(serviceMissionsName, false);
        return true;
    case 3:
        unknown104 = true;
        Dialog* confirmation = static_cast<Dialog*>(manager->getState(confirmMenuName));
        confirmation->SetMessage(static_cast<const Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4
            ? PLATFORM_TEXT_ID(0x1021, 0x101f) : PLATFORM_TEXT_ID(0x1020, 0x101e));
        manager->push(confirmMenuName, false);
        break;
    }
    return true;
#endif
}

struct CarRentalVehicleOffer {
    const char* name;
    int textId;
    int price;
    int metatype;
};
struct CarRentalSpawnPoint {
    void* vtable;
    irr::core::vector3d<float> position;
    float rotation[4];
    unsigned char unknown32[6];
    unsigned char spawnGroup;
};
struct CarRentalOctTreeEntry {
    int unknown0;
    int unknown4;
    CarRentalSpawnPoint* point;
};
struct CarRentalOctTreeList {
    CarRentalOctTreeEntry** data;
    unsigned int allocated;
    unsigned int used;
};
struct CarRentalOctTree {
    int unknown0;
    CarRentalOctTreeList* list;
};
struct CarRentalPlayerFlags {
    unsigned char unknown0[240];
    unsigned int flags;
};
struct CarRentalPhysics {
    int unknown0;
    int unknown4;
    const void* info;
};
extern "C" {
LevelObject* _ZN17GameObjectManager28CreateGameObjectFromMetatypeEi(void* manager, int metatype);
extern void* _ZN17GameObjectManager5s_gomE;
bool _ZNK10SpawnPoint17hasCloseNeighborsEv(const CarRentalSpawnPoint* point);
extern const int** _ZN10SpawnPoint19s_metatypesSpawnCstE;
void _ZN16PhysicAttributes13SetPhysicInfoERK10PhysicInfoi(PhysicAttributes* physics, const void* info, int slot);
float _ZN16PhysicAttributes9GetHeightERKN3irr4core8vector3dIfEEib(PhysicAttributes* physics,
    const irr::core::vector3d<float>& position, int flag, bool detailed);
void _ZN7Vehicle4rentEb(LevelObject* vehicle, bool rented);
}

#if defined(__APPLE__)
// iPad: as an inline test this moves the loop's distance block to the function end.
// iPad: kept as an accessor because the number of inline calls in this file decides
// which menu destructors GCC inlines (equal cost, taken in heap order).
static inline int offerMetatype(int index)
{
    return reinterpret_cast<CarRentalVehicleOffer*>(_ZN11MenuManager15s_CarRentalDataE[index])->metatype;
}

static inline bool isCarSpawn(const CarRentalSpawnPoint* point)
{
    return *_ZN10SpawnPoint19s_metatypesSpawnCstE[point->spawnGroup] == 11;
}

// iPad (0xc9ea0): distances through vector3d::getDistanceFromSQ.
void Menus::ServiceCarRental::Update()
{
    if (selectedVehicle >= 0) {
        MenuManager* manager = MenuManager::getInstance();
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            PlayerTest* player = PlayerTest::GetPlayer();
            int price = static_cast<int>(_ZN11MenuManager15s_CarRentalDataE[selectedVehicle]->price * scale);
            if (player->isRichAsCroesus() || price <= player->cash) {
                LevelObject* vehicle = _ZN17GameObjectManager28CreateGameObjectFromMetatypeEi(_ZN17GameObjectManager5s_gomE,
                    offerMetatype(selectedVehicle));
                CarRentalOctTreeList* list = reinterpret_cast<CarRentalOctTree*>(GS3DStuff::getSceneOctTree())->list;
                irr::core::vector3d<float> position = player->GetPosition();
                if (static_cast<Character*>(player)->isInVehicle() && player->getVehicle())
                    position = reinterpret_cast<LevelObject*>(player->getVehicle())->GetPosition();
                CarRentalSpawnPoint* best = 0;
                float bestDistance = 0.0f;
                for (unsigned int i = 0; i < list->used; ++i) {
                    CarRentalSpawnPoint* point = list->data[i]->point;
                    if (!point || !isCarSpawn(point))
                        continue;
                    float distance = position.getDistanceFromSQ(point->position);
                    const bool closer = !best || bestDistance > distance;
                    if (!closer)
                        continue;
                    if (_ZNK10SpawnPoint17hasCloseNeighborsEv(point))
                        continue;
                    best = point;
                    bestDistance = distance;
                }
                irr::core::vector3d<float> location = best->position;
                vehicle->enable();
                _ZN16PhysicAttributes13SetPhysicInfoERK10PhysicInfoi(vehicle->getPhysicAttributes(),
                    reinterpret_cast<CarRentalPhysics*>(static_cast<Character*>(player)->getPhysicAttributes())->info, 0);
                location.Z = _ZN16PhysicAttributes9GetHeightERKN3irr4core8vector3dIfEEib(
                    vehicle->getPhysicAttributes(), location, 0, false);
                vehicle->SetRotation(reinterpret_cast<const irr::core::quaternion&>(best->rotation));
                vehicle->SetPosition(location);
                vehicle->showHighlight(1);
                player->setLastUsedVehicle(reinterpret_cast<Vehicle*>(vehicle));
                _ZN7Vehicle4rentEb(vehicle, true);
                vehicle->OnSpawn();
                vehicle->Stop();
                player->subCash(price);
                static_cast<MenuWidget*>(getWidgetByIndex(manager, 16))->UpdateLocalization();
                SoundManager::getInstance()->unknown316fc(147, false, 0, true);
                MenuManager::getInstance()->popTo(mapName, false, true);
            }
        } else {
            SoundManager::getInstance()->unknown316fc(219, false, 0, true);
        }
        selectedVehicle = -1;
    }
}
#else
void Menus::ServiceCarRental::Update()
{
    MenuState::Update();
    if (selectedVehicle >= 0) {
        MenuManager* manager = MenuManager::getInstance();
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            PlayerTest* player = PlayerTest::GetPlayer();
            int price = static_cast<int>(_ZN11MenuManager15s_CarRentalDataE[selectedVehicle]->price * scale);
            if (player->isRichAsCroesus() || price <= player->cash) {
                LevelObject* vehicle = _ZN17GameObjectManager28CreateGameObjectFromMetatypeEi(_ZN17GameObjectManager5s_gomE,
                    reinterpret_cast<CarRentalVehicleOffer*>(_ZN11MenuManager15s_CarRentalDataE[selectedVehicle])->metatype);
                CarRentalOctTreeList* list = reinterpret_cast<CarRentalOctTree*>(GS3DStuff::getSceneOctTree())->list;
                irr::core::vector3d<float> position = player->GetPosition();
                // Empty then-branch: this shape places the vehicle-position block after the
                // loop in instruction order, which gives retail's reload registers.
                if (!(reinterpret_cast<CarRentalPlayerFlags*>(player)->flags & 0x400u)
                    || !static_cast<Character*>(player)->getVehicle() || !player->getVehicle()) {
                } else
                    position = reinterpret_cast<LevelObject*>(player->getVehicle())->GetPosition();
                CarRentalSpawnPoint* best = 0;
                float bestDistance = 0.0f;
                for (unsigned int i = 0; i < list->used; ++i) {
                    CarRentalSpawnPoint* point = list->data[i]->point;
                    if (!point)
                        continue;
                    if (*_ZN10SpawnPoint19s_metatypesSpawnCstE[point->spawnGroup] != 11)
                        continue;
                    float dx = position.X - point->position.X;
                    float dy = position.Y - point->position.Y;
                    float dz = position.Z - point->position.Z;
                    float distance = dx * dx + dy * dy + dz * dz;
                    if (best && !(distance < bestDistance))
                        continue;
                    if (_ZNK10SpawnPoint17hasCloseNeighborsEv(point))
                        continue;
                    best = point;
                    bestDistance = distance;
                }
                irr::core::vector3d<float> location = best->position;
                vehicle->enable();
                _ZN16PhysicAttributes13SetPhysicInfoERK10PhysicInfoi(vehicle->getPhysicAttributes(),
                    reinterpret_cast<CarRentalPhysics*>(static_cast<Character*>(player)->getPhysicAttributes())->info, 0);
                location.Z = _ZN16PhysicAttributes9GetHeightERKN3irr4core8vector3dIfEEib(
                    vehicle->getPhysicAttributes(), location, 0, false);
                vehicle->SetRotation(reinterpret_cast<const irr::core::quaternion&>(best->rotation));
                vehicle->SetPosition(location);
                vehicle->showHighlight(1);
                player->setLastUsedVehicle(reinterpret_cast<Vehicle*>(vehicle));
                _ZN7Vehicle4rentEb(vehicle, true);
                vehicle->OnSpawn();
                vehicle->Stop();
                player->subCash(price);
                {
                    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
                    MenuWidget* widget;
                    if (table.count <= 16)
                        widget = 0;
                    else
                        widget = static_cast<MenuWidget*>(table.widgets[16]);
                    widget->UpdateLocalization();
                }
                SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
                sound->unknown316fc(147, false, 0, true);
#else
                sound->unknown140 = true;
                sound->playEx(147, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
#endif
                MenuManager::getInstance()->popTo(mapName, false, true);
            }
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
        selectedVehicle = -1;
    }
}
#endif

#if defined(__APPLE__)
#if defined(__APPLE__)
#include "../combat/Weapon.h"
#else
class Weapon;
#endif
// iPad-only out-of-line helpers, unnamed: a PlayerTest armor setter (0x609b8,
// context -1 = current) and three Weapon flag setters (0x803a8, 0x803c8, 0x803e8).
#endif

void Menus::ServiceWeaponShop::Update()
{
#if defined(__APPLE__)
    MenuState::Update();
    if (selectedWeapon >= 0) {
        MenuManager* manager = MenuManager::getInstance();
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            PlayerTest* player = PlayerTest::GetPlayer();
            const WeaponShopEntry& entry = _ZN11MenuManager16s_WeaponShopDataE[GetEntryIndex(selectedWeapon)];
            int price = static_cast<int>(entry.price * scale);
            if (player->isRichAsCroesus() || price <= player->cash) {
                int code = entry.code;
                int value = code >> 16;
                switch (code & 0xffff) {
                case 75:
                    // Switch: retail places the value-2 (health) block first.
                    switch (value) {
                    case 2:
                        player->health = player->getMaxHealth();
                        break;
                    case 1:
                        player->setArmor(200, PlayerTest::AnyContext);
                        break;
                    }
                    break;
                case 165: {
                    Application* application = Application::GetInstance();
                    int weapon = application->GetWeaponManager()->unlockWeapon(value);
                    application->GetWeaponManager()->getWeaponInList(weapon, PlayerTest::AnyContext)->clearSkin();
                    application->GetWeaponManager()->getWeaponInList(value, PlayerTest::AnyContext)->clearSkin();
                    application->GetHudManager()->switchWeapon(weapon);
                    break;
                }
                case 199: {
                    Application* application = Application::GetInstance();
                    int weapon = application->GetWeaponManager()->unlockWeapon(value);
                    application->GetWeaponManager()->getWeaponInList(weapon, PlayerTest::AnyContext)->setSilverSkin();
                    application->GetWeaponManager()->getWeaponInList(value, PlayerTest::AnyContext)->setSilverSkin();
                    application->GetHudManager()->switchWeapon(weapon);
                    break;
                }
                case 198: {
                    Application* application = Application::GetInstance();
                    int weapon = application->GetWeaponManager()->unlockWeapon(value);
                    application->GetWeaponManager()->getWeaponInList(weapon, PlayerTest::AnyContext)->setGoldSkin();
                    application->GetWeaponManager()->getWeaponInList(value, PlayerTest::AnyContext)->setGoldSkin();
                    application->GetHudManager()->switchWeapon(weapon);
                    break;
                }
                }
                player->subCash(price);
                {
                    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
                    MenuWidget* widget;
                    if (table.count <= 16)
                        widget = 0;
                    else
                        widget = static_cast<MenuWidget*>(table.widgets[16]);
                    widget->UpdateLocalization();
                }
                SoundManager::getInstance()->unknown316fc(143, false, 0, true);
                Refresh();
            }
        } else {
            SoundManager::getInstance()->unknown316fc(219, false, 0, true);
        }
        selectedWeapon = -1;
    }
#else
    MenuState::Update();
    if (selectedWeapon >= 0) {
        MenuManager* manager = MenuManager::getInstance();
        Confirm* confirmation = static_cast<Confirm*>(manager->getState(confirmMenuName));
        if (confirmation->Confirmed()) {
            PlayerTest* player = PlayerTest::GetPlayer();
            int price = static_cast<int>(MenuManager::s_WeaponShopData[selectedWeapon].price * scale);
            if (player->isRichAsCroesus() || price <= player->cash) {
                int code = MenuManager::s_WeaponShopData[selectedWeapon].code;
                int value = code >> 16;
                switch (code & 0xffff) {
                case 73:
                    if (value == 1)
                        player->setContextArmor(200);
                    else if (value == 2)
                        player->health = player->getMaxHealth();
                    break;
                case 163: {
                    Application* application = Application::GetInstance();
                    int weapon = application->GetWeaponManager()->unlockWeapon(value);
                    application->GetHudManager()->switchWeapon(weapon);
                    break;
                }
                }
                player->subCash(price);
                {
                    const MenuWidgetTable& table = *reinterpret_cast<const MenuWidgetTable*>(manager);
                    MenuWidget* widget;
                    if (table.count <= 16)
                        widget = 0;
                    else
                        widget = static_cast<MenuWidget*>(table.widgets[16]);
                    widget->UpdateLocalization();
                }
                SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
                sound->unknown316fc(143, false, 0, true);
#else
                sound->unknown140 = true;
                sound->playEx(143, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
#endif
                Refresh();
            }
        } else {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(219, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        }
        selectedWeapon = -1;
    }
#endif
}

extern "C" {
void nativeOpenBrowser(const char*);
}
namespace Widgets { class MainMenu : public MenuWidget { public: int GetPressedButton() const; }; }
static const char mainMenuPromotionUrl[] =
    "http://ingameads.gameloft.com/redir/?from=GAHP&op=TBFV&lg=EN&ver=2.1";

#if defined(__APPLE__)
// iPad (0xca328): starting a game raises the GS3DStuff.cpp flag 0x4ee238, the
// fourth button switches the application's own state machine and the banner
// opens the Twitter page.
// StateMachine::pushState<Unknown4b89a4> (0xcd188), instantiated in StateMachine.cpp.
extern "C" void* _ZN12StateMachine9pushStateI13Unknown4b89a4EEPT_v(StateMachine*) __attribute__((weak));
struct MainMenuApplicationView { unsigned char beforeStateMachine[0x40]; StateMachine* stateMachine; };
bool Menus::MainMenu::Notify(const MenuWidget* widget, int event)
{
    MenuManager* manager = MenuManager::getInstance();
    const Widgets::MainMenu* menu = static_cast<const Widgets::MainMenu*>(manager->getWidgetByIndex(0));
    if (widget == menu) {
        switch (event) {
        case 1:
            switch (menu->GetPressedButton()) {
            case 0:
                SoundManager::getInstance()->unknown316fc(214, false, 0, true);
                unknown104 = true;
                unknown4ee238 = true;
                break;
            case 1:
                if (FileStream::Exist(SaveGame::GetDefaultFilename())) {
                    unknown105 = true;
                    static_cast<Menus::Dialog*>(manager->getState(confirmMenuName))->SetMessage(0x1021);
                    manager->push(confirmMenuName, false);
                } else {
                    SoundManager::getInstance()->unknown316fc(214, false, 0, true);
                    unknown4ee238 = true;
                }
                return true;
            case 2:
                manager->push(optionVolumesName, false);
                break;
            case 3:
                _ZN12StateMachine9pushStateI13Unknown4b89a4EEPT_v(reinterpret_cast<const MainMenuApplicationView*>(Application::GetInstance())->stateMachine);
                break;
            }
            return true;
        case 3:
            manager->push(infoAchievementsName, false);
            break;
        case 2:
            SoundManager::getInstance()->unknown316fc(214, false, 0, true);
            _ZN11MenuManager10clearFocusEv(manager);
            launchTwitter();
            break;
        }
    }
    return false;
}
#else
bool Menus::MainMenu::Notify(const MenuWidget* widget, int event)
{
    if (MenuState::Notify(widget, event))
        return true;

    MenuManager* manager = MenuManager::getInstance();
    const Widgets::MainMenu* menu = static_cast<const Widgets::MainMenu*>(manager->getWidgetByIndex(0));
    if (widget != menu)
        return false;

    switch (event) {
    case 1:
        switch (menu->GetPressedButton()) {
        case 0: {
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(214, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            unknown104 = true;
            _ZN12StateMachine11switchStateI9GSLoadingEEPT_v(_ZN12StateMachine11getInstanceEv());
            break;
        }
        case 1:
            if (FileStream::Exist(SaveGame::GetDefaultFilename())) {
                unknown105 = true;
                static_cast<Menus::Dialog*>(manager->getState(confirmMenuName))->SetMessage(0x1023);
                manager->push(confirmMenuName, false);
            } else {
                SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
                sound->unknown316fc(214, false, 0, true);
#else
                sound->unknown140 = true;
                sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
#endif
                _ZN12StateMachine11switchStateI9GSLoadingEEPT_v(_ZN12StateMachine11getInstanceEv());
            }
            break;
        case 2:
            manager->push(optionVolumesName, false);
            break;
        case 3: {
            unknown106 = true;
            static_cast<Menus::Dialog*>(manager->getState(confirmMenuName))->SetMessage(0x101e);
            manager->push(confirmMenuName, false);
            SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
            sound->unknown316fc(214, false, 0, true);
#else
            sound->unknown140 = true;
            sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            break;
        }
        }
        return true;
    case 2: {
        SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
        sound->unknown316fc(214, false, 0, true);
#else
        sound->unknown140 = true;
        sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        break;
    }
    case 3:
        manager->push(infoAchievementsName, false);
        break;
    case 4: {
        SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
        sound->unknown316fc(214, false, 0, true);
#else
        sound->unknown140 = true;
        sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        _ZN11MenuManager10clearFocusEv(manager);
        nativeOpenBrowser(mainMenuPromotionUrl);
        break;
    }
    }
    return false;
}
#endif


extern "C" char* strcat(char* destination, const char* source);
#include "../rendering/RetailSwfString.h"
#if defined(__APPLE__)
namespace gameswf {
class weak_proxy;
// iPad: weak_ptr<character>::check_proxy is a weak out-of-line copy here (0xcd150).
template <class T>
class weak_ptr {
public:
    inline void check_proxy() const __attribute__((noinline));

    mutable smart_ptr<weak_proxy> m_proxy;
    mutable T* m_ptr;
};

template <class T>
inline void weak_ptr<T>::check_proxy() const
{
    if (m_ptr) {
        if (!reinterpret_cast<const bool*>(m_proxy.get())[4]) {
            m_proxy.set_ref(0);
            m_ptr = 0;
        }
    }
}
}
namespace {
struct PathCharacter {
    unsigned char unknown0[0x70];
    gameswf::weak_ptr<gameswf::character> parentProxy;
    gameswf::tu_string name;
};
}
#else
extern "C" void _ZNK7gameswf8weak_ptrINS_9characterEE11check_proxyEv(const void*)
    __attribute__((long_call));
namespace {
struct PathCharacter {
    unsigned char unknown0[0x80];
    void* parentProxy;
    gameswf::character* parent;
    gameswf::tu_string name;
};
}
#endif
inline PathCharacter* pathCharacter(gameswf::character* ch)
{
    return reinterpret_cast<PathCharacter*>(ch);
}
extern "C" const char* _ZN8RenderFX5Event16GetCharacterPathEv(RenderFX::Event* event)
{
    if (!event->characterPath[0]) {
        gameswf::character* ch = event->character;
        const char* names[32];
        int count = 0;
        while (ch) {
            if (pathCharacter(ch)->name.c_str()[0])
                names[count++] = pathCharacter(ch)->name.c_str();
#if defined(__APPLE__)
            pathCharacter(ch)->parentProxy.check_proxy();
            ch = pathCharacter(ch)->parentProxy.m_ptr;
#else
            _ZNK7gameswf8weak_ptrINS_9characterEE11check_proxyEv(&pathCharacter(ch)->parentProxy);
            ch = pathCharacter(ch)->parent;
#endif
        }
        char* path = event->characterPath;
        strcpy(path, "");
        while (count > 0) {
            strcat(path, names[--count]);
            if (count > 0)
                strcat(path, ".");
        }
    }
    return event->characterPath;
}
