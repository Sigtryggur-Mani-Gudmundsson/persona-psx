/* Persona 1 (JP) - what runs down as a round ends.  BTLP only.
 *   0x80096510 BtlCountDownRound
 *
 * Every fighter on both sides has its turn-long flags dropped and each of its
 * timers counted down by one round, and whatever a timer was holding up is
 * let go of when it runs out:
 *
 * - the two conditions at BTL_ACTOR_TIMED_A and _B, each with a counter of its
 *   own, and the ward at BTL_ACTOR_WARDS with `ward_turns`;
 * - `unkDE`, which only lasts the round and takes attribute bit 0x40 with it;
 * - a lasting ailment, which is not lifted outright when `ail_turns` runs out
 *   but stepped down a level and given two more turns - it is only once the
 *   level is already at nought that the ailment goes;
 * - the cloak at BTL_STATUS_LIFTED, which is let go of the moment its turns
 *   are up, level or not.
 *
 * Poison, sickness, the puppet string, the counter and the wolf do not wear
 * off by themselves. Last of all the two rounds-long bans on fleeing are
 * counted down as well.
 */
#include <decomp/types.h>
#include <persona/btlp/actor.h>
#include <persona/btlp/round.h>

/* The flags that only ever last the turn they were set in. */
#define ROUND_FLAGS (0x20000000 | BTL_ACTOR_5E | BTL_ACTOR_5D)

/* What an ailment that has stepped down a level is given to run. */
#define ROUND_AIL_TURNS 2

extern BtlActor g_btl_enemies[];

/* The countdown walks the flags, first timer and final per-round byte
   separately. The other timers use a byte offset into the same table. */
#define SLOT_AT(table, offset) ((BtlActor *)((offset) + (u_long)(table)))
#define ROUND_ACTOR(mark) ((BtlActor *)((mark) - (u_long)&((BtlActor *)0)->unkD3))

void BtlCountDownRound(void)
{
    long      next = (long)g_btl_actors;
    int       status;
    BtlActor *base;
    u_long    offset;
    u_char   *mark;
    u_long   *flags;
    BtlActor *cur;

    /* The table address and the decremented timers share one temporary. */
    base = (BtlActor *)next;
    mark = &base->unkD3;
    flags = &base->flags;
    offset = 0;
    cur = base;

again:
    *flags &= ~ROUND_FLAGS;
    if (*flags & BTL_ACTOR_TIMED_A) {
        cur->timed_a = SLOT_AT(g_btl_actors, offset)->timed_a - 1;
        if (cur->timed_a <= 0) {
            *flags &= ~BTL_ACTOR_TIMED_A;
        }
    }
    if (*flags & BTL_ACTOR_TIMED_B) {
        SLOT_AT(base, offset)->timed_b = SLOT_AT(g_btl_actors, offset)->timed_b - 1;
        if (SLOT_AT(base, offset)->timed_b <= 0) {
            SLOT_AT(g_btl_actors, offset)->flags &= ~BTL_ACTOR_TIMED_B;
        }
    }
    if (*flags & BTL_ACTOR_WARDS) {
        SLOT_AT(base, offset)->ward_turns = SLOT_AT(g_btl_actors, offset)->ward_turns - 1;
        if (SLOT_AT(base, offset)->ward_turns <= 0) {
            SLOT_AT(g_btl_actors, offset)->flags &= ~BTL_ACTOR_WARDS;
        }
    }
    if (ROUND_ACTOR(mark)->unkDE != 0) {
        ROUND_ACTOR(mark)->unkDE = 0;
        ROUND_ACTOR(mark)->flags &= ~BTL_ACTOR_5C;
    }

    status = ROUND_ACTOR(mark)->c.status;
    if ((status >= 1 && status <= 12) || status == 0x15 || status == 0x16
        || status == 0xE || status == 0xF) {
        next = ROUND_ACTOR(mark)->ail_turns - 1;
        ROUND_ACTOR(mark)->ail_turns = next;
        if ((signed char)next <= 0) {
            next = ROUND_ACTOR(mark)->c.ail_level - 1;
            ROUND_ACTOR(mark)->c.ail_level = next;
            if ((signed char)next < 0) {
                ROUND_ACTOR(mark)->c.status = 0;
                ROUND_ACTOR(mark)->c.ail_level = 0;
            } else {
                ROUND_ACTOR(mark)->ail_turns = ROUND_AIL_TURNS;
            }
        }
    }
    if ((signed char)ROUND_ACTOR(mark)->c.status == BTL_STATUS_LIFTED) {
        next = ROUND_ACTOR(mark)->ail_turns - 1;
        ROUND_ACTOR(mark)->ail_turns = next;
        if ((signed char)next <= 0) {
            ROUND_ACTOR(mark)->c.status = 0;
            ROUND_ACTOR(mark)->c.ail_level = 0;
        }
    }
    *mark = 0;
    flags = (u_long *)((u_char *)flags + sizeof(BtlActor));
    offset += sizeof(BtlActor);
    cur++;
    mark += sizeof(BtlActor);
    if ((long)flags < (long)&g_btl_enemies[BTL_ENEMIES].flags) {
        goto again;
    }

    if (g_btl_party_no_flee != 0) {
        g_btl_party_no_flee--;
    }
    if (g_btl_no_flee != 0) {
        g_btl_no_flee--;
    }
}
