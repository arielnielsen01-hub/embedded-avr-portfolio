# Project 01 – Piece Validation Counter (AVR C)

## Description
Industrial-style system that validates parts using two digital sensors and counts only valid events.  
The counter is displayed using a BCD output and includes visual status indicators.

## Hardware (Proteus)
- AVR microcontroller (ATmega family)
- 2 digital sensors
- Reset push-button
- Green and red LEDs
- BCD-to-7-segment display

## Functionality
- A part is considered valid only when both sensors are active
- Valid events are counted using edge detection
- Visual feedback:
  - Green LED: valid part
  - Red LED: invalid condition
- Manual reset of the counter

## Technical Concepts
- Embedded C (register-level)
- Digital input with pull-up resistors
- Edge-based event counting
- BCD display output
- Industrial logic validation

## Why this project
Demonstrates basic industrial sensor logic, safe counting mechanisms, and clean embedded C structure.
