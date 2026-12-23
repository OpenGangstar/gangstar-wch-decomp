#ifndef WCH_UI_MAIN_MENU_H
#define WCH_UI_MAIN_MENU_H
#include "MenuState.h"
namespace Menus {
class MainMenu : public MenuState {
public:
    MainMenu();
    bool GameContinue() const;
#if defined(__APPLE__)
    virtual inline ~MainMenu(); // iPad: weak inline destructor
#else
    virtual ~MainMenu();
#endif
    virtual void GotFocus();
    virtual void LostFocus();
    virtual void Update();
    virtual bool Notify(const MenuWidget* widget, int event);
#if defined(__APPLE__)
    void SetPause(bool paused);  // not in the iPad vtable (0x4b8edc, 16 slots)
#else
    virtual void SetPause(bool paused);
#endif

protected:
    bool unknown104;
    bool unknown105;
    bool unknown106;
    bool paused;
};
}
#endif
