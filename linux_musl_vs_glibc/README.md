# Mere C++ Demo: Linux Musl vs Glibc

```txt
├── include
│   ├── sys
│   │   └── platform_info.hpp   # POSIX uname(), clock, &amp; musl/glibc detection
│   └── worker
│       └── thread_pool.hpp     # Multi-threaded task queue (pthreads + atomics)
└── src
    ├── main.cpp                # POSIX syscall wrappers
    ├── platform_info.cpp       # Thread pool &amp; synchronization implementation
    └── thread_pool.cpp         # CLI runner, file I/O check, &amp; worker execution
```

Runs a self-verifying smoke test (computing deterministic checksums across threads + writing/verifying a temporary file in /tmp) and exits 0 on success or 1 on failure—ideal for automated QEMU verification in your harness!
