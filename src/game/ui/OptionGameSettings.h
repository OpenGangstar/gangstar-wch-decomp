#ifndef WCH_UI_OPTION_GAME_SETTINGS_H
#define WCH_UI_OPTION_GAME_SETTINGS_H
#include "InGameMenu.h"
namespace Menus {
class Options : public InGameMenu {
public:
    explicit Options(const char* name);
#if defined(__APPLE__)
    // iPad: stays out of line in the derived option destructors.
    virtual inline ~Options() __attribute__((used, noinline));
#else
    virtual inline ~Options() __attribute__((used));
#endif
    virtual void GotFocus();
    virtual bool Notify(const MenuWidget* widget, int event);
};

class OptionGameSettings : public Options {
public:
    struct stGameSetting {
        enum eOrientation { Orientation0, Orientation1, OrientationAuto, OrientationForce32Bit = 0x7fffffff };
    };
    static stGameSetting::eOrientation GetOrientation();
    static void SetOrientation(stGameSetting::eOrientation orientation);
    static void SetOrientation(int orientation);
    OptionGameSettings();
    void Refresh();
#if defined(__APPLE__)
    virtual inline ~OptionGameSettings(); // iPad: weak inline destructor
#else
    virtual ~OptionGameSettings();
#endif
    virtual void GotFocus();
    virtual void LostFocus();
    virtual bool Notify(const MenuWidget* widget, int event);

private:
#if defined(__APPLE__)
    // The iPad has one more game setting.
    int selections[9];
#else
    int selections[8];
#endif
    int chapterStartup[6];
};
}
#endif
