doomy_add_module(Core
    SOURCES
        src/Log.cpp

    HEADERS
        include/Doomy/Core/Log.hpp
        include/Doomy/Core/Exception.hpp
        include/Doomy/Core/Error.hpp
        include/Doomy/Core/Types.hpp
        include/Doomy/Core/Assert.hpp

    PRIVATE_DEPENDENCIES
        spdlog::spdlog
)