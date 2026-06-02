# Technical Documentation: FreeRTOS Core Primitives & Safety Fallbacks

This repository provides an architectural reference for implementing deterministic multi-tasking, inter-task communication pipelines, and  interrupt synchronisation using FreeRTOS on the Nucleo STM32F401RE microcontroller. The design completely bypasses HAL libraries, relying exclusively on custom low-level register-mapped drivers.

## System Architecture

```text
[Analog Potentiometer]
         │
         ▼ (8-Bit Sampling)
  (vProducerTask)
         │
  [FreeRTOS Queue] (Pass-by-Copy, Capped at 5 Elements)
         │
         ▼ (Blocks via portMAX_DELAY)
  (vConsumerTask) ───► [LED PA5] (Onboard LED Indicator: >50% VCC Midpoint Check)

[Blue User Button PC13]
         │
         ▼ (Falling Edge Transition)
  [EXTI15_10 ISR] ───► [Binary Semaphore] ───► (vButtonTask) ───► [Pin PA6 / Arduino D12] (Software PWM Pulse)
```

## Directory Structure

```text
├── FreeRTOS/         # Kernel Source Components & Scheduler Engines
├── Inc/              #  Peripheral Register Maps & Function Prototypes
│    ├── adc.h
│    ├── nvic.h
│    ├── PA5-led2.h
│    └── semphr.h
└── Src/              # Application Logic & Peripheral Drivers
     ├── main.c       # Task Creation & Main Entry Loop
     ├── adc.c        # 8-Bit Analog Conversion Logic
     ├── nvic.c       # EXTI & Interrupt Priority Masking
     └── led_indicator.c
```

---

## Technical Architecture

### 1. Thread-Safe Data Pipeline (Queue)

* **`vProducerTask` (Priority 1):** Samples the physical voltage steps from a potentiometer using the custom 8-bit ADC driver. The data is pushed directly into `PotentiometerQueue` by value (`sizeof(uint16_t)`), which prevents data race conditions during preemption.
* **`vConsumerTask` (Priority 1):** Remains in a 0% CPU blocked state using `portMAX_DELAY` until data arrives. Once a value is received, it runs a **50% VCC Midpoint Threshold Check** (value > 128). If passed, the onboard LED (`PA5`) is driven high.

### 2. Interrupt Synchronisation (Semaphore Handoff)

* **Asynchronous EXTI Intercept:** PC13 is configured to catch the physical press of the blue user button. The board's external hardware pull-up resistor keeps the line stable at 3.3V, causing a clean **Falling Edge Transition** to Ground when pressed.
* **Kernel-Safe Priority Masking:** To satisfy the safety rules of the FreeRTOS kernel (`configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY`), the hardware interrupt priority is  downgraded to Level 5 via `NVIC_IPR10 |= (5U << 4)`. This prevents kernel lockouts and hard faults during system API execution.
* **Deferred Worker Execution:** The system utilizes an ISR to detect external inputs from the User button. The microcontroller uses falling edge logic to intercept the low-level interrupt service routine (`EXTI15_10_IRQHandler`) in order to immediately release a binary semaphore. This mechanism reduces processing workload by shifting execution to a prioritized software worker thread (`vButtonTask`, Priority 3).
* **Software-Controlled PWM Emulation:** Once unblocked, `vButtonTask` handles the digital output modulation on Pin `PA6` (Arduino D12) for a specific duration of 150ms before returning to a blocked state.

### 3. System Safety & Stack Overflow Hooks

* **Memory Boundary Profiling:** Task stack tracking is monitored continuously by checking the remaining room via `uxTaskGetStackHighWaterMark()`.
* **Safe State Fallback:** `configCHECK_FOR_STACK_OVERFLOW` is set to Method 2. In the event of a memory breach or stack overrun, the kernel shifts execution directly to `vApplicationStackOverflowHook`.
* **Kernel-Independent Diagnostics:** The hook isolates the system by forcing the PWM pin (`PA6`) LOW within a single CPU clock cycle. It completely avoids using the corrupted RTOS scheduler. Instead, it traps the CPU in an assembly-level `NOP` loop to flash an emergency code on the `PA5` LED.

---

## Bench Verification & Evidence

### 1. Evolutionary Benchmarking & Hardware Repurposing

During early testing, a dedicated thread named `vVisualRepTask` was deployed at Priority 2 to drive Pin PA6 (Arduino D12) as a simple square-wave output at a 250ms pulse width. The milestone achieved provided definitive proof that the FreeRTOS scheduler could handle simultaneous ADC sampling and high-speed digital pin toggling without context degradation. 

Once multi-task baseline stability was confirmed on the logic analyser, this task was commented-out so hardware pin (PA6/D12) could be repurposed for the high-priority EXTI button verification.

![Saleae Logic - Early 2ms Output Trace](https://github.com/user-attachments/assets/f7bb0b15-c8c2-4c60-8d62-0e2113700fb4)  
*Initial verification showing stable, continuous 250ms square-wave output cycles on Pin D12.*

### 2. Button Pulse Width Verification

Pressing the physical blue button triggers the EXTI interrupt, unblocking `vButtonTask` via the semaphore. Due to hardware interrupt overhead and RTOS context switching margins, the software-timed loop achieves an approximate pulse width of **150ms** cleanly on Pin PA6 (D12):

![Saleae Logic - 150ms Button Pulse Trace](https://github.com/user-attachments/assets/52bacf32-2a3a-4e85-bab4-24714adfbe12)  
*Saleae Logic analyser screenshot showing the generated pulse output at approximately 150ms.*

### 3. Dynamic Memory Analysis (Live Expressions)

Captured bench metrics confirm memory allocation checks under active scheduler load, maintaining a healthy buffer of 89 words (356 bytes) against boundary crashes:

* `visualrep_watermark`: 102 words remaining.
* `producer_watermark`: 92 words remaining.
* `consumer_watermark`: 89 words remaining.

![Dynamic Memory Analysis](https://github.com/user-attachments/assets/c4a353a3-18a6-429a-a341-9c728fa0503a)


*Unsed memory after task initalisation*


### 4. Intentional Memory Sabotage Test (Stack Overflow Hook)

To rigorously test the safety framework, the memory allocation for `vProducerTask` was intentionally changed from **128 words to 20 words** in `xTaskCreate()`. As expected, this caused an active stack memory overrun. 

![IDE Live Expressions - Stack Overflow Trigger](https://github.com/user-attachments/assets/dac1b3ac-08b9-46da-a652-565f3f5b0ddc)  
*IDE snapshotshowing intentional sabotage*






Upon catching the fault, the hook function instantly forces Pin PA6 low to protect connected hardware, bypasses the broken RTOS kernel scheduler entirely, and uses bare-metal assembly `NOP` delay loops to flash the PA5 indicator LED.





> https://github.com/user-attachments/assets/d0f4a975-7bec-4875-9e2e-cb6be257cb6a
