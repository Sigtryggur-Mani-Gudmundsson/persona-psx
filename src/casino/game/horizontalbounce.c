#include <persona/casino/bounce.h>

typedef union {
    double value;
    unsigned long long bits;
    struct {
        u_int lo;
        u_int hi;
    } word;
} CasinoBounceFloat;

/* These forms pass the same double bits in the same registers as the JP1
   soft-float calls. The separate words preserve the original delay slots. */
extern int CompareSpeedToZero(u_int lo, u_int hi, double zero) __asm__("__gedf2");
extern double NegateSpeed(unsigned long long bits) __asm__("__negdf2");
extern int CompareSpeedToLimit(u_int lo, u_int hi, unsigned long long limit) __asm__("__ledf2");

s16 func_8009199C(CasinoBounce *value)
{
    s32 position;
    CasinoBounceFloat speed;
    CasinoBounceFloat limit;

    value->value70 = 0.1 * value->valueB8 + value->value70;
    position = value->value70;
    speed.value = (s32)value->valueB8;
    if (CompareSpeedToZero(speed.word.lo, speed.word.hi, 0.0) < 0)
    {
        speed.value = NegateSpeed(speed.bits);
    }
    limit.value = 20.0;
    if (CompareSpeedToLimit(speed.word.lo, speed.word.hi, limit.bits) <= 0)
    {
        value->inhibit = 1;
        value->valueC0 = 0.0;
        value->valueB0 = 0.0;
        value->valueB8 = 0.0;
    }
    if (value->damping != 0)
    {
        value->valueB8 = 0.977 * value->valueB8;
    }
    return position;
}
