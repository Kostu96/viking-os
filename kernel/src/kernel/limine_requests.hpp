#pragma once
#include <limine.h>

namespace limine {

extern volatile uint64_t base_revision[];

extern volatile struct limine_memmap_request memmap_request;

extern volatile struct limine_hhdm_request hhdm_request;

extern volatile struct limine_framebuffer_request framebuffer_request;

extern volatile struct limine_executable_cmdline_request executable_cmdline_request;

} // namespace limine
