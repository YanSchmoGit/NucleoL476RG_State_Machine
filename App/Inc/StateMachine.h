//
// Created by yan on 11/18/26.
//

#ifndef NUCLEOL476RG_STATEMACHINE_STATEMACHINE_H
#define NUCLEOL476RG_STATEMACHINE_STATEMACHINE_H
#include <stdint.h>

typedef enum {
    STATE_IDLE,
    STATE_INSERT_COIN,
    STATE_CHECK_BALANCE,
    STATE_DELIVER_BEVERAGE,
    STATE_ERROR,
    STATE_COUNT
    } state_name_t;

typedef enum {
    EVENT_START,
    EVENT_NEXT,
    EVENT_STOP,
    EVENT_ERROR
 } state_event_t;

typedef struct {
    state_name_t state;
    int error_count;
    void  (*log)(const char *msg);
} state_machine_t;


typedef struct {
    state_name_t (*on_entry)();
    state_name_t (*on_action)(state_event_t evt);
    state_name_t (*on_exit)();
    char *name;
} state_def_t;


state_name_t entry_IDLE();
state_name_t action_IDLE(state_event_t evt);
state_name_t next_IDLE();

state_name_t entry_INSERT_COIN();
state_name_t action_INSERT_COIN(state_event_t evt);
state_name_t next_INSERT_COIN();

void StateMachineFlow( state_def_t *state_table, state_machine_t *state_machine, state_event_t evt );


#endif //NUCLEOL476RG_STATEMACHINE_STATEMACHINE_H
