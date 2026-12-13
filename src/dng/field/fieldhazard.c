/* Persona 1 (JP) - floors that hurt.  DNG only.
 *   0x8006C2FC FieldDamageFloor
 *   0x8006C51C FieldPoisonFloor
 *
 * Every party member rolls against luck: a byte of rand() above two and a
 * half times the member's luck, and the floor takes effect on them. Neither
 * does anything while a step-limited effect is running or has just run out.
 * Any hit plays the floor's sound and flashes the field twice, with a shake.
 */
#include <decomp/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <rand.h>
#include <persona/common/char.h>
#include <persona/common/status.h>
#include <persona/dng/field.h>

#define PARTY_SLOTS 5
#define NO_MEMBER   0xFF

/* JP1 passes a soft-float double in two little-endian words. Keep the
   low word live across the sign test when widening the luck byte. */
typedef union {
    double             value;
    unsigned long long bits;
    struct {
        u_int lo;
        u_int hi;
    } word;
} FloorLuckValue;

extern double __adddf3(u_int lo, u_int hi, double correction);
extern double __muldf3(unsigned long long bits, double factor);

static inline double FloorLuckLimit(u_char luck)
{
    FloorLuckValue converted;
    signed char    s = (signed char)luck;
    u_int          low;

    converted.value = (double)s;
    low = converted.word.lo;
    if (s < 0) {
        converted.value = __adddf3(low, converted.word.hi, 256.0);
    }
    return __muldf3(converted.bits, 2.5);
}

/* Flashes the ambient light to (r, g, b) and back twice, shaking the view
   20, -40, 40, -20. */
#define FLASH(r, g, b)                                                         \
    {                                                                          \
        FieldNudge(1, 20);                                                  \
        GsSetAmbient(r, g, b);                                                 \
        FieldNudge(1, -40);                                                 \
        GsSetAmbient(0x1000, 0x1000, 0x1000);                                  \
        FieldNudge(1, 40);                                                  \
        GsSetAmbient(r, g, b);                                                 \
        FieldNudge(1, -20);                                                 \
        GsSetAmbient(0x1000, 0x1000, 0x1000);                                  \
    }

/* Takes hp / `div` from each member who fails the roll - never below 1, and
   with `div` 1, one hp from anyone above 1. */
void FieldDamageFloor(int div)
{
    int   i;
    int   hit;
    u_int m;
    Char *c;

    hit = 0;
    if (EFFECT_STEPS != 0 || g_effect_over != 0) {
        return;
    }
    for (i = 0; i < PARTY_SLOTS; i++) {
        m = g_party[i];
        if (m != NO_MEMBER) {
            c = &g_chars[m];
            if ((double)(rand() % 256) > FloorLuckLimit(c->stat[STAT_LUCK])) {
                hit = 1;
                if (div == 1 && c->hp != 1) {
                    c->hp--;
                } else {
                    c->hp -= c->hp / div;
                    if (c->hp <= 0) {
                        c->hp = 1;
                    }
                }
            }
        }
    }
    if (hit) {
        FieldPlayJingle(0x1B, 1);
        FLASH(0x1000, 0, 0);
    }
}

/* Poisons each member who fails the roll. */
void FieldPoisonFloor(void)
{
    int   i;
    int   hit;
    u_int m;
    Char *c;
    Char *base;

    hit = 0;
    if (EFFECT_STEPS != 0) {
        return;
    }
    base = g_chars;
    for (i = 0; i < PARTY_SLOTS; i++) {
        m = g_party[i];
        if (m != NO_MEMBER) {
            double roll = (double)(rand() % 256);

            c = (Char *)(m * sizeof(Char) + (u_int)base);
            if (roll > FloorLuckLimit(c->stat[STAT_LUCK])) {
                hit = 1;
                c->status = STATUS_POISON;
            }
        }
    }
    if (hit) {
        int cue = 0x1C;

        /* Keep the cue live across the flash store. The single-pass block
           and repeated assignment put its load in the hit test's delay slot. */
        do {
            g_hurt_flash = 0x80;
        } while (0);
        if (hit == 1) {
            cue = 0x1C;
        }
        FieldPlayJingle(cue, 1);
        FLASH(0, 0x1000, 0);
    }
}
