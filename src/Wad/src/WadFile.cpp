#include "Doomy/Wad/WadFile.hpp"

#include <format>
#include <fstream>

#include "Doomy/Wad/Reader.hpp"
#include "Doomy/Wad/WadDirectory.hpp"
#include "WadError.hpp"

namespace Doomy::Wad {

Core::Result<Core::Scope<WadFile>> WadFile::Open(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file) {
        return Core::Unexpected{WadError(std::format("{}: File not found", path.string()))};
    }

    // Recover the file size
    const std::streamoff fileSize = file.tellg();
    if (fileSize < 0) {
        return Core::Unexpected{WadError(std::format("{}: Unable to read file", path.string()))};
    }
    if (fileSize < 12) {
        return Core::Unexpected{WadError(std::format("{}: File is too small", path.string()))};
    }
    file.seekg(0);

    std::unique_ptr<WadFile> wad(new WadFile());
    wad->m_Data.resize(fileSize);

    // Copy data of the file into an array of bytes
    if (!file.read(reinterpret_cast<char*>(wad->m_Data.data()), static_cast<std::streamsize>(wad->m_Data.size()))) {
        return Core::Unexpected{WadError(std::format("{}: Unable to read file", path.string()))};
    }

    // Check the type of the file (must be IWAD or PWAD)
    std::string_view type(reinterpret_cast<const char*>(wad->m_Data.data()), 4);
    if (type != "IWAD" && type != "PWAD") {
        return Core::Unexpected{WadError(std::format("{}: Unknown WAD type {}", path.string(), type))};
    }

    wad->m_NbLumps = ReadU32(wad->m_Data, 4);
    wad->m_InfoTableOfs = ReadU32(wad->m_Data, 8);

    const uint64_t tableEnd = static_cast<uint64_t>(wad->m_InfoTableOfs) + static_cast<uint64_t>(wad->m_NbLumps) * 16u;

    if (tableEnd > static_cast<uint64_t>(fileSize)) {
        return Core::Unexpected{WadError(std::format("{}: Corrupted directory", path.string()))};
    }

    return wad;
}

std::span<const uint8_t> WadFile::ReadLump(const WadDirEntry& entry) const {
    return std::span(m_Data).subspan(entry.filePos, entry.size);
}

}  // namespace Doomy::Wad