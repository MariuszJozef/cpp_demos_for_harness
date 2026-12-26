#include <array>
#include <cstdint>
#include "app/system_state.hpp"
// The low-level boot code. Notice how clean this becomes when separated: it only needs to know about the linker symbols, SysTick_Handler (to forward ticks to app::g_state), and main().

// Symbols defined by the linker script (linker.ld)
extern "C" {
    extern std::uint32_t _estack;
    extern std::uint32_t _sidata;
    extern std::uint32_t _sdata;
    extern std::uint32_t _edata;
    extern std::uint32_t _sbss;
    extern std::uint32_t _ebss;

    using InitFunc = void (*)();
    extern InitFunc __init_array_start[];
    extern InitFunc __init_array_end[];

    void Reset_Handler();
    void Default_Handler();
    void SysTick_Handler();
}

extern "C" int main();

using IsrHandler = void (*)();

// Hardware vector table placed at the very start of Flash (0x08000000)
__attribute__((section(".isr_vector"), used))
const std::array<IsrHandler, 16> vector_table = {{
    reinterpret_cast<IsrHandler>(&_estack), // 0: Initial Stack Pointer
    Reset_Handler,                          // 1: Reset
    Default_Handler,                        // 2: NMI
    Default_Handler,                        // 3: HardFault
    Default_Handler,                        // 4: MemManage
    Default_Handler,                        // 5: BusFault
    Default_Handler,                        // 6: UsageFault
    nullptr, nullptr, nullptr, nullptr,     // 7-10: Reserved
    Default_Handler,                        // 11: SVCall
    Default_Handler,                        // 12: Debug Monitor
    nullptr,                                // 13: Reserved
    Default_Handler,                        // 14: PendSV
    SysTick_Handler                         // 15: SysTick
}};

// Minimal Newlib syscall stubs (silences libnosys.a linker stub warnings on GCC 14+)
extern "C" {
    __attribute__((weak)) int _close(int) { return -1; }
    __attribute__((weak)) int _fstat(int, void*) { return 0; }
    __attribute__((weak)) int _isatty(int) { return 1; }
    __attribute__((weak)) int _lseek(int, int, int) { return 0; }
    __attribute__((weak)) int _read(int, char*, int) { return 0; }
    __attribute__((weak)) int _write(int, const char*, int) { return 0; }
    __attribute__((weak)) int _getpid(void) { return 1; }
    __attribute__((weak)) int _kill(int, int) { return -1; }
}

#if defined(__GLIBCXX__)
namespace std {
    void __glibcxx_assert_fail(const char*, int, const char*, const char*) noexcept {
        while (true) {}
    }
}
#endif

extern "C" void Reset_Handler() {
    // 1. Copy initialized global/static variables (.data) from Flash to RAM
    std::uint32_t* src = &_sidata;
    std::uint32_t* dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    // 2. Zero-initialize uninitialized global/static variables (.bss) in RAM
    for (std::uint32_t* bss = &_sbss; bss < &_ebss; ++bss) {
        *bss = 0;
    }

    // 3. Invoke C++ global constructors (e.g., app::g_state)
    for (InitFunc* ctor = __init_array_start; ctor < __init_array_end; ++ctor) {
        (*ctor)();
    }

    // 4. Enter application
    main();

    // Safety trap if main() ever exits
    while (true) {
        asm volatile("wfi");
    }
}

extern "C" void Default_Handler() {
    while (true) {
        asm volatile("bkpt #0");
    }
}

extern "C" void SysTick_Handler() {
    app::g_state.on_tick();
}
