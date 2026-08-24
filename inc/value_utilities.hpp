#pragma once
#include <type_traits>
namespace rushevich::gstd {
    template <typename T> decltype(auto) rvalue_cast(T&& t) {
        return static_cast<std::remove_reference_t<T&&>>(t);
    }

    template <typename T> decltype(auto) rvalue_cast_cond(T& t) { return static_cast<T&&>(t); }
    template <typename T> decltype(auto) rvalue_cast_cond(T&& t) { return static_cast<T&&>(t); }

} // namespace rushevich::gstd
