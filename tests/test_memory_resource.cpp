#include <gtest/gtest.h>
#include "memory/dynamic_memory_resource.h"
#include <memory>
#include <vector>

TEST(DynamicMemoryResourceTest, BasicAllocationDeallocation) {
    dynamic_memory_resource mr;
    
    void* ptr1 = mr.allocate(100, 8);
    EXPECT_NE(ptr1, nullptr);
    
    void* ptr2 = mr.allocate(50, 16);
    EXPECT_NE(ptr2, nullptr);
    
    EXPECT_NO_THROW(mr.deallocate(ptr1, 100, 8));
    EXPECT_NO_THROW(mr.deallocate(ptr2, 50, 16));
}

TEST(DynamicMemoryResourceTest, MemoryReuse) {
    dynamic_memory_resource mr;
    
    for (int i = 0; i < 10; ++i) {
        void* ptr = mr.allocate(32, 8);
        EXPECT_NE(ptr, nullptr);
        mr.deallocate(ptr, 32, 8);
    }
}

TEST(DynamicMemoryResourceTest, DifferentSizesAndAlignments) {
    dynamic_memory_resource mr;
    
    std::vector<void*> pointers;
    
    pointers.push_back(mr.allocate(1, 1));
    pointers.push_back(mr.allocate(16, 8));
    pointers.push_back(mr.allocate(1024, 64));
    pointers.push_back(mr.allocate(4096, 256));
    
    for (void* ptr : pointers) {
        EXPECT_NE(ptr, nullptr);
    }
    
    for (void* ptr : pointers) {
        mr.deallocate(ptr, 0, 0); 
    }
}

TEST(DynamicMemoryResourceTest, IsEqual) {
    dynamic_memory_resource mr1;
    dynamic_memory_resource mr2;
    
    EXPECT_TRUE(mr1.is_equal(mr1));
    EXPECT_FALSE(mr1.is_equal(mr2));
    EXPECT_FALSE(mr2.is_equal(mr1));
}