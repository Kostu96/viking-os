#include "stdio.h"

#include "framebuffer.hpp"

#ifdef __cplusplus
extern "C" {
#endif

int putchar(int c) {
    framebuffer_putchar(static_cast<char>(c));
    return c;
}

#ifdef __cplusplus
}
#endif
