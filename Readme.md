# Vending Machine State Machine in C

## Description

The goal of this project is to implement a table-driven finite state machine (FSM) in C that models the control logic of a beverage vending machine. The machine accepts coins, lets the user select a drink, dispenses it, returns the remaining credit on cancellation and switches to an out-of-order state if a fault occurs.

The project runs on an STM32L476RG microcontroller (Nucleo board). Status messages and state transitions are sent to a PC via the ST-Link virtual COM port (USART2) using a non-blocking, DMA-based UART driver from a previous project. Because the driver does not block the CPU during transmission, the state machine can log every transition without delaying the processing of the next event.

The behavior of every state is described in a single `const` table of function pointers (`on_entry`, `on_event`, `on_exit`), so the dispatcher stays small and identical for all states. The event handlers only decide which state should follow; the actual state change is performed in exactly one place, the dispatcher. This guarantees that exit and entry actions always run in the correct order and that every transition is logged. All data of a machine instance (current state, credit, stock) is kept in a single context structure, so the code needs no global variables.

---

## Features

* Table-driven design with designated initializers (`[STATE_IDLE] = { ... }`)
* Entry, event and exit actions per state via function pointers
* Single dispatcher (`fsm_handle_event`) as the only place that changes the state
* Guards based on context data (credit, stock)
* Defined error path: invalid events are ignored, faults lead to `OUT_OF_ORDER`
* Transition logging with readable state and event names over UART
* Uses the DMA-based UART driver (USART2, ST-Link virtual COM port) for non-blocking output
* Compile-time consistency check between enum and table (`_Static_assert`)
* No global variables, no dynamic memory allocation

### Hardware

* **Microcontroller:** STM32L476RG (ARM Cortex-M4, Nucleo board)
* **Connection:** ST-Link virtual COM port (USART2, via USB)
* **PC terminal:** any serial terminal, e.g. 115200 baud, 8N1