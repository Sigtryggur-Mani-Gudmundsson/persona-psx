#ifndef PERSONA_CASINO_BOUNCE_H
#define PERSONA_CASINO_BOUNCE_H

#include <decomp/types.h>

typedef struct CasinoBounce
{
    u8 pad00[0x70];
    double value70;
    double value78;
    u8 pad80[0x18];
    double value98;
    u8 padA0[0x10];
    double valueB0;
    double valueB8;
    double valueC0;
    u8 padC8[0x18];
    s8 mode;
    u8 damping;
    u8 inhibit;
} CasinoBounce;

void func_8009190C(CasinoBounce* value);
s16 func_8009199C(CasinoBounce* value);

#endif
