# Embedded C Fundamentals - Phase 1

## 🧠 Mission & Engineering Mindset
> *"Why did I build this, and what did it cost?"*

I made a definitive choice to become a true engineer. While high-level programming has its comforts, diving into the bare-metal fundamentals and observing how memory behaves at the silicon level ignited a real passion in me. Watching the exact execution flow of raw C code on the hardware provided immense satisfaction. By forcing myself to grapple with individual memory addresses rather than relying on ready-made abstractions, I deeply understood pointer arithmetic. I built this library from scratch because I refuse to be a mere consumer of black-box functions; my goal is to master the absolute core logic of the systems I build.

## ⚙️ Project Overview & Motivation
The primary goal of this repository is to master pointer arithmetic and memory segmentation through bare-metal C programming. In embedded systems, memory is a strictly finite resource; relying on high-level standard libraries without understanding their underlying mechanics is a critical risk. This project demonstrates precise manual memory optimization, avoiding standard `<string.h>` or `<stdlib.h>` to achieve absolute control over the hardware.

## 🔬 Technical Proofs & Architecture

### 1. Pointer Arithmetic Over Array Indexing
In embedded C, predictable memory access is crucial. Instead of using standard array indexing (`array[i]`), all string operations in this library (`my_strlen`, `my_strcpy`) are implemented strictly using pointer arithmetic (`*ptr++`). This forces a deep understanding of contiguous memory layout and demonstrates how the CPU sequentially fetches bytes until it hits a null terminator (`\0`).

### 2. The Overlap Problem: `memcpy` vs `memmove`
A critical challenge in bare-metal programming is handling memory overlaps during data transfers.
* **`my_memcpy`** executes a fast, unconditional byte-by-byte forward copy. If the destination address is higher than the source (`dest > src`) and the regions overlap, it overwrites the source data before it can be copied, leading to corrupted data. It prioritizes speed over safety.
* **`my_memmove`** acts as a smart copy. It mathematically evaluates the memory addresses. If it detects a forward overlap (`dest > src`), it dynamically reverses the copying direction (from the last index to the first) to preserve data integrity. If `dest < src`, it safely performs a standard forward copy. It sacrifices a slight amount of processing speed for absolute memory safety.

### 3. Dynamic Memory Dangers (Memory Leaks & Stack Overflow)
To prove why dynamic allocation is heavily restricted in safety-critical systems, I engineered two hardware-level sabotage scenarios:
* **The Memory Leak:** By continuously calling `malloc` without a corresponding `free`, the Heap expands uncontrollably until it collides with the Stack boundaries. This causes severe memory corruption and eventually triggers a hardware HardFault.
* **The Stack Overflow:** By executing an infinitely recursive function, the SRAM rapidly fills up as the Stack grows downwards. It eventually breaches its limits, overflowing into the Heap region, corrupting critical system data, and forcing the MCU into a HardFault.

### 4. Scalability through Function Pointers
To prepare for writing hardware drivers, I implemented a callback mechanism (`execute_operation`). By passing functions (`add`, `subtract`) as pointers, the architecture becomes modular. This is the exact foundation used in ISRs (Interrupt Service Routines) and event-driven embedded architectures. 
**Under the hood:** I defined a callback function named `subtract`. I passed the callback function by reference to the `execute_operation` handler. Inside the handler, the function pointer is dereferenced to invoke the target function dynamically. The hardware automatically pushes the return address to the Stack (SRAM), branches to the target address, and later resumes the normal execution flow.

### 5. The Hardest Bug & Debugging Process
**The Bug:** During the implementation of custom string operations on the STM32, I encountered an elusive memory corruption issue. Variables stored immediately after my string buffers in RAM were unpredictably changing their values.
**The Root Cause:** An off-by-one error in pointer arithmetic. My `my_strcpy` function was copying the characters but failing to accurately place the null terminator (`\0`) at the exact end of the buffer. Consequently, subsequent read operations overran the buffer, reading garbage data until they accidentally hit a zero in memory.
**The Solution:** Instead of blindly changing code, I utilized the STM32CubeIDE Debugger. I set a breakpoint before the copy operation, opened the "Memory Monitor," and manually stepped through the execution (Step Over) while observing the raw hex values in SRAM. This visual confirmation allowed me to fix the exact pointer increment logic (`*dest++ = *src++`) ensuring the terminator was placed safely within boundaries.