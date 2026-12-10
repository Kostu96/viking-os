#pragma once
#include <limine.h>

namespace framebuffer {

void initialize(const limine_framebuffer& fb);

void putchar(char c);

void test_pattern();

} // namespace framebuffer
