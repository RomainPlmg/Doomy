#pragma once

#pragma once

#include <cstdio>

#ifdef DOOMY_DEBUG

#define DOOMY_ASSERT(condition)                           \
    do {                                                  \
        if (!(condition)) {                               \
            std::fprintf(stderr,                          \
                         "[DOOMY ASSERTION FAILED]\n"     \
                         "Condition: %s\n"                \
                         "File: %s\n"                     \
                         "Line: %d\n",                    \
                         #condition, __FILE__, __LINE__); \
            std::abort();                                 \
        }                                                 \
    } while (false)

#define DOOMY_ASSERT_MSG(condition, message)                       \
    do {                                                           \
        if (!(condition)) {                                        \
            std::fprintf(stderr,                                   \
                         "[DOOMY ASSERTION FAILED]\n"              \
                         "Condition: %s\n"                         \
                         "Message: %s\n"                           \
                         "File: %s\n"                              \
                         "Line: %d\n",                             \
                         #condition, message, __FILE__, __LINE__); \
            std::abort();                                          \
        }                                                          \
    } while (false)

#else

#define DOOMY_ASSERT(condition) ((void)0)
#define DOOMY_ASSERT_MSG(condition, message) ((void)0)

#endif