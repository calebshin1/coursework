/**
 * Agent.h
 *
 * Header file for Agent module.
 *
 * @author  HARE Lab
 * @author  jLab
 * @version 1.0.1
 *
 * @date    5 May 2025
 */
#include <stdint.h>
#include <stdlib.h>

#include "Message.h"
#include "BattleBoats.h"
#include "Agent.h"
#include "BOARD.h"
#include "Negotiation.h"
#include "Field.h"
#include "Oled.h"

typedef struct
{
    AgentState state;
    uint8_t numTurns;
    Message message;
    NegotiationData A;
    NegotiationData Ahash;
    NegotiationData B;
    NegotiationData Bhash;
    Field ownField;
    Field oppField;
    GuessData att;
    GuessData def;
} agentData;

#define boatStateMask 0x0F

static agentData agent;
/*  PROTOTYPES  */

/** AgentInit()
 *
 * The Init() function for an Agent sets up everything necessary for an agent
 * before the game starts.  At a minimum, this requires:
 *   -setting the start state of the Agent SM.
 *   -setting turn counter to 0
 *
 * If you are using any other persistent data in Agent SM, that should be reset
 * as well.
 *
 * It is not advised to call srand() inside of AgentInit().
 */
void AgentInit(void)
{
    agent.state = AGENT_STATE_START;
    agent.numTurns = 0;
}

/** AgentRun(event)
 *
 * AgentRun() evolves the Agent state machine in response to an event.
 *
 * If the returned Message struct is a valid message (that is, not of type
 * MESSAGE_NONE), then it will be passed to the transmission module and sent via
 * UART. This is handled at the top level! AgentRun is ONLY responsible for
 * generating the Message struct, not for encoding or sending it.
 *
 * @param   event   The most recently detected event
 * @return  Message, a Message struct to send to the opponent.
 */
Message AgentRun(BB_Event event)
{
    switch (agent.state)
    { // turn order negotiation and end screen
    case AGENT_STATE_SETUP_BOATS:
        agent.message.type = MESSAGE_NONE;
        return agent.message;
    case AGENT_STATE_END_SCREEN:           // if end screen,
        agent.message.type = MESSAGE_NONE; // display message_none (no message to display)
        return agent.message;
    case AGENT_STATE_START:                      // if START
        if (event.type == BB_EVENT_START_BUTTON) // when type is start button,
        {
            agent.A = rand();                            //"Alice generates a random number A to send to Bob"
            agent.Ahash = NegotiationHash(agent.A);      // convert to beef hash (as per lab manual)
            FieldInit(&agent.ownField, &agent.oppField); // initialize fields
            FieldAIPlaceAllBoats(&agent.ownField);       // place boats
            agent.message.param0 = agent.Ahash;          // store the hash
            agent.state = AGENT_STATE_CHALLENGING;       // state change to challenging
            agent.message.type = MESSAGE_CHA;            // set message to CHA so transmission can send CHA in main
            return agent.message;                        // return the message
        }
        else if (event.type == BB_EVENT_CHA_RECEIVED) // when type is CHA
        {
            agent.B = rand();                            //"Bob generates a random number B to send to Alice"
            FieldInit(&agent.ownField, &agent.oppField); // initialize fields
            FieldAIPlaceAllBoats(&agent.ownField);       // place fields on B agent
            agent.state = AGENT_STATE_ACCEPTING;         // change state (to move on)
            agent.message.type = MESSAGE_ACC;            // set message to ACC so transmission can send ACC in main
            return agent.message;                        // return the message
        }
    case AGENT_STATE_CHALLENGING:                                  // if state challenging,
        if (event.type == BB_EVENT_ACC_RECEIVED)                   // ACC RECEIVED
        {                                                          // as per the lab manual, we must do the coin flip now
            if (NegotiateCoinFlip(agent.A, event.param0) == HEADS) // if the coin flip lands on heads,
            {
                agent.state = AGENT_STATE_WAITING_TO_SEND; // we win and get first turn, so wait to send
            }
            else if (NegotiateCoinFlip(agent.A, event.param1) == TAILS) // if the coin flip lands on tails,
            {
                agent.state = AGENT_STATE_DEFENDING; // we lose and do not get first turn, so wait for now
            }
            agent.message.type = MESSAGE_REV; // send rev
            return agent.message;
        }
    case AGENT_STATE_ACCEPTING:
        if (event.type == BB_EVENT_REV_RECEIVED) // if event is CHA_RECEIVED,
        {
            if (NegotiateCoinFlip(agent.B, event.param0) == HEADS) // and if agent B wins the coin flip,
            {
                agent.state = AGENT_STATE_DEFENDING; // we lost, so we must now defend
            }
            else if (NegotiateCoinFlip(agent.B, event.param1) == TAILS) // and if agent B loses the coin flip,
            {
                agent.state = AGENT_STATE_ATTACKING; // state set to ATTACK (we're attacking)
                FieldAIDecideGuess(&agent.oppField); // decide guess
                agent.message.type = MESSAGE_SHO;    // message set to SHO (as per lab manual)
            }
            else if (NegotiationVerify(agent.A, agent.B) == FALSE) // if we detect cheating!!
            {
                OLED_DrawString("XX CHEATING DETECTED XX\n");
                OLED_Update();
                agent.state = AGENT_STATE_END_SCREEN; // end screen, end game
                // somehow signal that cheating is detected
            }
        }
        return agent.message; // break from this case and return message
    // gameplay switch-case tree
    case AGENT_STATE_WAITING_TO_SEND:
        if (event.type == BB_EVENT_MESSAGE_SENT)
        {
            agent.numTurns++;
            FieldAIDecideGuess(&agent.oppField);
            agent.message.type = MESSAGE_SHO; // send SHO
            agent.state = AGENT_STATE_ATTACKING;
            return agent.message;
        }
    case AGENT_STATE_ATTACKING:
        if (event.type == BB_EVENT_RES_RECEIVED) // res received
        {
            FieldUpdateKnowledge(&agent.oppField, &agent.att);              // update the records for field
            if ((FieldGetBoatStates(&agent.oppField) & boatStateMask) == 0) // if there are no more boats remaining, with the bitfield masked down to 4 bits (what boat states are actually in)
            {
                OLED_DrawString("!! YOU WIN !!");
                OLED_Update();
                agent.state = AGENT_STATE_END_SCREEN; // end the game. you win!
            }
            else
            {
                agent.state = AGENT_STATE_DEFENDING; // continue the game, change "sides" in this turn
            }
        }
        return agent.message;
    case AGENT_STATE_DEFENDING:
        if (event.type == BB_EVENT_SHO_RECEIVED) // if event is sho received
        {
            agent.def.row = event.param0;                          // update coordinate data with current event coords
            agent.def.col = event.param1;                          // update coordinate data with current event coords
            FieldRegisterEnemyAttack(&agent.ownField, &agent.def); // update own field in the defending turn

            if ((FieldGetBoatStates(&agent.ownField) & boatStateMask) == 0) // if we have no more ships remaining, we've lost, so..
            {
                OLED_DrawString("XX YOU LOSE XX");
                OLED_Update();
                agent.state = AGENT_STATE_END_SCREEN;
            }
            else
            {
                agent.state = AGENT_STATE_WAITING_TO_SEND; // else the game continues, then we make our new state waiting..
            }

            agent.message.param0 = event.param0; // update coordinate data (again, into message) with current event coords
            agent.message.param1 = event.param1;
            agent.message.param2 = agent.def.result; // update data also with result of shot at this coordinate: hit or miss?

            return agent.message; // return messages
        }
    }
    return agent.message; // to avoid -Wreturn-type
}

/** AgentGetState()
 *
 * This function is very useful for testing AgentRun().
 *
 * @return  Returns the current state that AgentGetState() is in.
 */
AgentState AgentGetState(void)
{
    return agent.state;
}

/** AgentSetState(newState)
 *
 * This function is very useful for testing AgentRun().
 *
 * @param   newState    Force the agent into the state given by AgentState.
 */
void AgentSetState(AgentState newState)
{
    agent.state = newState;
}
