/*
 * CCustomIrrFactory
 *
 * Original file: CCustomIrrFactory.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CCustomIrrFactory.cpp here, in the order they appear in the library.
 */

#include "CCustomIrrFactory.h"
#include "PlacementNew.h"
#include "FactoryProducts.h"
#include "CCustomFileSystem.h"

inline irr::io::IFileSystem* CCustomIrrFactor::createFileSystem()
{
    return new CCustomFileSystem;
}

inline irr::scene::ISceneManager* CCustomIrrFactor::createSceneManager(
    irr::video::IVideoDriver* driver, irr::io::IFileSystem* fileSystem,
    irr::gui::ICursorControl* cursor, irr::gui::IGUIEnvironment* environment)
{
    return reinterpret_cast<irr::scene::ISceneManager*>(
        new CCustomSceneManager(driver, fileSystem, cursor, 0, environment));
}

#include "IPadSdkStartupObject.h"

// The factory handed to the engine; constructed by the unit's static
// constructor _GLOBAL__I_customFactory and destroyed through __tcf_0.
CCustomIrrFactor customFactory;
