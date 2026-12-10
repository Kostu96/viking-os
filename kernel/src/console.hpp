#pragma once
#include <stdint.h>

namespace console {

void initialize();

void put_u64(uint64_t value);

void put_u64_hex(uint64_t value);

void write(const char* str);

}
