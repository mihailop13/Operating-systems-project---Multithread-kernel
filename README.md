# Multithreaded Kernel for RISC-V (Operating Systems Project)

## Description

This project is a small but fully functional **multithreaded kernel** (time-sharing operating system) implemented as part of the **Operating Systems course**. The kernel supports threads, semaphores, and time-sharing, with asynchronous context switching and preemption triggered by timer and keyboard interrupts.

The kernel is designed as a **library**, meaning that the user application and the kernel share the same address space. Concurrent processes created within the application are implemented as **threads**, making this configuration similar to **embedded systems**, where a single program is loaded and executed together with the OS.

The kernel is implemented for the **RISC-V architecture** and executed in a **virtual environment** using a RISC-V emulator. The project is written in **C/C++ and RISC-V assembly**.

---

## Features

- Thread management with context switching
- Preemption on timer and keyboard interrupts
- Semaphore-based synchronization
- Memory allocator for dynamic memory management
- Library-style kernel integration with user application
- Designed for RISC-V processor emulator
