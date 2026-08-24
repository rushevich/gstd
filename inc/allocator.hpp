#pragma once
/*
  The goal of this header is to provide a standard allocator for use by
  standard library facilities that demand some sort of memory resources.
  For instance, gstd::vector requires some sort of heap allocator
  to store its elements
 */
#include "memory_exception.hpp"
#include "value_utilities.hpp"

#include <cstdlib>
#include <new>

namespace rushevich::gstd {
    /* allocator<T> is a general-purpose heap allocator */
    /*
      we will provide the following interface
      - allocate
      - deallocate
      - construct
      - destroy

      perhaps later on, we will try to implement a more
      abstract interface similar to that of allocator_traits
      from C++11
     */
    template <typename T> class allocator {
    public:
        using size_type = unsigned long;
	using value_type = T;

        // Allocates memory for n objects of value_type
        // Throws a memory exception if operator new fails
        // does NOT start the lifetime of any objects within
	// the allocated region
        [[nodiscard]] T* allocate(size_type n) {
            if (auto* p = ::operator new(n * value_size())) {
		return static_cast<T*>(p);
            }
            throw memory_exception{};
        }

        // Deallocates memory that was allocated with allocate(size)
	// Does nothing if given a nullptr
        void deallocate(T* ptr, size_type size) {
            if (ptr == nullptr) {
                return;
            }
	    ::operator delete(ptr, size * value_size());
        }

        // "starts the lifetime" of a T object at loc
	// placement new simply returns the pointer that was passed in
        template <typename... Args> void construct(T* loc, Args... args) {
	    new ((void*)loc) value_type{rvalue_cast_cond<Args>(args)...};
        }

        // Simply destroys the object at p by invoking its destructor
        void destroy(T* p) {
	    p->~T();
        }

    private:
        auto value_size() const noexcept {
	    return sizeof(value_type);
        }
    };
} // namespace rushevich::gstd
