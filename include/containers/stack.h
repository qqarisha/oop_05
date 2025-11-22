#pragma once
#include <memory_resource>
#include <iterator>
#include <utility> 

template<typename T>
class stack {
private:
    struct node {
        T data;
        node* next;
        
        template<typename... Args>
        node(node* n, Args&&... args) 
            : data(std::forward<Args>(args)...), next(n) {}
    };
    
    node* top_node = nullptr;
    std::size_t size_ = 0;
    std::pmr::polymorphic_allocator<node> allocator;
    
public:
    using value_type = T;
    
    explicit stack(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : allocator(mr) {}
    
    ~stack() {
        clear();
    }
    
    class iterator {
    private:
        node* current;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        explicit iterator(node* n = nullptr) : current(n) {}
        
        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }
        
        iterator& operator++() {
            current = current->next;
            return *this;
        }
        
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        bool operator==(const iterator& other) const { return current == other.current; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    
    iterator begin() { return iterator(top_node); }
    iterator end() { return iterator(nullptr); }
    
    void push(const T& value) {
        node* new_node = allocator.allocate(1);
        try {
            allocator.construct(new_node, top_node, value);
            top_node = new_node;
            ++size_;
        } catch (...) {
            allocator.deallocate(new_node, 1);
            throw;
        }
    }
    
    void push(T&& value) {
        node* new_node = allocator.allocate(1);
        try {
            allocator.construct(new_node, top_node, std::move(value));
            top_node = new_node;
            ++size_;
        } catch (...) {
            allocator.deallocate(new_node, 1);
            throw;
        }
    }
    
    template<typename... Args>
    void emplace(Args&&... args) {
        node* new_node = allocator.allocate(1);
        try {
            allocator.construct(new_node, top_node, std::forward<Args>(args)...);
            top_node = new_node;
            ++size_;
        } catch (...) {
            allocator.deallocate(new_node, 1);
            throw;
        }
    }
    
    void pop() {
        if (!top_node) return;
        
        node* old_top = top_node;
        top_node = top_node->next;
        allocator.destroy(old_top);
        allocator.deallocate(old_top, 1);
        --size_;
    }
    
    T& top() { return top_node->data; }
    const T& top() const { return top_node->data; }
    
    bool empty() const { return top_node == nullptr; }
    std::size_t size() const { return size_; }
    
    void clear() {
        while (!empty()) {
            pop();
        }
    }
    
    stack(const stack&) = delete;
    stack& operator=(const stack&) = delete;
};