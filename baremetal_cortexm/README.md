# Mere C++ Demo: Baremetal Cortex-m
A standalone bare-metal C++20 demo for ARM Cortex-M
(specifically targeted at a generic Cortex-M3 / M4 like an STM32F1/F4).

```txt
├── include
│   ├── app
│   │   ├── scheduler.hpp           # RAII interrupt disable/restore guard
│   │   └── system_state.hpp        # Template-based GPIO port driver
│   └── hal
│       ├── critical_section.hpp    # Type-safe Memory-Mapped I/O (MMIO) wrapper
│       ├── gpio.hpp                # ARM Cortex-M SysTick hardware timer
│       ├── register.hpp            # Periodic cooperative task template
│       └── systick.hpp             # Shared tick counter &amp; compile-time LUT
└── src
    ├── main.cpp                    # Vector table, Reset_Handler, &amp; C
    ├── startup.cpp                 # Definitions for SystemState &amp; global instance
    └── system_state.cpp            # Hardware setup &amp; main event loop
```
- include/hal/ (Hardware Abstraction Layer): 
    Header-only templates that talk directly to memory addresses. 
    Separating register.hpp from systick.hpp and gpio.hpp shows how low-level memory primitives
    build up into peripheral drivers.

- include/app/ (Application Layer): 
    Pure C++ logic (state tracking, lookup tables, task timing) kept separate from raw register addresses.

- src/startup.cpp: 
    The very first code the CPU executes on power-up—before main() exists. 
    It initializes RAM and runs C++ constructors.

- src/system_state.cpp: 
    Holds the actual memory storage for the global g_state object declared in system_state.hpp, 
    demonstrating standard .hpp / .cpp separation and proper #include hygiene.

- src/main.cpp: 
    Ties the hal and app layers together in the infinite firmware loop.
