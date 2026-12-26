#pragma once
// Uses RAII (Resource Acquisition Is Initialization) to safely disable interrupts when created and restore their exact previous state when destroye
//
#include <cstdint>

namespace hal {

    class CriticalSection {
    public:
        CriticalSection() noexcept {
            asm volatile("mrs %0, primask" : "=r"(primask_) :: "memory");
            asm volatile("cpsid i" ::: "memory");
        }

        ~CriticalSection() noexcept {
            asm volatile("msr primask, %0" :: "r"(primask_) : "memory");
        }

        CriticalSection(const CriticalSection&) = delete;
        CriticalSection& operator=(const CriticalSection&) = delete;

    private:
        std::uint32_t primask_;
    };

} // namespace hal
