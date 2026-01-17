# Embedded AVR Programming Portfolio

## Overview
This repository contains a collection of **embedded systems projects developed in C for AVR microcontrollers**, simulated in **Proteus**. The focus is on **industrial-style firmware design**, safety, and clarity, using **register-level programming** (no Arduino framework).

These projects are suitable for **entry-level roles** in automation, maintenance, electronics, and embedded software.

---

## Tools & Technologies
- **Language:** C (Embedded C)
- **Microcontrollers:** AVR (ATmega family)
- **IDE:** Code::Blocks / AVR-GCC
- **Simulation:** Proteus
- **Concepts:**
  - Finite State Machines (FSM)
  - Motor control (DC, H-Bridge)
  - Digital I/O and pull-ups
  - Safety logic and emergency stop
  - Modular firmware structure

---

## Projects

---

## FSM – Project 04 State Diagram

### System States
- **STATE_OFF**: System disabled, motor stopped
- **STATE_ON_IDLE**: System enabled, waiting for direction command
- **STATE_RUN_RIGHT**: Motor running clockwise
- **STATE_RUN_LEFT**: Motor running counter-clockwise
- **STATE_EMERGENCY**: Emergency stop active (highest priority)

### State Diagram (Conceptual)

```
           +-------------+
           |  STATE_OFF  |
           +-------------+
                  |
                  | SWITCH pressed
                  v
           +----------------+
           | STATE_ON_IDLE  |
           +----------------+
              |          |
              |          |
     RIGHT btn|          |LEFT btn
              v          v
     +---------------+  +--------------+
     | STATE_RUN_    |  | STATE_RUN_   |
     |    RIGHT      |  |    LEFT      |
     +---------------+  +--------------+
              |          |
              +----+-----+
                   |
              button released
                   v
           +----------------+
           | STATE_ON_IDLE  |
           +----------------+

   EMERGENCY button (from ANY state)
                   |
                   v
           +------------------+
           | STATE_EMERGENCY  |
           +------------------+
                   |
           Emergency released
                   v
           +-------------+
           |  STATE_OFF  |
           +-------------+
```

### FSM Design Notes
- Emergency state has **global priority** and overrides all other states
- Motor outputs are enabled **only** in RUN states
- Transitions are event-driven (button-based)
- FSM structure guarantees safe and predictable behavior

---

## Projects

### Project 01 – Piece Validation Counter
**Description:**
Industrial-style system that validates parts using two sensors and counts only valid events.

**Key Concepts:**
- Event detection (edge-based counting)
- BCD display output
- Sensor logic and status LEDs

---

### Project 02 – DC Motor H-Bridge Control
**Description:**
Control of a DC motor using multiple push-buttons for direction and stop, simulating an H-bridge driver.

**Key Concepts:**
- Directional motor control
- Button-based control logic
- Safe motor stop conditions

---

### Project 03 – Motor Direction with Display Feedback
**Description:**
Motor control system with visual feedback using a 7-segment display to indicate direction and operating state.

**Key Concepts:**
- Combined motor and display control
- Input prioritization
- Embedded system integration

---

### Project 04 – Industrial Motor Control System (FSM)
**Description:**
An industrial-grade control system implemented as a **Finite State Machine**, including emergency stop handling and clear system states.

**Key Concepts:**
- Finite State Machine (FSM)
- Emergency handling (highest priority)
- Structured firmware architecture
- Industrial safety logic

---

## Why This Portfolio
This portfolio demonstrates:
- Ability to write **clean, maintainable embedded C code**
- Understanding of **industrial control logic**
- Experience with **hardware-level programming**
- Simulation and validation using professional tools

---

## Author
**Ariel Nielsen**  
Mechatronics Engineering Student

---

> All projects were designed, implemented, and tested by the author as part of continuous professional development in embedded systems.


---

# Proyecto 4 – Control de Motor con FSM y Emergencia

## 📌 Descripción general
Este proyecto implementa un **sistema de control de motor DC** utilizando un microcontrolador AVR (simulado en Proteus), con una **Máquina de Estados Finitos (FSM)** clara y estructurada. El sistema incluye:

- Control ON/OFF mediante switch
- Cambio de sentido de giro (Derecha / Izquierda)
- Sistema de **emergencia con prioridad absoluta**
- Indicadores visuales mediante LEDs
- Visualización de estado en display de 7 segmentos

El código está escrito en **C embebido**, siguiendo buenas prácticas de ingeniería y pensado para formar parte de un **portafolio profesional**.

---

## 🧠 Máquina de Estados (FSM)

El sistema se modela mediante los siguientes estados:

- `STATE_OFF` → Sistema apagado
- `STATE_IDLE` → Sistema encendido, motor detenido
- `STATE_RIGHT` → Motor girando a la derecha
- `STATE_LEFT` → Motor girando a la izquierda
- `STATE_EMERGENCY` → Parada de emergencia

La emergencia puede activarse desde cualquier estado y tiene **máxima prioridad**.

---

## 🎛️ Entradas (Botones)

| Botón | Función |
|------|--------|
| SWITCH | Encendido / Apagado del sistema |
| DERECHA | Giro del motor a la derecha |
| IZQUIERDA | Giro del motor a la izquierda |
| EMERGENCIA | Activación / desactivación de emergencia (toggle) |

Todos los botones están configurados como **entrada con pull-up** (activos en nivel bajo).

---

## 💡 Salidas

### LEDs

| LED | Significado |
|----|------------|
| AZUL | Sistema apagado |
| VERDE | Sistema encendido / listo |
| AMARILLO | Giro a la derecha |
| BLANCO | Giro a la izquierda |
| ROJO | Emergencia activada |

### Motor

- Controlado mediante `IN1`, `IN2` (dirección)
- `ENA` habilita o detiene el motor

### Display 7 segmentos

- Conectado a `PD0–PD6`
- Muestra el estado actual:
  - `1` → OFF
  - `-` → IDLE
  - `C` → Derecha
  - `3` → Izquierda
  - `E` → Emergencia

---

## 🛡️ Seguridad

- El estado de **emergencia apaga inmediatamente el motor**
- Se ignoran todas las órdenes mientras la emergencia está activa
- El sistema sólo puede salir del estado de emergencia mediante el botón dedicado

---

## 🧩 Estructura del código

- Uso de `enum` para los estados
- Funciones separadas para:
  - Control de display
  - Control de motor
  - Inicialización de hardware
- Código legible, mantenible y escalable

---

## 🧪 Simulación

- Probado en **Proteus**
- Microcontrolador AVR
- Ideal para demostraciones académicas o entrevistas técnicas

---

## 📁 Ubicación en el repositorio

```
/Project_04_Motor_FSM/
├── src/
│   └── main.c
├── proteus/
│   └── project_04.pdsprj
└── README.md
```

---

## 🚀 Objetivo del proyecto

Demostrar:

- Dominio de **C embebido**
- Uso correcto de **FSM**
- Buenas prácticas de programación
- Enfoque en **seguridad y robustez del sistema**

---

📌 *Este proyecto forma parte de un portafolio de sistemas embebidos orientado a posiciones entry-level en automatización, electrónica e ingeniería mecatrónica.*

