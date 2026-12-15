#include "arch/x86_64/gdt.hpp"
#include "arch/x86_64/idt.hpp"
#include "console.hpp"
#include "framebuffer.hpp"
#include "kstd/span.hpp"
#include "limine_requests.hpp"
#include "panic.hpp"
#include "physical_memory_manager.hpp"

#include <stddef.h>

using InitFunction = void (*)();

extern "C" {
    extern InitFunction __init_array_start[];
    extern InitFunction __init_array_end[];
}

namespace {

void initialize_physical_memory_manager(kstd::Span<limine_memmap_entry*> memmap_entries) {
    using console::Hex;
    
    const limine_memmap_entry* scratch_region = nullptr;
    size_t num_usable_regions = 0;
    console::println("Memory Map");
    console::println(" BASE:             | LENGTH:            | TYPE:");
    for (const auto* entry : memmap_entries) {
        const char* type_str = nullptr;
        switch (entry->type) {
            case LIMINE_MEMMAP_USABLE:
                type_str = "USABLE";
                num_usable_regions++;
                if (scratch_region == nullptr) {
                    if (entry->length > memmap_entries.size() * sizeof(physical_memory_manager::MemoryMapEntry)) {
                        scratch_region = entry;
                    }
                }
            break;
            case LIMINE_MEMMAP_RESERVED:
                type_str = "RESERVED";
            break;
            case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
                type_str = "ACPI_RECLAIMABLE";
            break;
            case LIMINE_MEMMAP_ACPI_NVS:
                type_str = "ACPI_NVS";
            break;
            case LIMINE_MEMMAP_BAD_MEMORY:
                type_str = "BAD_MEMORY";
            break;
            case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
                type_str = "BOOTLOADER_RECLAIMABLE";
            break;
            case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
                type_str = "EXECUTABLE_AND_MODULES";
            break;
            case LIMINE_MEMMAP_FRAMEBUFFER:
                type_str = "FRAMEBUFFER";
            break;
            case LIMINE_MEMMAP_RESERVED_MAPPED:
                type_str = "RESERVED_MAPPED";
            break;
            default:
                type_str = "Unknown";
        }
        console::println(Hex{entry->base}, " | ", Hex{entry->length}, " | ", type_str);
    }

    if (scratch_region == nullptr) {
        panic("Could not find suitable memory region for scratch!");
    }

    const uint64_t hhdm_offset = limine::hhdm_request.response->offset;
    console::println("HHDM Offset: ", Hex{hhdm_offset});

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
    // Redundant for kernel code: -Wglobal-constructors (with -Werror) rejects any global that
    // needs dynamic initialization, so .init_array stays empty. Kept for sanity.
    for (auto* init = __init_array_start; init != __init_array_end; ++init) {
        (*init)();
    }
}

} // namespace

extern "C" void kernel_main() {
    arch::x86_64::load_gdt();
    arch::x86_64::load_idt();

    run_global_constructors();

    console::initialize();
    console::println("Hello VikingOS!");

    asm volatile("ud2");

    if (!LIMINE_BASE_REVISION_SUPPORTED(limine::base_revision)) {
        panic("Limine base revision not supported!");
    }

    if (limine::hhdm_request.response == nullptr) {
        panic("Limine HHDM request does not have a response!");
    }

    if (limine::memmap_request.response == nullptr || limine::memmap_request.response->entry_count < 1) {
        panic("Limine memmap request does not have a response!");
    }

    initialize_physical_memory_manager(
        kstd::Span<limine_memmap_entry*>(
            limine::memmap_request.response->entries,
            limine::memmap_request.response->entry_count));

    if (limine::framebuffer_request.response == nullptr || limine::framebuffer_request.response->framebuffer_count < 1) {
        panic("Limine framebuffer request does not have a response!");
    }

    framebuffer::initialize(*limine::framebuffer_request.response->framebuffers[0]);
    framebuffer::test_pattern();

    panic("End of kernel_main!");
}
