#ifndef WCH_HUD_MENU_MANAGER_H
#define WCH_HUD_MENU_MANAGER_H

// Observed prefix of the object returned by getMenuFX; its actual type is unknown.
struct MenuFXPrefix {
    unsigned char unknown0[228];
    int depth;
};

// Partial member layout and shop-record stride. Do not instantiate or use sizeof.
// Word-valued flag/map accessors retain provisional return types.
struct MenuCheatZone {
    float left;
    float top;
    float right;
    float bottom;
};

class MenuWidget;
class StateMachine;
namespace gameswf { class character; }
#if defined(__APPLE__)
namespace irr { namespace core {
template<class T> class rect;
template<class T> class vector3d;
} }
#endif

// The menus walk every widget slot; the iPad has one more widget.
#if defined(__APPLE__)
#define MENU_WIDGET_SLOTS 33
#else
#define MENU_WIDGET_SLOTS 32
#endif

// A text id that differs between the string tables: the iPad's table has
// fewer entries before some texts.
#if defined(__APPLE__)
#define PLATFORM_TEXT_ID(android, ipad) (ipad)
#else
#define PLATFORM_TEXT_ID(android, ipad) (android)
#endif

class MenuManager {
public:
    void updateLocalization();
    void update(StateMachine* machine);
    MenuManager();
    virtual ~MenuManager();
    static MenuManager* getInstance();
    MenuWidget* getWidgetByIndex(int index) const
    {
        return index < widgets.size ? widgets.elements[index] : 0;
    }
    enum eText { SkipButtonText = 3, MissionTimerText = 15, StayWithinText = 16, TextForceWidth = 0x7fffffff };
    void setText(eText slot, int textId, int* arguments);
    void setText(eText slot, const char* text, int* arguments);
    const char* getText(eText slot) const;
    static MenuCheatZone s_cheatActivationZones[2];
    int getDepth() const;
    bool isCurrentState(const char*) const;
    void showTexts();
#if defined(__APPLE__)
    static void freeTexture(const char* name);
#endif
    void hideTexts();
    void popAll(bool);
    void* getState(const char*) const;
    void push(const char*, bool);
    void resetWidgetVisibility();
    void MenuPause();
    void MenuResume();
    void popTo(const char* name, bool first, bool second);
    void setup(bool asian);
    bool enableAsianFont(bool enabled);
    void preloadGlyphs(bool force);
    void setTutorialIds(int, int);
    void setRepairCost(int);
    int getRepairCost() const;
    bool areCheatsUnlocked() const;
    bool isCheatsUnlockAllowed() const;
    bool isClearingFocus() const;
    MenuFXPrefix* getMenuFX();
    int isInGameMenu() const;
    unsigned int consumedCursors() const;
    void draw(const class StateMachine*);
    void initMap();
#if defined(__APPLE__)
    void updateMap(int elapsed); // iPad: 0x920c8, takes the map's input delay
    // Unnamed iPad map helpers: the world position under a map view point and
    // the two button areas a tap on the map must avoid.
    irr::core::vector3d<float> unknown91630(int x, int y) const; // 0x91630
    irr::core::rect<int> unknown8f27c() const; // 0x8f27c
    irr::core::rect<int> unknown8f308() const; // 0x8f308
    void unknown8ee7c(); // 0x8ee7c: creates the destination marker (+0x1e8)
#endif
    void updateMap();
    void updateMarkers();
    void consumeCursor();
    int getCharAutoLineFeed();
    void enableAnims(bool);
    bool areAnimsEnabled() const;
    int getMapMode() const;
    void cleanupMap();
    struct WeaponShopData {
        int price;
        union { int code; unsigned short category; };
#if defined(__APPLE__)
        // The iPad's shop record is 24 bytes (getKeepWeaponsWhenBustedCost stride).
        unsigned char unknown8[16];
#else
        unsigned char unknown8[12];
#endif
    };
#if defined(__APPLE__)
    static const int s_WeaponShopDataCount; // const: retail hoists the load out of loops with calls
#else
    static int s_WeaponShopDataCount;
#endif
    static WeaponShopData s_WeaponShopData[];
private:
#if defined(__APPLE__)
    // The iPad keeps the menu FX pointer first (+0x4; constructor and getDepth).
    MenuFXPrefix* menuFX;
#endif
    int unknown4;
    int unknown8;
    int unknown12;
    int unknown16;
    int unknown20;
    int unknown24;
    unsigned char unknown28[12];
    float unknown40;
    int unknown44;
    int unknown48;
    int unknown52;
    int unknown56;
    int mapMode;
#if defined(__APPLE__)
    // iPad-only words +0x44..+0x4c (the constructor zeroes +0x48 and +0x4c).
    int ipadUnknown44;
    int ipadUnknown48;
    int ipadUnknown4c;
#endif
    float unknown64;
    int inGameMenu;
    int tutorialId;
    int tutorialTextId;
    int repairCost;
    struct OwnedBuffer {
        void* data;
        int unknown4;
        int unknown8;
        bool ownsData;
        bool unknown13;
        OwnedBuffer();
#if defined(__APPLE__)
        // irr::core::array's destructor, called out of line (0x90f58). The
        // dead sum only weighs the body, so -Os keeps the call as retail did.
        ~OwnedBuffer()
        {
            int weight = unknown4;
            weight += unknown8;
            weight += unknown4;
            weight += unknown8;
            weight += unknown4;
            weight += unknown8;
            if (ownsData)
                ::operator delete(data);
        }
#else
        ~OwnedBuffer();
#endif
    };
    OwnedBuffer buffer;
    int unknown100;
    struct Entry {
        float unknown0;
        float unknown4;
        float unknown8;
        int unknown12;
        Entry();
    };
    Entry entries[4];
    int unknown168[4];
    int unknown184;
#if defined(__APPLE__)
    // menuFX is the first member on the iPad.
#else
    MenuFXPrefix* menuFX;
#endif
    int unknown192;
    bool widgetVisibility;
    bool clearingFocus;
    unsigned char unknown198[2];
    int textIds[17];
    const char* texts[17];
    int unknown336[17];
    int charAutoLineFeed;
    bool asianFont;
    bool animsEnabled;
    bool cheatsUnlocked;
    bool cheatsUnlockAllowed;
    unsigned int consumedCursorCount;
    int unknown416;
#if defined(__APPLE__)
    // iPad-only "texts1.txt%d" characters +0x1b0..+0x1d8 (setup); the constructor leaves them alone.
    gameswf::character* textCharacters[10];
#endif
    struct WidgetStorage {
        MenuWidget** elements;
        int size;
        int capacity;
        WidgetStorage();
        ~WidgetStorage();
    };
    WidgetStorage widgets;
    bool unknown432;
#if defined(__APPLE__)
    // iPad-only word +0x1e8, zeroed after the constructor's memsets.
    int ipadUnknown1e8;
#endif
};

#endif
