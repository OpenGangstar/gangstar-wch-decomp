/*
 * The in-game controls state (iPad only, 0xd62b8-0xd642c).
 *
 * Neither the file name nor the class name is known: the state is named after
 * the menu page it shows, "IGControlsMenu". The Android build has no such
 * state and compiles nothing from this file.
 */
#if defined(__APPLE__)

#include "GSIGControlsMenu.h"
#include "../ai/StateMachine.h"
#include "../app/Application.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../input/TouchScreenBase.h"

class EventManager;
extern "C" {
// Widgets::ControlsButtons::s_okPressed (0x4eef50), set by the page's OK
// button. Retail reaches it directly here, so this unit defines it.
bool _ZN7Widgets15ControlsButtons11s_okPressedE = false;
void unknown28de0(EventManager* manager);
void _ZN11MenuManager3popEb(MenuManager* manager, bool silent);
void _ZN11MenuManager13topSetVisibleEb(MenuManager* manager, bool visible);
}

Unknown4b9fc4::Unknown4b9fc4() {}

void Unknown4b9fc4::draw(const StateMachine*) {}

void Unknown4b9fc4::draw2d(const StateMachine*) {}

void Unknown4b9fc4::onEvent(const IEvent*, const EventManager*) {}

Unknown4b9fc4::~Unknown4b9fc4() {}

void Unknown4b9fc4::update(StateMachine* machine)
{
    if (_ZN7Widgets15ControlsButtons11s_okPressedE) {
        _ZN7Widgets15ControlsButtons11s_okPressedE = false;
        _ZN11MenuManager3popEb(MenuManager::getInstance(), false);
        machine->popState();
        unknown28de0(Application::GetInstance()->GetEventManager());
    }
}

void Unknown4b9fc4::dtor(const StateMachine*)
{
    Application::GetInstance()->GetHudManager()->unknown4fed0(false);
}

void Unknown4b9fc4::ctor(const StateMachine*)
{
    Application::GetInstance()->GetHudManager()->unknown4fed0(true);
    MenuManager::getInstance()->push("IGControlsMenu", false);
    Application::GetInstance()->GetTouchScreen()->clear();
    _ZN11MenuManager13topSetVisibleEb(MenuManager::getInstance(), true);
}

#endif
