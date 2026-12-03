#pragma once
#include <stdio.h>
#include <inttypes.h>

void print_hex(uint32_t code);
void print_binary(uint32_t code, int header);
char peek(FILE *input);
void skipLine(FILE* input);
