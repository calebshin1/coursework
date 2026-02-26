#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "BOARD.h"
#include "Buttons.h"
#include "Oled.h"
#include "BattleBoats.h"
#include "Agent.h"
#include "Negotiation.h"
#include "Message.h"
#include "Field.h"

int main()
{
    BB_Event test;
    AgentInit();
    BOARD_Init();
    OLED_Init();
    test.type = BB_EVENT_START_BUTTON; // manually start the game
    Message mess = AgentRun(test);
    printf("TEST HARNESS START\n");

    if (mess.type == MESSAGE_CHA)
    {
        printf("success");
    }
    else
    {
        printf("fail: message type is not CHA");
    }

    test.type = BB_EVENT_ACC_RECEIVED; // check to see if ACC_received works (this will also start the gameplay process)
    mess = AgentRun(test);

    if (mess.type == MESSAGE_REV)
    {
        printf("success");
    }
    else
    {
        printf("fail: message type is not REV");
    }

    AgentState state = AgentGetState();
    if (state == AGENT_STATE_WAITING_TO_SEND) // we're attacking
    {
        test.type = BB_EVENT_RES_RECEIVED; // manually make RES_received
        mess = AgentRun(test);             // run it to make a guess. at this point check params 0 and 1 to see if they have populated with the values for coords
    }
    else
    {                                      // we're defending
        test.type = BB_EVENT_SHO_RECEIVED; // manually make SHO_received to go down this branch of the tree
        mess = AgentRun(test);             // manually run this. at this point, check params 0 and 1 to see if they have different values

        test.type = BB_EVENT_MESSAGE_SENT; // manually make message_sent to go down the gameplay tree and become an attacker
        mess = AgentRun(test);             // manually run. at this point, check params 0 and 1 to see if they have different values
        test.type = BB_EVENT_RES_RECEIVED; // manually make RES_received to continue playing the game (now we will become defenders)
    }
}