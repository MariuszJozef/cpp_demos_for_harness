#include <cstdint>
#include "app/scheduler.hpp"
#include "app/system_state.hpp"
#include "hal/gpio.hpp"
#include "hal/systick.hpp"

extern "C" int main() {
    using LedPort = hal::GpioPort<0x40020C00>; // Example: STM32F4 GPIOD base address
    constexpr std::uint8_t LED_PIN = 12;

    // Configure SysTick for 1 ms interrupts (assuming 16 MHz internal RC clock)
    hal::SysTick::init(16'000);
    LedPort::configure_output(LED_PIN);

    volatile std::uint32_t current_sample = 0;

    // Task 1: Toggle LED every 500 ms
    app::PeriodicTask blink_task(500, []() {
        LedPort::toggle(LED_PIN);
    });

    // Task 2: Advance parabolic wave sample every 50 ms
    app::PeriodicTask wave_task(50, [&current_sample]() {
        current_sample = app::g_state.next_wave_sample();
    });

    while (true) {
        const std::uint32_t now = app::g_state.ticks();
        blink_task.poll(now);
        wave_task.poll(now);

        // Put CPU into low-power sleep until the next interrupt fires
        asm volatile("wfi");
    }
}
