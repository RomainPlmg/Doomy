doomy_add_module(Wad
    SOURCES
        src/Reader.cpp
        src/WadFile.cpp
        src/WadDirectory.cpp

    HEADERS
        include/Doomy/Wad/Reader.hpp
        include/Doomy/Wad/WadFile.hpp
        include/Doomy/Wad/WadDirectory.hpp

    PRIVATE_DEPENDENCIES
        Doomy::Core
)