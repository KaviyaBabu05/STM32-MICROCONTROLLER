# STM32-MICROCONTROLLER
# STM32 Microcontroller Projects

### Embedded Systems | Embedded C | STM32F401RE | Peripheral Interfacing

A collection of STM32 microcontroller programs and practical projects developed while learning Embedded Systems, GPIO, display interfacing, communication protocols, timers, and peripheral modules.

Each topic includes the **Embedded C source code** and its corresponding **Proteus simulation output** wherever available.

## Development Tools

| Tool | Purpose |
|---|---|
| STM32F401RE | ARM Cortex-M4 microcontroller |
| Embedded C | Firmware development |
| STM32CubeIDE | STM32 program development |
| Proteus 8 | Circuit design and simulation |

## Repository Structure

```text
STM32-MICROCONTROLLER/
│
└── STM GITHUB/
    │
    ├── 7 SEGMENT ANODE/
    │   ├── OUTPUT/
    │   │   └── COMMON ANODE.png
    │   │
    │   └── PROGRAM/
    │       └── main.c
    │
    ├── 7 SEGMENT CATHODE/
    ├── CAMPARE/
    ├── CAPTURE/
    ├── COUNTER/
    ├── I2C/
    ├── LCD MOVING/
    │
    └── README.md
```

## How to Run STM32 Programs

| Step | Action |
|:---:|---|
| 1 | Open the `.c` source file in your STM32 development environment. |
| 2 | Select STM32F401RE as the target microcontroller. |
| 3 | Configure the required GPIO and peripheral registers. |
| 4 | Build the project to generate the firmware file. |
| 5 | Open the matching circuit in Proteus and load the firmware. |
| 6 | Run the simulation and observe the output. |

---

## STM32 Programs and Simulation Outputs

> Select **View Code** to open a source file. Click the output image to view it.

## 1. 7 SEGMENT ANODE

| No. | Project | Source Code | Simulation Output |
|:---:|---|:---:|---|
| 1 | **7 Segment Anode** | [View Code](./STM%20GITHUB/7%20SEGMENT%20ANODE/PROGRAM/main.c) | <a href="./STM%20GITHUB/7%20SEGMENT%20ANODE/OUTPUT/COMMON%20ANODE.png"><img src="./STM%20GITHUB/7%20SEGMENT%20ANODE/OUTPUT/COMMON%20ANODE.png" width="180" alt="7 Segment Anode Output"></a> |

---

## Learning Objectives

- Understand STM32 GPIO input and output operations.
- Interface LEDs, switches, and seven-segment displays.
- Understand STM32 timer peripherals.
- Learn interrupt handling and NVIC.
- Practice UART, SPI, and I2C communication.
- Develop and simulate STM32-based embedded projects.

## Note

These programs are learning exercises and simulation projects. Pin connections, clock configuration, GPIO settings, and peripheral configurations may differ between programs. Check the individual source code and Proteus circuit before running a project on hardware.

## Repository

[Explore the STM32 Microcontroller Projects on GitHub](https://github.com/KaviyaBabu05/STM32-MICROCONTROLLER)
