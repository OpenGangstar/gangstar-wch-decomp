#ifndef WCH_CORE_CUSTOM_FILE_SYSTEM_H
#define WCH_CORE_CUSTOM_FILE_SYSTEM_H

#include "FactoryFileSystem.h"

#if defined(__APPLE__)
// iPad 0xd6048, 0xd609c and 0xd6010: inline in the engine's headers, emitted by
// CCustomFileSystem.cpp. Defined here and not in FactoryFileSystem.h, where two
// more bodies change SceneNodeManager.cpp's code.
namespace irr { namespace io {
inline IFileSystem::~IFileSystem() {}
// The string starts with its text pointer (the class is incomplete here).
inline bool CFileSystem::existFile(const FilePath& name) const { return existFile(*reinterpret_cast<const char* const*>(&name)); }
} }
#endif

class CCustomFileSystem : public irr::io::CFileSystem {
public:
    CCustomFileSystem() {}
    virtual irr::io::FilePath getAbsolutePath(const irr::io::FilePath&) const;
#if defined(__APPLE__)
    virtual ~CCustomFileSystem() {}
#else
    virtual ~CCustomFileSystem() __attribute__((used)) {}
#endif
};

#endif
