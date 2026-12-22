# ----------------------------------------------------------------------------
# Doomy module configuration
# ----------------------------------------------------------------------------

include_guard(GLOBAL)

function(doomy_add_module MODULE_NAME)

    # ------------------------------------------------------------------------
    # Arguments
    # ------------------------------------------------------------------------

    set(options)
    set(one_value_args)
    set(multi_value_args
            SOURCES
            HEADERS
            PUBLIC_DEPENDENCIES
            PRIVATE_DEPENDENCIES
            PUBLIC_DEFINITIONS
            PRIVATE_DEFINITIONS
            PUBLIC_COMPILE_OPTIONS
            PRIVATE_COMPILE_OPTIONS
    )

    cmake_parse_arguments(
            ARG
            "${options}"
            "${one_value_args}"
            "${multi_value_args}"
            ${ARGN}
    )

    # ------------------------------------------------------------------------
    # Validation
    # ------------------------------------------------------------------------

    if(NOT MODULE_NAME)
        message(FATAL_ERROR "doomy_add_module: Missing module name.")
    endif()

    if(NOT ARG_SOURCES AND NOT ARG_HEADERS)
        message(FATAL_ERROR
                "doomy_add_module(${MODULE_NAME}): No sources or headers provided."
        )
    endif()

    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR
                "doomy_add_module(${MODULE_NAME}): "
                "Unknown arguments: ${ARG_UNPARSED_ARGUMENTS}"
        )
    endif()

    # ------------------------------------------------------------------------
    # Target
    # ------------------------------------------------------------------------

    set(TARGET_NAME "Doomy${MODULE_NAME}")
    set(ALIAS_NAME "Doomy::${MODULE_NAME}")

    if(TARGET ${TARGET_NAME})
        message(FATAL_ERROR
                "doomy_add_module: Target '${TARGET_NAME}' already exists."
        )
    endif()

    add_library(${TARGET_NAME} STATIC)
    add_library(${ALIAS_NAME} ALIAS ${TARGET_NAME})

    # ------------------------------------------------------------------------
    # Sources and headers
    # ------------------------------------------------------------------------

    target_sources(${TARGET_NAME}
        PRIVATE
            ${ARG_SOURCES}
    )

    if(ARG_HEADERS)
        target_sources(${TARGET_NAME}
            PUBLIC
                FILE_SET HEADERS
                BASE_DIRS include
                FILES ${ARG_HEADERS}
        )
    endif()

    # ------------------------------------------------------------------------
    # Include directories
    # ------------------------------------------------------------------------

    target_include_directories(${TARGET_NAME}
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )

    # ------------------------------------------------------------------------
    # C++ standard
    # ------------------------------------------------------------------------

    target_compile_features(${TARGET_NAME}
        PUBLIC
            cxx_std_23
    )

    set_target_properties(${TARGET_NAME} PROPERTIES
        CXX_EXTENSIONS OFF
    )

    # ------------------------------------------------------------------------
    # Compile definitions
    # ------------------------------------------------------------------------

    target_compile_definitions(${TARGET_NAME}
        PUBLIC
            "$<$<CONFIG:Debug>:DOOMY_DEBUG>"
        PUBLIC
            ${ARG_PUBLIC_DEFINITIONS}
        PRIVATE
            ${ARG_PRIVATE_DEFINITIONS}
    )

    # ------------------------------------------------------------------------
    # Dependencies
    # -----------------------------------------------------------------------

    if(ARG_PUBLIC_DEPENDENCIES)
        target_link_libraries(${TARGET_NAME}
            PUBLIC
                ${ARG_PUBLIC_DEPENDENCIES}
        )
    endif()

    if(ARG_PRIVATE_DEPENDENCIES)
        target_link_libraries(${TARGET_NAME}
            PRIVATE
                ${ARG_PRIVATE_DEPENDENCIES}
        )
    endif()

    # ------------------------------------------------------------------------
    # Compile options
    # ------------------------------------------------------------------------
    target_compile_options(${TARGET_NAME}
        PRIVATE
            "$<$<CXX_COMPILER_ID:MSVC>:/W4;/permissive->"
            "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic>"
            ${ARG_PRIVATE_COMPILE_OPTIONS}
    )

    if(ARG_PUBLIC_COMPILE_OPTIONS)
        target_compile_options(${TARGET_NAME}
            PUBLIC
                ${ARG_PUBLIC_COMPILE_OPTIONS}
        )
    endif()

    # ------------------------------------------------------------------------
    # Status
    # ------------------------------------------------------------------------
    message(STATUS "Doomy module: ${MODULE_NAME}")

endfunction()