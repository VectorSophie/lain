/* Controller input: LIBPAD set-up, and the per-frame read of port 1's pad into one pad event a press. */
#include <sys/types.h>
#include <libetc.h>
#include <libpad.h>

#include "pad.h"

short gPadEvent;
short gSceneCommand;

short gLastPadEvent;

/* LIBPAD reserves 36 bytes per port. Buttons are active low, high byte of the
 * libetc.h PAD masks first. The four analog axes rest at 0x80. */
typedef struct {
    u_char status;
    u_char typeAndLength;
    u_char buttonsHi, buttonsLo;
    u_char rightX, rightY;
    u_char leftX, leftY;
    u_char payload[28];
} PadPacket;

static PadPacket sPadBuffer[2];

enum {
    PAD_TYPE_DIGITAL = 4,
    PAD_TYPE_ANALOG = 7,
    STICK_NEUTRAL_MIN = 0x50,
    STICK_NEUTRAL_MAX = 0xb0
};

void ReadPadDirection(void)
{
    unsigned int buttons = sPadBuffer[0].buttonsHi;

    if (!(buttons & (PADLup >> 8))) {
        if (!(buttons & (PADLleft >> 8))) {
            gPadEvent = PAD_EVENT_UP_LEFT;
        } else if (!(buttons & (PADLright >> 8))) {
            gPadEvent = PAD_EVENT_UP_RIGHT;
        } else {
            gPadEvent = PAD_EVENT_UP;
        }
    } else if (!(buttons & (PADLdown >> 8))) {
        if (!(buttons & (PADLleft >> 8))) {
            gPadEvent = PAD_EVENT_DOWN_LEFT;
        } else if (!(buttons & (PADLright >> 8))) {
            gPadEvent = PAD_EVENT_DOWN_RIGHT;
        } else {
            gPadEvent = PAD_EVENT_DOWN;
        }
    } else {
        if (!(buttons & (PADLleft >> 8))) {
            gPadEvent = PAD_EVENT_LEFT;
        } else if (!(buttons & (PADLright >> 8))) {
            gPadEvent = PAD_EVENT_RIGHT;
        }
    }
}

void ReadPadEvent(void)
{
    int padType;
    short previous;

    gPadEvent = PAD_EVENT_NONE;
    if ((unsigned int)PadGetState(0) >= PadStateFindCTP1) {
        padType = (unsigned int)sPadBuffer[0].typeAndLength >> 4;
        if (sPadBuffer[0].status == 0 && (padType == PAD_TYPE_DIGITAL || padType == PAD_TYPE_ANALOG)) {
            if (!(sPadBuffer[0].buttonsLo & PADRright)) {
                gPadEvent = PAD_EVENT_CIRCLE;
            } else if (!(sPadBuffer[0].buttonsLo & PADRdown)) {
                gPadEvent = PAD_EVENT_CROSS;
            } else if (!(sPadBuffer[0].buttonsHi & (PADstart >> 8))) {
                gPadEvent = PAD_EVENT_START;
            } else if (!(sPadBuffer[0].buttonsLo & PADRup) || !(sPadBuffer[0].buttonsHi & (PADselect >> 8))) {
                gPadEvent = PAD_EVENT_TRIANGLE;
            } else if (!(sPadBuffer[0].buttonsLo & PADRleft)) {
                gPadEvent = PAD_EVENT_SQUARE;
            } else if (!(sPadBuffer[0].buttonsLo & PADL1)) {
                gPadEvent = PAD_EVENT_L1;
            } else if (!(sPadBuffer[0].buttonsLo & PADL2)) {
                gPadEvent = PAD_EVENT_L2;
            } else if (!(sPadBuffer[0].buttonsLo & PADR1)) {
                gPadEvent = PAD_EVENT_R1;
            } else if (!(sPadBuffer[0].buttonsLo & PADR2)) {
                gPadEvent = PAD_EVENT_R2;
            } else if (padType == PAD_TYPE_ANALOG) {
                if (sPadBuffer[0].rightX < STICK_NEUTRAL_MIN) {
                    gPadEvent = PAD_EVENT_L1;
                } else if (sPadBuffer[0].rightX > STICK_NEUTRAL_MAX) {
                    gPadEvent = PAD_EVENT_R1;
                } else if (sPadBuffer[0].rightY < STICK_NEUTRAL_MIN) {
                    gPadEvent = PAD_EVENT_RIGHT_STICK_UP;
                } else if (sPadBuffer[0].rightY > STICK_NEUTRAL_MAX) {
                    gPadEvent = PAD_EVENT_RIGHT_STICK_DOWN;
                } else if (sPadBuffer[0].leftY < STICK_NEUTRAL_MIN) {
                    if (sPadBuffer[0].leftX < STICK_NEUTRAL_MIN) {
                        gPadEvent = PAD_EVENT_UP_LEFT;
                    } else if (sPadBuffer[0].leftX > STICK_NEUTRAL_MAX) {
                        gPadEvent = PAD_EVENT_UP_RIGHT;
                    } else {
                        gPadEvent = PAD_EVENT_UP;
                    }
                } else if (sPadBuffer[0].leftY > STICK_NEUTRAL_MAX) {
                    if (sPadBuffer[0].leftX < STICK_NEUTRAL_MIN) {
                        gPadEvent = PAD_EVENT_DOWN_LEFT;
                    } else if (sPadBuffer[0].leftX > STICK_NEUTRAL_MAX) {
                        gPadEvent = PAD_EVENT_DOWN_RIGHT;
                    } else {
                        gPadEvent = PAD_EVENT_DOWN;
                    }
                } else if (sPadBuffer[0].leftX < STICK_NEUTRAL_MIN) {
                    gPadEvent = PAD_EVENT_LEFT;
                } else if (sPadBuffer[0].leftX > STICK_NEUTRAL_MAX) {
                    gPadEvent = PAD_EVENT_RIGHT;
                } else {
                    ReadPadDirection();
                }
            } else {
                ReadPadDirection();
            }
        }
    }
    previous = gLastPadEvent;
    if (previous != PAD_EVENT_NONE && previous == gPadEvent) {
        gPadEvent = PAD_EVENT_NONE;
    } else {
        gLastPadEvent = gPadEvent;
    }
}

void InitPads(void)
{
    gPadEvent = PAD_EVENT_NONE;
    gLastPadEvent = PAD_EVENT_NONE;
    gSceneCommand = SCENE_CMD_NONE;
    PadInitDirect((u_char *)&sPadBuffer[0], (u_char *)&sPadBuffer[1]);
    PadStartCom();
}

/* Grid cursor storage defined in pad's .sbss; read and written by grid_menu and grid_scene. */
short gCursorCell;
short gCursorLevel;
