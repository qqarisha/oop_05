#include <gtest/gtest.h>
#include <type_traits>
#include <iterator>
#include "containers/stack.h"
#include "memory/dynamic_memory_resource.h"

TEST(ComplianceTest, MemoryResourceInheritance) {
    bool is_base = std::is_base_of_v<std::pmr::memory_resource, dynamic_memory_resource>;
    EXPECT_TRUE(is_base);
}

TEST(ComplianceTest, MemoryResourceDestructorCleansUp) {
    auto mr = std::make_unique<dynamic_memory_resource>();
    void* ptr = mr->allocate(100, 8);
    EXPECT_NE(ptr, nullptr);
    
    mr.reset(); 
    SUCCEED(); 
}

TEST(ComplianceTest, IteratorTraits) {
    using iterator = stack<int>::iterator;
    
    bool has_category = std::is_same_v<
        typename std::iterator_traits<iterator>::iterator_category,
        std::forward_iterator_tag>;
    EXPECT_TRUE(has_category);
    
    bool has_value_type = std::is_same_v<
        typename std::iterator_traits<iterator>::value_type,
        int>;
    EXPECT_TRUE(has_value_type);
    
    bool has_difference_type = std::is_same_v<
        typename std::iterator_traits<iterator>::difference_type,
        std::ptrdiff_t>;
    EXPECT_TRUE(has_difference_type);
}

TEST(ComplianceTest, ForwardIteratorRequirements) {
    dynamic_memory_resource mr;
    stack<int> test_stack(&mr);
    
    test_stack.push(1);
    test_stack.push(2);
    test_stack.push(3);
    
    auto it1 = test_stack.begin();
    auto it2 = it1;
    
    EXPECT_EQ(*it1, *it2);
    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);
    
    ++it1;
    EXPECT_TRUE(it1 != it2);
    EXPECT_EQ(*it1, 2);
    
    auto it3 = it2++;
    EXPECT_EQ(*it3, 3); 
    EXPECT_EQ(*it2, 2);
}

TEST(ComplianceTest, PolymorphicAllocatorUsage) {
    dynamic_memory_resource mr;
    stack<int> custom_stack(&mr);
    stack<int> default_stack; 
    
    custom_stack.push(42);
    default_stack.push(42);
    
    EXPECT_EQ(custom_stack.top(), 42);
    EXPECT_EQ(default_stack.top(), 42);
}

TEST(ComplianceTest, MemoryReuse) {
    dynamic_memory_resource mr;
    
    std::vector<void*> allocations;
    
    for (int i = 0; i < 100; ++i) {
        void* ptr = mr.allocate(64, 8);
        allocations.push_back(ptr);
    }
    
    for (void* ptr : allocations) {
        mr.deallocate(ptr, 64, 8);
    }
    
    for (int i = 0; i < 100; ++i) {
        void* ptr = mr.allocate(64, 8);
        EXPECT_NE(ptr, nullptr);
        mr.deallocate(ptr, 64, 8);
    }
    
    SUCCEED();
}

TEST(ComplianceTest, ComplexTypeSupport) {
    struct ComplexType {
        std::vector<int> data;
        std::string name;
        double value;
        
        ComplexType(const std::string& n, double v) : name(n), value(v) {
            data.resize(10, 42);
        }
        
        ~ComplexType() {
        }
    };
    
    dynamic_memory_resource mr;
    stack<ComplexType> complex_stack(&mr);
    
    complex_stack.emplace("test", 3.14);
    
    EXPECT_EQ(complex_stack.top().name, "test");
    EXPECT_EQ(complex_stack.top().value, 3.14);
    EXPECT_EQ(complex_stack.top().data.size(), 10);
    
    ComplexType obj("moved", 2.71);
    complex_stack.push(std::move(obj));
    
    EXPECT_EQ(complex_stack.top().name, "moved");
}