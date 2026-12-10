
#include "LED.h"
#include "protocolHandler.h"

static const uint8_t binaryArray[] =
{
    1, 0, 1, 1, 1, 0, 0, 0, 1,
    0, 0, 1, 0, 0, 0, 0, 1, 1
};

enum ProtocolState
{
    PROTOCOL_IDLE,
    START_BURST_TASK,
    WAIT_START_BURST,
    SEND_BIT,
    WAIT_BIT,
    STOP_BURST_TASK,
    WAIT_STOP_BURST,
    PROTOCOL_DONE,
};

static ProtocolState protocolState = PROTOCOL_IDLE;

static uint8_t currentBit = 0;
static const uint8_t protocolLength = sizeof(binaryArray) / sizeof(binaryArray[0]);

static uint8_t currentBitValue = 0;

void startProtocol()
{
    if (protocolState != PROTOCOL_IDLE &&
        protocolState != PROTOCOL_DONE)
    {
        return;
    }

    if (getProtocolBusy())
        return;

    currentBit = 0;

    protocolState = START_BURST_TASK;
}


void sendProtocol()
{
    switch (protocolState)
    {
        case PROTOCOL_IDLE:
            break;


        case START_BURST_TASK:

            startBurst();

            protocolState = WAIT_START_BURST;

            break;


        case WAIT_START_BURST:

            // Continue updating the start burst
            startBurst();

            if (!getProtocolBusy())
            {
                protocolState = SEND_BIT;
            }

            break;


        case SEND_BIT:

            if (currentBit >= protocolLength)
            {
                protocolState = STOP_BURST_TASK;
                break;
            }

            currentBitValue = binaryArray[currentBit];

            if (currentBitValue == 1)
            {
                sendOne();
            }
            else
            {
                sendZero();
            }

            protocolState = WAIT_BIT;

            break;


        case WAIT_BIT:

            // Continue updating the current bit
            if (currentBitValue == 1)
            {
                sendOne();
            }
            else
            {
                sendZero();
            }

            if (!getProtocolBusy())
            {
                currentBit++;

                protocolState = SEND_BIT;
            }

            break;
        
        case STOP_BURST_TASK:

            // Start the stop burst
            sendStopBurst();
            protocolState = WAIT_STOP_BURST;
            break;
        
        case WAIT_STOP_BURST:
            // Continue updating the stop burst
            sendStopBurst();

            if (!getProtocolBusy())
            {
                protocolState = PROTOCOL_DONE;
            }

            break;

        case PROTOCOL_DONE:
            break;
    }
}
