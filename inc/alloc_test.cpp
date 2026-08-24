#include "allocator.hpp"
#include <print>

int main() {
    using namespace rushevich;
    gstd::allocator<int> int_alloc {};
    int* heap_int = int_alloc.allocate(1);
    int_alloc.construct(heap_int, 5);
    std::println("The heap allocated int: {}", *heap_int);
    return 0;
}
    
