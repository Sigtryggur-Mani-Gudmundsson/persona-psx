/* Persona 1 (JP) - apply an operation over an inclusive 16-bit range. */
#include <persona/casino/casino.h>

extern int CasinoItemSlot(int id);
extern void func_8008CFC0(int item);

void func_8008CF68(u_short first, u_short last)
{
    for (; first <= last; first++) {
        func_8008CFC0(first);
    }
}

/* Matching stacks stop growing at 99. Preserve any higher count already
   in the bag. The comparison uses the low half of the extracted count. */
static inline unsigned RewardCount(unsigned raw, int same)
{
    unsigned check;
    unsigned result = raw;

    if (same) {
        do {
            check = raw & 0xFFFF;
            result = (u_short)raw;
            if (check >= 99) {
                break;
            }
            result = raw + 1;
        } while (0);
        return result;
    }
    return 1;
}

/* The game uses the returned slot directly, even on a full bag. */
void func_8008CFC0(int item)
{
    int      id = item & 0xFFFF;
    int      slot = CasinoItemSlot(id);
    u_short *entry = &g_items[slot];
    u_int    packed = *entry;
    u_int    original = packed >> 9;
    u_short  count;

    count = RewardCount(original, (packed & 0x1FF) == id);
    *entry = (item & 0x1FF) | (count << 9);
}
