#include "Doomy/Wad/WadFile.hpp"

#include <cstdint>
#include <format>
#include <fstream>

#include "Doomy/Core/Error.hpp"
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

    std::vector<uint8_t> data(fileSize);

    // Copy data of the file into an array of bytes
    if (!file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()))) {
        return Core::Unexpected{WadError(std::format("{}: Unable to read file", path.string()))};
    }

    // Check the type of the file (must be IWAD or PWAD)
    std::string_view type(reinterpret_cast<const char*>(data.data()), 4);
    if (type != "IWAD" && type != "PWAD") {
        return Core::Unexpected{WadError(std::format("{}: Unknown WAD type {}", path.string(), type))};
    }

    auto nbLumpsRet = ReadU32(data, 4);
    if (!nbLumpsRet) {
        return Core::Unexpected{nbLumpsRet.error()};
    }

    auto infoTableOffRet = ReadU32(data, 8);
    if (!infoTableOffRet) {
        return Core::Unexpected{infoTableOffRet.error()};
    }

    const uint64_t tableEnd = static_cast<uint64_t>(*infoTableOffRet) + static_cast<uint64_t>(*nbLumpsRet) * 16u;

    if (tableEnd > static_cast<uint64_t>(fileSize)) {
        return Core::Unexpected{WadError(std::format("{}: Corrupted directory", path.string()))};
    }

    return Core::Scope<WadFile>(new WadFile(std::move(data), *nbLumpsRet, *infoTableOffRet));
}

std::span<const uint8_t> WadFile::ReadLump(const WadDirEntry& entry) const {
    return std::span(m_Data).subspan(entry.filePos, entry.size);
}

WadFile::WadFile(std::vector<uint8_t> data, uint32_t nbLumps, uint32_t infoTableOff)
    : m_Data(std::move(data)), m_NbLumps(nbLumps), m_InfoTableOff(infoTableOff) {}

}  // namespace Doomy::Wad