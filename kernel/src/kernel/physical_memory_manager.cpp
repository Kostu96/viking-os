#include "kernel/physical_memory_manager.hpp"

namespace physical_memory_manager {

namespace {
    
//constexpr uint64_t PAGE_SIZE = 4096;

struct MemoryRegion {
    uint64_t base;
    uint64_t length;
    uint64_t page_count;
    uint8_t* bitmap;
};

} // namespace

void initialize(kstd::Span<const MemoryMapEntry> /*memmap_entries*/, uint64_t /*hhdm_offset*/) {

}

} // namespace physical_memory_manager
