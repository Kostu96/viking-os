#include "framebuffer.hpp"

#include "panic.hpp"

namespace {

struct FramebufferInfo {
    struct ChannelInfo {
        uint8_t mask_size;
        uint8_t mask_shift;
    };

    void* ptr = nullptr;
    uint32_t width{};
    uint32_t height{};
    uint32_t pitch{};
    ChannelInfo red{};
    ChannelInfo green{};
    ChannelInfo blue{};
};

constinit FramebufferInfo fb_info;

uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    const uint64_t max = (static_cast<uint64_t>(1) << mask_size) - 1;
    return static_cast<uint32_t>((value * max / 255) << mask_shift);
}

uint32_t fb_pixel(uint8_t red, uint8_t green, uint8_t blue) {
    return fb_channel(red, fb_info.red.mask_size, fb_info.red.mask_shift)
         | fb_channel(green, fb_info.green.mask_size, fb_info.green.mask_shift)
         | fb_channel(blue, fb_info.blue.mask_size, fb_info.blue.mask_shift);
}

} // namespace

namespace framebuffer {

void initialize(const limine_framebuffer& fb) {
    if (fb.memory_model != LIMINE_FRAMEBUFFER_RGB || fb.bpp != 32) {
        panic("framebuffer is not 32bpp RGB!");
    }

    fb_info.ptr = fb.address;

    fb_info.width = static_cast<uint32_t>(fb.width);
    fb_info.height = static_cast<uint32_t>(fb.height);
    fb_info.pitch = static_cast<uint32_t>(fb.pitch);

    fb_info.red.mask_size = fb.red_mask_size;
    fb_info.red.mask_shift = fb.red_mask_shift;
    fb_info.green.mask_size = fb.green_mask_size;
    fb_info.green.mask_shift = fb.green_mask_shift;
    fb_info.blue.mask_size = fb.blue_mask_size;
    fb_info.blue.mask_shift = fb.blue_mask_shift;
}

void putchar(char /*c*/) {
    // TODO(Kostu96): impl
}

void test_pattern() {
    volatile uint32_t *fb_ptr = static_cast<uint32_t*>(fb_info.ptr);
    for (uint32_t y = 0; y < fb_info.height; y++) {
        for (uint32_t x = 0; x < fb_info.width; x++) {
            const auto n_x = static_cast<uint8_t>(x * 255 / fb_info.width);
            const auto n_y = static_cast<uint8_t>(y * 255 / fb_info.height);
            fb_ptr[y * (fb_info.pitch / 4) + x] = fb_pixel(0, n_y, n_x);
        }
    }
}

} // namespace framebuffer
