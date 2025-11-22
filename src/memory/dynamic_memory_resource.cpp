#include "memory/dynamic_memory_resource.h"
#include <memory>
#include <algorithm>

void* dynamic_memory_resource::do_allocate(std::size_t bytes, std::size_t alignment) {
    void* ptr = ::operator new(bytes, std::align_val_t(alignment));
    allocated_blocks.push_back({ptr, bytes, alignment});
    return ptr;
}

void dynamic_memory_resource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
    auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
        [p](const block_info& info) { return info.ptr == p; });
    
    if (it != allocated_blocks.end()) {
        ::operator delete(p, it->size, std::align_val_t(it->alignment));
        allocated_blocks.erase(it);
    }
}

bool dynamic_memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

dynamic_memory_resource::~dynamic_memory_resource() {
    for (const auto& block : allocated_blocks) {
        ::operator delete(block.ptr, block.size, std::align_val_t(block.alignment));
    }
    allocated_blocks.clear();
}