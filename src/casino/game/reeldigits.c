/* Persona 1 (JP) - four digits per entry of the reels' 7 by 6 table. */
#include <persona/casino/casino.h>

extern CasinoLayout *D_800A0CF0[];
extern void CasinoSpritesSetOn(); /* (short first, short n, int on) */
extern void CasinoTexLayout(CasinoLayout *);

void func_80087C98(void *data)
{
    short digits[4];
    int row;
    short *first;
    int offset;
    u_short *values;
    CasinoLayout **layout;

    row = 0;
    first = digits;
    offset = 0;
    values = data;
    layout = D_800A0CF0;

    /* The labelled blocks keep GCC 2.6 from hoisting the divisors out
       of the column loop and spilling three extra words per frame. */
next_row:
    do {
        int column = 0, base = 208;
        u_short *value = values;

    next_column:
        do {
            short low4, low3, low2;
            int n = (short)*value;
            u_char shown;
            short *digit;
            int i, slot, id;

            shown = 0;
            i = 0;
            slot = column * 4;
            digit = first;
            id = offset + base;
            low4 = n % 10000;
            digits[0] = low4 / 1000;
            low3 = n % 1000;
            digits[1] = low3 / 100;
            low2 = n % 100;
            digits[2] = low2 / 10;
            digits[3] = n % 10;
            do {
                if (*digit == 0 && !shown) {
                    CasinoSpritesSetOn(id, 1, 0);
                    *digit = 0;
                } else {
                    CasinoSpritesSetOn(id, 1, 1);
                    shown = 1;
                }
                layout[0]->tex_idx[slot + i] = (u_short)*digit;
                digit++;
                id++;
                i++;
            } while (i < 4);
            base += 4;
            column++;
            value++;
            if (column < 6) {
                goto next_column;
            }
        } while (0);

        CasinoTexLayout(layout[0]);
        offset += 24;
        values += 6;
        row++;
        layout += 2;
        if (row < 7) {
            goto next_row;
        }
    } while (0);
}
