#include <cstdlib>

#include "Doomy/Core/Log.hpp"
#include "Doomy/Wad/WadFile.hpp"
#include "Doomy/Wad/WadDirectory.hpp"

using namespace Doomy;

int main(int argc, char** argv) {
    Core::Log::Init();
#ifdef DOOMY_DEBUG
    Core::Log::SetLevel(Core::Log::Level::Trace);
#endif

    if (argc < 2) {
        DOOMY_LOG_FATAL("Missing WAD file...");
        return EXIT_FAILURE;
    }

    DOOMY_LOG_INFO("Hello from Doomy!");

    auto wadRet = Wad::WadFile::Open(argv[1]);
    if (!wadRet) {
        DOOMY_LOG_FATAL("{}", wadRet.error().msg);
        return EXIT_FAILURE;
    }
    auto wad = std::move(wadRet.value());

    auto wadDirRet = Wad::WadDirectory::Create(*wad);
    if (!wadDirRet) {
        DOOMY_LOG_FATAL("{}", wadDirRet.error().msg);
        return EXIT_FAILURE;
    }
    auto wadDir = std::move(wadDirRet.value());

    for (auto& entry : wadDir->GetEntries()) {
        DOOMY_LOG_DEBUG("{}", entry.ToString());
    }

    return EXIT_SUCCESS;
}