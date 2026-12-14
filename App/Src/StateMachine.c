//
// Created by yan on 11/18/26.
//
#include "../Inc/StateMachine.h"

#include <stddef.h>


// State machine flow
void StateMachineFlow(state_def_t* state_table, state_machine_t* state_machine, state_event_t evt)
{
    // Check for next state
    state_name_t next_state;

    if (state_table[state_machine->state].on_action != NULL)
    {
        next_state = state_table[state_machine->state].on_action(evt);
    }
    else
    {
        next_state = state_machine->state;
    }

    // If there is a next state, run exit and entry functions
    if (next_state != state_machine->state)
    {
        // Check for exit function existing --> then run it
        if (state_table[state_machine->state].on_exit != NULL)
        {
            state_table[state_machine->state].on_exit();
        }

        // Change state
        state_machine->state = next_state;

        //Check for entry function existing --> then run it
        if (state_table[state_machine->state].on_entry != NULL)
        {
            state_table[state_machine->state].on_entry();
        }
    }
}

char* ShowStateString(state_machine_t* state_machine)
{
    switch (state_machine->state)
    {
    case STATE_IDLE:
        return "STATE: IDLE\r\n";
        break;

    case STATE_INSERT_COIN:
        return "STATE: INSERT COIN\r\n";
        break;

    case STATE_CHECK_BALANCE:
        return "STATE: CHECK BALANCE\r\n";
        break;

    case STATE_DELIVER_BEVERAGE:
        return "STATE: DELIVER BEVERAGE\r\n";
        break;

    case STATE_ERROR:
        return "STATE: ERROR\r\n";
        break;

    case STATE_COUNT:
        return "STATE: COUNT\r\n";
        break;

    default:
        return "STATE: UNKNOWN\r\n";
    }
};

// ##### STATE Functions #####

// STATE: Idle
state_name_t entry_IDLE()
{};

state_name_t action_IDLE(state_event_t evt)
{
    if (evt == EVENT_START)
    {
        return STATE_INSERT_COIN;
    }
    else
    {
        return STATE_IDLE;
    }
}

state_name_t next_IDLE()
{};

// STATE: Insert coin
state_name_t entry_INSERT_COIN()
{};
state_name_t action_INSERT_COIN(state_event_t evt)
{
    if (evt == EVENT_NEXT)
    {
        return STATE_CHECK_BALANCE;
    }
    else
    {
        return STATE_INSERT_COIN;
    }
}

state_name_t next_INSERT_COIN()
{};

// STATE: Check balance

state_name_t entry_CHECK_BALANCE()
{};
state_name_t action_CHECK_BALANCE(state_event_t evt)
{
    if (evt == EVENT_NEXT)
    {
        return STATE_DELIVER_BEVERAGE;
    }
    else
    {
        return STATE_INSERT_COIN;
    }
};
state_name_t next_CHECK_BALANCE()
{};

// STATE: Deliver beverage
state_name_t entry_DELIVER_BEVERAGE()
{};
state_name_t action_DELIVER_BEVERAGE(state_event_t evt)
{
    if (evt == EVENT_NEXT)
    {
        return STATE_IDLE;
    }
    else
    {
        return STATE_DELIVER_BEVERAGE;
    }
};
state_name_t next_DELIVER_BEVERAGE()
{};

// STATE: Error
state_name_t entry_ERROR()
{};
state_name_t action_ERROR(state_event_t evt)
{};
state_name_t next_ERROR()
{};