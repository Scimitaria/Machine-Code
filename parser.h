#pragma once
#include "print.h"
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int current_size;
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
  u_int8_t* parse(char* fpath);
#else
  u_int32_t* parse(char* fpath);
#endif
