#include "arch/x86_64/halt.hpp"
#include "drivers/uart16550.hpp"
#include "framebuffer.hpp"
#include "kstd/span.hpp"
#include "limine_requests.hpp"
#include "physical_memory_manager.hpp"

#include "stdio.h"

#include <stddef.h>

using InitFunction = void (*)();

extern "C" {
    extern InitFunction __init_array_start[];
    extern InitFunction __init_array_end[];
}

namespace {

using UART = drivers::UART16550;

void initialize_physical_memory_manager(UART& com1, kstd::Span<limine_memmap_entry*> memmap_entries) {
    const limine_memmap_entry* scratch_region = nullptr;
    size_t num_usable_regions = 0;
    com1.write("Memory Map\n");
    com1.write("  BASE:            |   LENGTH:          |   TYPE:\n");
    for (auto entry : memmap_entries) {
        com1.put_u64_hex(entry->base);
        com1.write(" | ");
        com1.put_u64_hex(entry->length);
        com1.write(" | ");
        switch (entry->type) {
            case LIMINE_MEMMAP_USABLE:
                com1.write("USABLE");
                num_usable_regions++;
                if (scratch_region == nullptr) {
                    if (entry->length > memmap_entries.size() * sizeof(physical_memory_manager::MemoryMapEntry)) {
                        scratch_region = entry;
                    }
                }
            break;
            case LIMINE_MEMMAP_RESERVED:
                com1.write("RESERVED");
            break;
            case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
                com1.write("ACPI_RECLAIMABLE");
            break;
            case LIMINE_MEMMAP_ACPI_NVS:
                com1.write("ACPI_NVS");
            break;
            case LIMINE_MEMMAP_BAD_MEMORY:
                com1.write("BAD_MEMORY");
            break;
            case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
                com1.write("BOOTLOADER_RECLAIMABLE");
            break;
            case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
                com1.write("EXECUTABLE_AND_MODULES");
            break;
            case LIMINE_MEMMAP_FRAMEBUFFER:
                com1.write("FRAMEBUFFER");
            break;
            case LIMINE_MEMMAP_RESERVED_MAPPED:
                com1.write("RESERVED_MAPPED");
            break;
            default:
                com1.write("Limine memmap entry unknown type!\n");
                arch::x86_64::halt();
        }
        com1.write("\n");
    }
    if (scratch_region == nullptr) {
        com1.write("Could not find suitable memory region for scratch!\n");
        arch::x86_64::halt();
    }

    uint64_t hhdm_offset = limine::hhdm_request.response->offset;
    com1.write("HHDM Offset: ");
    com1.put_u64_hex(hhdm_offset);
    com1.write("\n");

    kstd::Span<physical_memory_manager::MemoryMapEntry> memory_regions(
        reinterpret_cast<physical_memory_manager::MemoryMapEntry*>(scratch_region->base + hhdm_offset),
        num_usable_regions);
    size_t index = 0;
    for (auto entry : memmap_entries) {
        if (entry->type == LIMINE_MEMMAP_USABLE) {
            memory_regions[index].base = entry->base;
            memory_regions[index].length = entry->length;
            index++;
        }
    }

    physical_memory_manager::initialize(memory_regions, hhdm_offset);
}

void run_global_constructors() noexcept {
    for (auto init = __init_array_start; init != __init_array_end; ++init) {
        (*init)();
    }
}

}

extern "C" void kernel_main() {
    auto com1 = UART::create(UART::Port::COM1);
    if (!com1.is_valid()) {
        arch::x86_64::halt();
    }
    com1.write("\x1b[2J\x1b[H"); // clear
    com1.write("Hello VikingOS!\n");

    if (LIMINE_BASE_REVISION_SUPPORTED(limine::base_revision) == false) {
        com1.write("Limine base revision not supported!\n");
        arch::x86_64::halt();
    }

    if (limine::hhdm_request.response == nullptr) {
        com1.write("Limine HHDM request does not have a response!\n");
        arch::x86_64::halt();
    }

    if (limine::memmap_request.response == nullptr || limine::memmap_request.response->entry_count < 1) {
        com1.write("Limine memmap request does not have a response!\n");
        arch::x86_64::halt();
    }

    initialize_physical_memory_manager(
        com1,
        kstd::Span<limine_memmap_entry*>(
            limine::memmap_request.response->entries,
            limine::memmap_request.response->entry_count));

    run_global_constructors();

    if (limine::framebuffer_request.response == nullptr || limine::framebuffer_request.response->framebuffer_count < 1) {
        com1.write("Limine framebuffer request does not have a response!\n");
        arch::x86_64::halt();
    }

    framebuffer::init(*limine::framebuffer_request.response->framebuffers[0]);
    framebuffer::test_pattern();

    arch::x86_64::halt();
}
