#include <gtest/gtest.h>
#include "containers/stack.h"
#include "memory/dynamic_memory_resource.h"
#include <string>
#include <type_traits>

TEST(StackTest, BasicOperations) {
    dynamic_memory_resource mr;
    stack<int> int_stack(&mr);
    
    EXPECT_TRUE(int_stack.empty());
    EXPECT_EQ(int_stack.size(), 0);
    
    int_stack.push(42);
    EXPECT_FALSE(int_stack.empty());
    EXPECT_EQ(int_stack.size(), 1);
    EXPECT_EQ(int_stack.top(), 42);
    
    int_stack.push(100);
    EXPECT_EQ(int_stack.size(), 2);
    EXPECT_EQ(int_stack.top(), 100);
    
    int_stack.pop();
    EXPECT_EQ(int_stack.size(), 1);
    EXPECT_EQ(int_stack.top(), 42);
    
    int_stack.pop();
    EXPECT_TRUE(int_stack.empty());
}

TEST(StackTest, MoveSemantics) {
    dynamic_memory_resource mr;
    stack<std::string> string_stack(&mr);
    
    std::string str = "Hello";
    string_stack.push(std::move(str));
    
    EXPECT_TRUE(str.empty()); 
    EXPECT_EQ(string_stack.top(), "Hello");
}

TEST(StackTest, Emplace) {
    dynamic_memory_resource mr;
    stack<std::pair<int, std::string>> pair_stack(&mr);
    
    pair_stack.emplace(42, "answer");
    EXPECT_EQ(pair_stack.top().first, 42);
    EXPECT_EQ(pair_stack.top().second, "answer");
}

TEST(StackTest, Iterator) {
    dynamic_memory_resource mr;
    stack<int> int_stack(&mr);
    
    for (int i = 1; i <= 5; ++i) {
        int_stack.push(i);
    }
    
    int expected = 5;
    for (auto it = int_stack.begin(); it != int_stack.end(); ++it) {
        EXPECT_EQ(*it, expected);
        --expected;
    }
    
    expected = 5;
    for (int value : int_stack) {
        EXPECT_EQ(value, expected);
        --expected;
    }
}

TEST(StackTest, ComplexType) {
    struct TestStruct {
        int id;
        std::string name;
        double value;
        
        TestStruct(int i, const std::string& n, double v) : id(i), name(n), value(v) {}
    };
    
    dynamic_memory_resource mr;
    stack<TestStruct> struct_stack(&mr);
    
    struct_stack.emplace(1, "first", 1.1);
    struct_stack.emplace(2, "second", 2.2);
    
    EXPECT_EQ(struct_stack.top().id, 2);
    EXPECT_EQ(struct_stack.top().name, "second");
    EXPECT_EQ(struct_stack.top().value, 2.2);
    
    struct_stack.pop();
    EXPECT_EQ(struct_stack.top().id, 1);
}