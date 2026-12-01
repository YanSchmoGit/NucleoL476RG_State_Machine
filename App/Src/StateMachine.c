//
// Created by yan on 11/18/26.
//
#include "../Inc/StateMachine.h"

#include <stddef.h>





// State machine flow
void StateMachineFlow( state_def_t *state_table, state_machine_t *state_machine, state_event_t evt )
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

    // If there is a next state run exit and entry functions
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


// State Functions

state_name_t entry_IDLE()
{
    //printf("entry\n");
    ;

}

state_name_t entry_INSERT_COIN()
{
    //printf("entry\n");
    ;

}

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

state_name_t action_INSERT_COIN(state_event_t evt)
{
    //printf("action\n");
    ;

}

state_name_t next_IDLE()
{
    //printf("next\n");


}

state_name_t next_INSERT_COIN()
{
   // printf("next\n");
;
}

