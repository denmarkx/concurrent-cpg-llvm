#pragma once

#include <llvm/Support/FormatVariadic.h>

// #define WANT_DEBUG

#define RED "\x1b[38;2;255;138;138m"
#define GREEN "\x1b[38;2;178;242;187m"
#define YELLOW "\x1b[38;2;255;243;191m"
#define BLUE "\x1b[38;2;131;211;255m"
#define RESET "\x1b[0m\n"

#define LOG(fmt, ...) \
    (llvm::errs() << llvm::formatv("[{}:{}] " fmt, __FILE_NAME__, __LINE__ __VA_OPT__(,) ##__VA_ARGS__))

#define INFO(fmt, ...) LOG(BLUE fmt RESET __VA_OPT__(,) __VA_ARGS__)

#ifdef WANT_DEBUG
    #define DEBUG(fmt, ...) LOG(GREEN fmt RESET __VA_OPT__(,) __VA_ARGS__)
#else
    #define DEBUG(fmt, ...) ((void)0)
#endif

#define WARN(fmt, ...) LOG(YELLOW fmt RESET __VA_OPT__(,) __VA_ARGS__)
#define ERROR(fmt, ...) LOG(RED fmt RESET __VA_OPT__(,) __VA_ARGS__)
