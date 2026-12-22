#include "Doomy/Wad/WadDirectory.hpp"

#include <format>

#include "Doomy/Core/Error.hpp"
#include "Doomy/Core/Types.hpp"
#include "Doomy/Wad/Reader.hpp"
#include "Doomy/Wad/WadFile.hpp"
#include "WadError.hpp"

namespace Doomy::Wad {

static std::string NameToString(std::span<const char> raw) {
    size_t len = 0;
    while (len < raw.size() && raw[len] != '\0') ++len;
    return std::string(raw.data(), len);
}

Core::Result<Core::Scope<WadDirectory>> WadDirectory::Create(const WadFile& file) {
    std::vector<WadDirEntry> entries(file.GetNbLumps());

    for (uint32_t l = 0; l < file.GetNbLumps(); ++l) {
        const uint32_t offset = file.GetInfoTableOff() + l * 16u;

        auto filePosRet = ReadU32(file.GetData(), offset);
        if (!filePosRet) {
            return Core::Unexpected{filePosRet.error()};
        }

        auto sizeRet = ReadU32(file.GetData(), offset + 4);
        if (!sizeRet) {
            return Core::Unexpected{sizeRet.error()};
        }

        auto nameReturn = ReadArray8(file.GetData(), offset + 8);
        if (!nameReturn) {
            return Core::Unexpected{nameReturn.error()};
        }

        WadDirEntry entry{};
        entry.filePos = filePosRet.value();
        entry.size = sizeRet.value();
        entry.name = nameReturn.value();

        entries[l] = entry;
    }

    return Core::Scope<WadDirectory>(new WadDirectory(std::move(entries)));
}

std::string WadDirEntry::ToString() const {
    return std::format("WadDirEntry: {:<8} | Position: 0x{:08X} | Size: {:>5} Bytes", NameToString(name), filePos,
                       size);
}

WadDirectory::WadDirectory(std::vector<WadDirEntry> entries) : m_Entries(std::move(entries)) {}

Core::Result<const WadDirEntry> WadDirectory::Find(std::string_view name) const {
    for (auto it = m_Entries.rbegin(); it != m_Entries.rend(); it++) {
        if (NameToString(it->name) == name) {
            return *it;
        }
    }

    return Core::Unexpected{WadError(std::format("Entry '{}' not found", name))};
}

Core::Result<size_t> WadDirectory::GetIndex(std::string_view name) const {
    for (auto it = m_Entries.rbegin(); it != m_Entries.rend(); it++) {
        if (NameToString(it->name) == name) return it - m_Entries.rbegin();
    }

    return Core::Unexpected{WadError(std::format("Entry '{}' not found", name))};
}

}  // namespace Doomy::Wad