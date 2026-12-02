#include "stdio.h"

#include "framebuffer.hpp"

int putchar(int c) {
    framebuffer::putchar(static_cast<char>(c));
    return c;
}
