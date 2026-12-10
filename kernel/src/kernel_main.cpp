#include "arch/x86_64/halt.hpp"
#include "console.hpp"
#include "framebuffer.hpp"
#include "kstd/span.hpp"
#include "limine_requests.hpp"
#include "physical_memory_manager.hpp"

#include <stddef.h>

using InitFunction = void (*)();

extern "C" {
    extern InitFunction __init_array_start[];
    extern InitFunction __init_array_end[];
}

namespace {

void initialize_physical_memory_manager(kstd::Span<limine_memmap_entry*> memmap_entries) {
    const limine_memmap_entry* scratch_region = nullptr;
    size_t num_usable_regions = 0;
    console::write("Memory Map\n");
    console::write("  BASE:            |   LENGTH:          |   TYPE:\n");
    for (const auto* entry : memmap_entries) {
        console::put_u64_hex(entry->base);
        console::write(" | ");
        console::put_u64_hex(entry->length);
        console::write(" | ");
        switch (entry->type) {
            case LIMINE_MEMMAP_USABLE:
                console::write("USABLE");
                num_usable_regions++;
                if (scratch_region == nullptr) {
                    if (entry->length > memmap_entries.size() * sizeof(physical_memory_manager::MemoryMapEntry)) {
                        scratch_region = entry;
                    }
                }
            break;
            case LIMINE_MEMMAP_RESERVED:
                console::write("RESERVED");
            break;
            case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
                console::write("ACPI_RECLAIMABLE");
            break;
            case LIMINE_MEMMAP_ACPI_NVS:
                console::write("ACPI_NVS");
            break;
            case LIMINE_MEMMAP_BAD_MEMORY:
                console::write("BAD_MEMORY");
            break;
            case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
                console::write("BOOTLOADER_RECLAIMABLE");
            break;
            case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
                console::write("EXECUTABLE_AND_MODULES");
            break;
            case LIMINE_MEMMAP_FRAMEBUFFER:
                console::write("FRAMEBUFFER");
            break;
            case LIMINE_MEMMAP_RESERVED_MAPPED:
                console::write("RESERVED_MAPPED");
            break;
            default:
                console::write("Limine memmap entry unknown type!\n");
                arch::x86_64::halt();
        }
        console::write("\n");
    }
    if (scratch_region == nullptr) {
        console::write("Could not find suitable memory region for scratch!\n");
        arch::x86_64::halt();
    }

    const uint64_t hhdm_offset = limine::hhdm_request.response->offset;
    console::write("HHDM Offset: ");
    console::put_u64_hex(hhdm_offset);
    console::write("\n");

    const kstd::Span<physical_memory_manager::MemoryMapEntry> memory_regions(
        reinterpret_cast<physical_memory_manager::MemoryMapEntry*>(scratch_region->base + hhdm_offset),
        num_usable_regions);
    size_t index = 0;
    for (const auto* entry : memmap_entries) {
        if (entry->type == LIMINE_MEMMAP_USABLE) {
            memory_regions[index].base = entry->base;
            memory_regions[index].length = entry->length;
            index++;
        }
    }

    physical_memory_manager::initialize(memory_regions, hhdm_offset);
}

void run_global_constructors() noexcept {
    for (auto* init = __init_array_start; init != __init_array_end; ++init) {
        (*init)();
    }
}

}

extern "C" void kernel_main() {
    console::initialize();
    console::write("Hello VikingOS!\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED(limine::base_revision)) {
        console::write("Limine base revision not supported!\n");
        arch::x86_64::halt();
    }

    if (limine::hhdm_request.response == nullptr) {
        console::write("Limine HHDM request does not have a response!\n");
        arch::x86_64::halt();
    }

    if (limine::memmap_request.response == nullptr || limine::memmap_request.response->entry_count < 1) {
        console::write("Limine memmap request does not have a response!\n");
        arch::x86_64::halt();
    }

    initialize_physical_memory_manager(
        kstd::Span<limine_memmap_entry*>(
            limine::memmap_request.response->entries,
            limine::memmap_request.response->entry_count));

    run_global_constructors();

    if (limine::framebuffer_request.response == nullptr || limine::framebuffer_request.response->framebuffer_count < 1) {
        console::write("Limine framebuffer request does not have a response!\n");
        arch::x86_64::halt();
    }

    framebuffer::init(*limine::framebuffer_request.response->framebuffers[0]);
    framebuffer::test_pattern();

    arch::x86_64::halt();
}
