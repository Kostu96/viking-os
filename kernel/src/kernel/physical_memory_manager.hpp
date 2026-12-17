#pragma once
#include "kernel/kstd/span.hpp"

#include <stdint.h>

namespace physical_memory_manager {

struct MemoryMapEntry {
    uint64_t base;
    uint64_t length;
};

void initialize(kstd::Span<const MemoryMapEntry> memmap_entries, uint64_t hhdm_offset);

} // namespace physical_memory_manager
