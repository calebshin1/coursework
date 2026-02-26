/**
 * @file    Message.h
 *
 * Message module header file.
 *
 * @author  HARE Lab
 * @author  jLab
 * @version 1.0.1
 *
 * @date    26 Apr 2025
 */
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "BOARD.h"
#include "Message.h"

#include "BattleBoats.h"
typedef enum
{ // the state machine for Message Decode has three states. I will define them here and use them
    WAIT,
    RECORD_PAYLOAD,
    RECORD_CHECKSUM,
} DecodeMode;
DecodeMode state = WAIT;
static char decodePL[MESSAGE_MAX_PAYLOAD_LEN];
static char decodeCS[MESSAGE_CHECKSUM_LEN];
static int payIndex;
static int checksumIndex; // for cleanliness and efficiency in the state machine i'm also going to use some statics to help me out
/**
 * Given a payload string, calculate its checksum.
 *
 * @param   payload The string whose checksum we wish to calculate.
 * @return  The resulting 8-bit checksum.
 */
uint8_t Message_CalculateChecksum(const char *payload)
{
    uint8_t sum = 0;                            // counter, as an 8 bit result
    for (int i = 0; i < (strlen(payload)); i++) // for as long as the length of the payload, iterate through it bit by bit
    {
        sum ^= payload[i]; // XOR an individual bit into the sum/checksum
    }

    return sum;
}

/** Message_ParseMessage(*payload, *checksum_string, *message_event)
 *
 * ParseMessage() converts a message string into a BB_Event.  The payload and
 * checksum of a message are passed into ParseMessage(), and it modifies a
 * BB_Event struct in place to reflect the contents of the message.
 *
 * @param   payload         The payload of a message.
 * @param   checksum        The checksum (in string form) of  a message,
 *                              should be exactly 2 chars long, plus a null
 *                              char.
 * @param   message_event   A BB_Event which will be modified by this function.
 *                          If the message could be parsed successfully,
 *                              message_event's type will correspond to the
 *                              message type and its parameters will match the
 *                              message's data fields.
 *                          If the message could not be parsed, message_events
 *                              type will be BB_EVENT_ERROR.
 *
 * @return  STANDARD_ERROR if:
 *              the payload does not match the checksum,
 *              the checksum string is not two characters long, or
 *              the message does not match any message template;
 *          SUCCESS otherwise.
 *
 * @note    Please note!  sscanf() has a couple compiler bugs that make it an
 *          unreliable tool for implementing this function.
 */
int Message_ParseMessage(const char *payload, const char *checksum_string, BB_Event *message_event)
{
    if (strlen(checksum_string) != MESSAGE_CHECKSUM_LEN) // we need to start by ensuring that the checksum is actually only 2 char long
    {
        message_event->type = BB_EVENT_ERROR; // update the BB_event to have encountered an error
        return STANDARD_ERROR;                // throw the error, break from the function
    }

    uint8_t checksum = Message_CalculateChecksum(payload); // calculate checksum
    char csString[MESSAGE_CHECKSUM_LEN + 1];               // create a new empty string to store our calculated checksum, +1 for the null terminator
    sprintf(csString, "%02X", checksum);                   // format it into csString using sprintf, since i am lazy to do an actual bit conversion

    if (strcmp(csString, checksum_string) != 0) // using our two checksum strings, confirm if the sums are actually equivalent or not via strcmp
    {
        message_event->type = BB_EVENT_ERROR; // encountered error
        return STANDARD_ERROR;                // throw error
    }

    char *payPart = malloc(strlen(payload)); // tokenize the string to use for checking the various parts of the message, for now we will start by checking the first part
    strcpy(payPart, payload);
    char *token;
    token = strtok(payPart, ",\n ");

    if (strcmp(token, "CHA") == 0) // if we do find CHA
    {
        message_event->type = BB_EVENT_CHA_RECEIVED; // CHA received!
        token = strtok(NULL, "\n");                  // go to the remaining parts of the string
        message_event->param0 = atoi(token);         // since param0 is uint16, use atoi to save the token into param0
    }
    else if (strcmp(token, "ACC") == 0) // if we do find ACC
    {
        message_event->type = BB_EVENT_ACC_RECEIVED; // ACC received!
        token = strtok(NULL, "\n");                  // go to the remaining parts of the string
        message_event->param0 = atoi(token);         // since param0 is uint16, use atoi to save the token into param0
    }
    else if (strcmp(token, "REV") == 0) // if we do find REV
    {
        message_event->type = BB_EVENT_REV_RECEIVED; // REV received!
        token = strtok(NULL, "\n");                  // go to the remaining parts of the string
        message_event->param0 = atoi(token);         // since param0 is uint16, use atoi to save the token into param0
    }
    else if (strcmp(token, "SHO") == 0) // if we do find SHO
    {
        message_event->type = BB_EVENT_SHO_RECEIVED; // SHO received!
        token = strtok(NULL, "\n");                  // go to the remaining parts of the string
        message_event->param0 = atoi(token);         // since param0 is uint16, use atoi to save the token into param0

        token = strtok(NULL, "\n");          // go to the remaining parts of the string. Since SHO has more information than the previous messages, we must do this again
        message_event->param1 = atoi(token); // since param1 is uint16, use atoi to save the token into param1
    }
    else if (strcmp(token, "RES") == 0) // if we do find RES
    {
        message_event->type = BB_EVENT_SHO_RECEIVED; // RES received!
        token = strtok(NULL, "\n");                  // go to the remaining parts of the string
        message_event->param0 = atoi(token);         // since param0 is uint16, use atoi to save the token into param0

        token = strtok(NULL, "\n");          // go to the remaining parts of the string. Since RES has more information than the previous messages, we must also do this again
        message_event->param1 = atoi(token); // since param1 is uint16, use atoi to save the token into param1

        token = strtok(NULL, "\n");          // go to the remaining parts of the string. Since RES has more information than the previous messages, we must also do this again
        message_event->param2 = atoi(token); // since param2 is uint16, use atoi to save the token into param2
    }
    else
    {
        return STANDARD_ERROR; // if somehow we don't have any of the message types above, throw an error
    }
    free(payPart);  // release csString from the dynamic memory
    return SUCCESS; // if we don't reach the ELSE or any other error statements, we've finished parsemessage.
}

/** Message_Encode(*message_string, message_to_encode)
 *
 * Encodes the coordinate data for a guess into the string `message`. This
 * string must be big enough to contain all of the necessary data. The format is
 * specified in PAYLOAD_TEMPLATE_*, which is then wrapped within the message as
 * defined by MESSAGE_TEMPLATE.
 *
 * The final length of this message is then returned. There is no failure mode
 * for this function as there is no checking for NULL pointers.
 *
 * @param   message             The character array used for storing the output.
 *                                  Must be long enough to store the entire
 *                                  string, see MESSAGE_MAX_LEN.
 * @param   message_to_encode   A message to encode
 * @return  The length of the string stored into 'message_string'. Return 0 if
 *          message type is MESSAGE_NONE.
 */
int Message_Encode(char *message_string, Message message_to_encode)
{
    char payload[MESSAGE_MAX_PAYLOAD_LEN]; // set up empty string of predefined payload length
    switch (message_to_encode.type)
    {
    case (MESSAGE_CHA):
        sprintf(payload, PAYLOAD_TEMPLATE_CHA, message_to_encode.param0); // format param0 info into payload via payload template from mess.h
        break;
    case (MESSAGE_ACC):
        sprintf(payload, PAYLOAD_TEMPLATE_ACC, message_to_encode.param0); // format param0 info into payload via payload template from mess.h
        break;
    case (MESSAGE_REV):
        sprintf(payload, PAYLOAD_TEMPLATE_REV, message_to_encode.param0); // format param0 info into payload via payload template from mess.h
        break;
    case (MESSAGE_SHO):
        sprintf(payload, PAYLOAD_TEMPLATE_SHO, message_to_encode.param0, message_to_encode.param1); // format all info into payload via payload template from mess.h
        break;
    case (MESSAGE_RES):
        sprintf(payload, PAYLOAD_TEMPLATE_RES, message_to_encode.param0, message_to_encode.param1, message_to_encode.param2); // format all info into payload via payload template from mess.h
        break;
    case (MESSAGE_ERROR):
        return 0; // throw error if message_error
    case (MESSAGE_NONE):
        return 0; // if there's no message, no message to encode, so throw 0
    }

    uint8_t checksum = Message_CalculateChecksum(payload); // calculate the checksum from the payload derived from the switch tree
    char csString[MESSAGE_CHECKSUM_LEN + 1];               // create a new empty string to store our calculated checksum, +1 for the null terminator
    sprintf(csString, "%02X", checksum);                   // format it into csString using sprintf (this is the same logic as above from parsemessage)

    sprintf(message_string, "%c", '$'); // begin formatting string as per the NMEA0183 protocol in the lab manual
    strcat(message_string, payload);
    strcat(message_string, "*");
    strcat(message_string, csString);
    strcat(message_string, "\n"); // terminate with null, and we are done

    return strlen(message_string); // return the length of the correctly concatenated string
}

/** Message_Decode(char_in, *decoded_message_event)
 *
 * Message_Decode reads one character at a time.  If it detects a full NMEA
 * message, it translates that message into a BB_Event struct, which can be
 * passed to other services.
 *
 * @param   char_in         The next character in the NMEA0183 message to be
 *                              decoded.
 * @param   decoded_message A pointer to a message struct, used to "return" a
 *                              message:
 *                          If char_in is the last character of a valid message,
 *                              then decoded_message
 *                              should have the appropriate message type.
 *                          If char_in is the last character of an invalid
 *                              message,
 *                              then decoded_message should have an ERROR type.
 *                          otherwise, it should have type NO_EVENT.
 * @return  SUCCESS if no error was detected,
 *          STANDARD_ERROR if an error was detected.
 *
 * @note    ANY call to Message_Decode may modify decoded_message.
 * @todo    Make "returned" event variable name consistent.
 */
int Message_Decode(unsigned char char_in, BB_Event *decoded_message_event)
{
    switch (state)
    {
    case (WAIT):
        if (char_in == '$') // first char in NMEA?
        {
            payIndex = 0; // set indices to zero
            checksumIndex = 0;
            state = RECORD_PAYLOAD; // begin recording payload (start delimiter)
        }
        break;
    case (RECORD_PAYLOAD):
        if (payIndex > MESSAGE_MAX_PAYLOAD_LEN) // SM diagram: max payload length exceeded?
        {
            state = WAIT;
            return STANDARD_ERROR; // throw error, reset state
        }
        else
        {
            if (char_in == '\n') // SM diagram: if null?
            {
                decodePL[payIndex] = '\0'; // kill the decode
                state = WAIT;
                return STANDARD_ERROR; // throw error, reset state
            }
            else if (char_in == '$') // SM diagram: if $?
            {
                decodePL[payIndex] = '\0'; // kill the decode
                state = WAIT;
                return STANDARD_ERROR; // throw error, reset state
            }
            else if (char_in == '*') // checksum delimiter * found?
            {
                decodePL[payIndex++] = '\0';
                state = RECORD_CHECKSUM; // set state to record_checksum, and start recording!
            }
            decodePL[payIndex++] = char_in; // set payload string to the passed char
        }
        break;
    case (RECORD_CHECKSUM):
        if (checksumIndex > MESSAGE_CHECKSUM_LEN + 1) // as per state machine, if checksum length is incorrect, throw error
        {
            state = WAIT;
            return STANDARD_ERROR;
        }
        else
        {
            if ((char_in >= '0' && char_in <= '9') || (char_in >= 'A' && char_in <= 'F')) // as per state machine, if this is a hex characer (0-9, A-F)
            {
                decodeCS[checksumIndex++] = char_in; // record the character, continue
            }
            else if (char_in == '\n') // if we have reached end delimiter,
            {
                decodeCS[checksumIndex++] = '\0';                                               // terminate the decode
                if (Message_ParseMessage(decodePL, decodeCS, decoded_message_event) == SUCCESS) // and if our payload is valid + checksum matches payload, we have received a message!
                {
                    state = WAIT;
                }
            }
            else
            { // if any other character,
                state = WAIT;
                return STANDARD_ERROR; // throw error
            }
        }
        break;
    }
    return SUCCESS;
}