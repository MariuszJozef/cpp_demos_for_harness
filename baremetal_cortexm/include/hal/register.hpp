#pragma once
// Provides a type-safe wrapper around raw hardware memory addresses (volatile).
#include <cstdint>

namespace hal {

    template <std::uintptr_t Address, typename T = std::uint32_t>
    struct Register {
        static T read() noexcept {
            return *reinterpret_cast<volatile T*>(Address);
        }

        static void write(T value) noexcept {
            *reinterpret_cast<volatile T*>(Address) = value;
        }

        static void set_bits(T mask) noexcept {
            write(read() | mask);
        }

        static void clear_bits(T mask) noexcept {
            write(read() & ~mask);
        }

        static void toggle_bits(T mask) noexcept {
            write(read() ^ mask);
        }
    };

} // namespace hal
