# Mere C++ Demo: Linux for ARCH: aarch64, armhf, riscv64
Spawns a background producer thread that signals the epoll reactor via eventfd while a kernel timerfd ticks concurrently, then prints glibc diagnostics and verifies the aggregated payload.

```txt
├── include
│   ├── diag
│   │   └── glibc_diag.hpp      # glibc version &amp; stack backtrace helper
│   └── linux_io
│       ├── epoll_reactor.hpp   # Linux epoll + timerfd + eventfd event loop
│       └── fd_guard.hpp        # RAII unique file descriptor wrapper
├── README.md
└── src
    ├── epoll_reactor.cpp       # Linux kernel epoll/timerfd/eventfd implementation
    ├── glibc_diag.cpp          # gnu_get_libc_version() &amp; backtrace() wrapper
    └── main.cpp                # Multi-threaded producer + epoll reactor consumer
```
