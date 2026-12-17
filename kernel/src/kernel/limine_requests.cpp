#include "kernel/limine_requests.hpp"

namespace limine {

namespace {

[[gnu::used, gnu::section(".limine_requests_start")]]
volatile uint64_t requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

[[gnu::used, gnu::section(".limine_requests_end")]]
volatile uint64_t requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

} // namespace

[[gnu::used, gnu::section(".limine_requests")]]
volatile uint64_t base_revision[] = LIMINE_BASE_REVISION(6);

[[gnu::used, gnu::section(".limine_requests")]]
volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests")]]
volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests")]]
volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests")]]
volatile struct limine_executable_cmdline_request executable_cmdline_request = {
    .id = LIMINE_EXECUTABLE_CMDLINE_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

} // namespace limine
