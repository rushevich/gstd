#pragma once
#include "exception.hpp"

namespace rushevich::gstd {
    class memory_exception : public exception {
    public:
        [[nodiscard]] const char* message() const noexcept override {
            return "gstd::memory_exception";
        }
    };
} // namespace rushevich::gstd
