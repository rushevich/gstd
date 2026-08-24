#pragma once
#include "allocator.hpp"

#include <cstdio>
#include <iostream>
#include <limits>
#include <print>

namespace rushevich::gstd {
    template <typename T, typename Allocator = gstd::allocator<T>> class vector {
    public:
        using value_type = T;
        using allocator = Allocator;
        using size_type = size_t;
        using reference = T&;
        using const_reference = const T&;

        vector() : vector(initial_capacity) {}
        explicit vector(size_type init_cap) {
	    reserve(init_cap);
        }

        [[nodiscard]] size_type size() const { return m_size; }
        [[nodiscard]] size_type capacity() const { return m_capacity; }

        void push_back(value_type obj) {
            try_grow_vector();
            m_data[m_size] = obj;
	    m_size++;
        }
	
        void reserve(size_type new_capacity) {
            if (new_capacity <= m_capacity) {
                return;
            }
            /*
               first, attempt to allocate a new buffer
               then move elements if we ended up allocating
             */
            T* new_data = nullptr;
            try {
                new_data = m_alloc.allocate(new_capacity);
                for (size_t i { 0 }; i < m_size; ++i) {
                    m_alloc.construct(m_data + i, rvalue_cast(m_data[i]));
                }
            } catch (memory_exception& e) {
                // handle the exception
                m_alloc.deallocate(new_data, new_capacity);
                std::println("exception in vector::reserve: {}", e.message());
            }
            m_alloc.deallocate(m_data, m_capacity);
            m_data = new_data;
            m_capacity = new_capacity;
        }

        ~vector() {
            if (m_data != nullptr) {
                m_alloc.deallocate(m_data, m_capacity);
		std::println(std::cerr, "Destroyed your insatiable array...");
            }
        }

        const_reference operator[](size_type index) const { return m_data[index]; }
        reference operator[](size_type index) { return m_data[index]; }

    private:
        /* symbolic constants */
        static constexpr size_type growth_factor = 2;
        static constexpr size_type initial_capacity = 2;
        T* m_data = nullptr;
        size_type m_size {};
        size_type m_capacity {};
        Allocator m_alloc {};

        [[nodiscard]] constexpr bool should_grow() const {
            return (m_size == m_capacity && m_capacity < std::numeric_limits<size_type>::max());
        }

        [[nodiscard]] constexpr size_type new_capacity() const {
            // we do not want capacity * gf > numeric_limits<size_type>::max()
            return (m_capacity <= std::numeric_limits<size_type>::max() / growth_factor)
                       ? m_capacity * growth_factor
                       : std::numeric_limits<size_type>::max();
        }

        void try_grow_vector() {
            if (should_grow()) {
		reserve(new_capacity());
            }
        }
    };
} // namespace rushevich::gstd
