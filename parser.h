#pragma once
#include "print.h"
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern int current_size;
//Could split this into two files
//x86_64_parser and arm64_parser, use macros in runner to decide which to import
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
  uint8_t* parse(char* fpath);
#else
  uint32_t* parse(char* fpath);
#endif
