#include "vector.hpp"
#include <print>

using namespace rushevich;

int main() {

    gstd::vector<int> int_vector;
    int_vector.push_back(1);
    std::println("The vector has size {} and the first element is {}", int_vector.size(),
                 int_vector[0]);
    std::println("The vector shall now grow!");
    int_vector.push_back(2);
    int_vector.push_back(3);
    std::println("The vector has size {} and capacity {}", int_vector.size(), int_vector.capacity());
    return 0;
}
