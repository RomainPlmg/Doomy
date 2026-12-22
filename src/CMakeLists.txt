add_subdirectory(Core)
add_subdirectory(Wad)

add_executable(Doomy Main.cpp)
target_link_libraries(Doomy PRIVATE Doomy::Core Doomy::Wad)