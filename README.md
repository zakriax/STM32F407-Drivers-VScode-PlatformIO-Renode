# STM32F407 Driver Development and Renode Simulation

A bare-metal driver development project targeting the **STM32F407VGT6** microcontroller on the STM32F407 Discovery platform. It features register-level GPIO, USART, and DMA drivers, PlatformIO-based firmware development, and Renode simulation for peripheral functionality verification.

## Project Overview

This project focuses on developing reusable, register-level peripheral drivers for the STM32F407 microcontroller using Embedded C.

The implementation covers GPIO configuration and control, USART2 serial communication, and DMA-based data transfers. A demonstration application integrates all three drivers to control the onboard green LED and transmit serial messages using both polling and DMA techniques.

The firmware is compiled using PlatformIO and executed in **Renode**, providing a simulated STM32F407 Discovery environment for development and functional verification.

## Features

### 1. GPIO Driver

- Configurable GPIO ports and pins.
- Input, output, alternate-function, and analog modes.
- Push-pull and open-drain output configurations.
- Configurable output speed and internal pull-up/pull-down resistors.
- Alternate-function selection.
- External interrupt and event configuration.
- Rising-edge, falling-edge, and both-edge trigger selection.
- Pin read, write, and toggle operations.
- Input parameter validation.

### 2. USART Driver

- USART2 peripheral initialization.
- Configurable baud rate and peripheral clock.
- GPIO alternate-function configuration for USART2.
- USART2 TX and RX support.
- Blocking, polling-based data transmission and reception.
- String transmission support.
- Initialization status reporting and parameter validation.

### 3. DMA Driver

- DMA1 and DMA2 controller support.
- Stream and channel configuration.
- Peripheral-to-memory and memory-to-peripheral transfer directions.
- Configurable 8-bit, 16-bit, and 32-bit data widths.
- Configurable transfer priority.
- Memory and peripheral address increment control.
- Transfer-complete, transfer-error, and direct-mode-error interrupt configuration.
- DMA transfer initialization, start, and stop operations.
- Transfer status and flag monitoring.
- Bounded timeout handling during stream deactivation.

**Note:** Memory-to-memory transfers are not implemented. FIFO mode is disabled, and the driver uses direct mode.

## Application Demonstration

The main application integrates GPIO, USART2, and DMA functionality.

1. Initializes the onboard green LED connected to GPIOD Pin 12.
2. Initializes USART2 at 115200 baud.
3. Transmits an initialization message using polling-based communication.
4. Configures DMA1 Stream 6, Channel 4 for USART2 transmission.
5. Transfers a message from memory to the USART2 data register using DMA.
6. Monitors DMA transfer completion and USART transmission completion.
7. Continuously toggles the onboard green LED.

This demonstrates both polling-based and DMA-based serial transmission within a single firmware application.

**Note:** The USART driver provides polling-based receive functionality, but the current application demonstrates and verifies transmission only.

## Project Structure

```text
STM32F407-Drivers/
│
├── include/
│   ├── gpio_driver.h
│   ├── usart_driver.h
│   └── dma_driver.h
│
├── src/
│   ├── gpio_driver.c
│   ├── usart_driver.c
│   ├── dma_driver.c
│   └── main.c
│
├── renode/
│   └── stm32f407.resc
│
├── test/
│   └── README
│
├── lib/
│   └── README
│
├── .vscode/
│   └── extensions.json
│
├── LICENSE
├── platformio.ini
└── .gitignore
```

## Development Environment

### Hardware Target

| Component | Specification |
|---|---|
| Target platform | STM32F407 Discovery |
| Microcontroller | STM32F407VGT6 |
| CPU architecture | ARM Cortex-M4F |
| CPU frequency | 168 MHz |
| Flash memory | 1 MB |
| SRAM | 128 KB |

### Software and Tools

| Tool | Purpose |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO | Project configuration and build automation |
| STM32CubeF4 | CMSIS device definitions and STM32 framework |
| ARM GNU Toolchain | Firmware compilation and linking |
| Renode | Microcontroller and peripheral simulation |
| C | Driver and application development |

## Build Instructions

### Prerequisites

Install the following software:

- Visual Studio Code
- PlatformIO IDE extension
- Renode

### Build Firmware

Clone the repository:

```bash
git clone https://github.com/zakriax/STM32F407-Drivers-VScode-PlatformIO-Renode.git
cd STM32F407-Drivers-VScode-PlatformIO-Renode
```

Open the project in Visual Studio Code with PlatformIO installed.

Build the firmware from the integrated terminal:

```bash
pio run
```

The generated firmware files are located in:

```text
.pio/build/disco_f407vg/
```

Main build artifacts:

- `firmware.elf` — Executable and Debug Linkable Format.
- `firmware.bin` — Raw binary firmware image.

## Renode Simulation

The project includes a Renode script that loads the STM32F407 Discovery platform and executes the compiled firmware.

### Start Renode

Open Renode and load the simulation script from the project directory:

```text
include @renode/stm32f407.resc
```

Alternatively, launch Renode with the script:

```powershell
renode .\renode\stm32f407.resc
```

The simulation script performs the following operations:

1. Creates an STM32F407 Discovery machine.
2. Loads the STM32F4 Discovery board platform.
3. Configures the simulated CPU performance.
4. Opens a USART2 analyzer.
5. Enables onboard green LED logging for GPIOD Pin 12.
6. Loads the compiled PlatformIO ELF firmware.
7. Starts firmware execution.

### Expected USART Output

```text
USART2 Initialized Successfully!
USART2 DMA Transmission Successful!
```

### Expected GPIO Output

Renode reports LED state transitions in the terminal:

```text
[NOISY] gpioPortD.UserLED: LED state changed to True
[NOISY] gpioPortD.UserLED: LED state changed to False
[NOISY] gpioPortD.UserLED: LED state changed to True
[NOISY] gpioPortD.UserLED: LED state changed to False
```

## Verification Results

The firmware was successfully compiled using PlatformIO and executed in Renode.

### Build Results

| Metric | Result |
|---|---:|
| Build status | SUCCESS |
| Build configuration | Release |
| RAM usage | 28 bytes |
| Flash usage | 2,352 bytes |

### Functional Verification

| Functionality | Result |
|---|---|
| GPIO initialization | Passed |
| GPIO LED output control | Passed |
| GPIO LED toggling | Passed |
| USART2 initialization | Passed |
| Polling-based USART transmission | Passed |
| DMA1 initialization | Passed |
| DMA-based USART transmission | Passed |
| DMA transfer completion monitoring | Passed |
| USART transmission completion monitoring | Passed |
| Renode firmware execution | Passed |

### Verification Scope

All reported functional results were obtained through Renode simulation using the STM32F407 Discovery platform model.

**Physical STM32F407 Discovery board testing has not been performed.** The results therefore demonstrate successful firmware compilation and simulated peripheral operation, not physical hardware validation.

---

## License

Copyright (c) 2026 Syed Zakria Ibrahim

This project is licensed under the **PolyForm Noncommercial License 1.0.0**.

The license permits use, modification, and distribution for permitted noncommercial purposes, subject to its terms and conditions. It also defines permitted uses for certain noncommercial organizations, including educational institutions, charitable organizations, public research organizations, and specified public-interest organizations, regardless of funding source.

Uses outside the purposes permitted by the license require separate permission from the copyright holder.

See the [LICENSE](LICENSE) file or the [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0) for the complete license terms.

---

## Author

**Syed Zakria Ibrahim**<br>
*Software Engineer | Embedded Systems & Digital Design*

**Experience**<br>
*3+ Years of Professional Engineering Experience*

**Technical Expertise**<br>
*Embedded Systems | Firmware Development | System-on-Chip (SoC) Architecture & Design | Linux Kernel & Device Driver Development | FPGA & RTL Design | Computer Networking | Hardware–Software Co-Design & Integration*

**Education**<br>
*B.Sc. in Electrical Engineering, University of Engineering and Technology (UET), Lahore - 2023*

**GitHub:** [zakriax](https://github.com/zakriax)<br>
**LinkedIn:** [Syed Zakria Ibrahim](https://www.linkedin.com/in/syed-zakria-ibrahim-b36b42195/)<br>
**Email:** [zakria.ibrahim.official@gmail.com](mailto:zakria.ibrahim.official@gmail.com)

---