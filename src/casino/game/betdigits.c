/* Persona 1 (JP) - blackjack's seven three-digit payout rows. */
#include <persona/casino/casino.h>

/* Each cell update reloads the current layout in the original. */
extern CasinoLayout *volatile D_8009B574;
extern short D_80099DC0[];
extern void CasinoTexLayout(CasinoLayout *);

void func_8007E614(int input)
{
    short digits[3], total;
    short bet = input;
    u_char shown;
    int i, j;

    if ((short)input < 0) {
        bet = 1;
    }
    for (i = 0; i < 7; i++) {
        total = (short)((u_short)bet * (u_int)(u_short)D_80099DC0[i]);
        digits[0] = (short)(total % 1000) / 100;
        digits[1] = (short)(total % 100) / 10;
        digits[2] = total % 10;

        shown = 0;
        for (j = 0; j < 3; j++) {
            if (digits[j] == 0 && !shown) {
                D_8009B574->cells[i * 3 + j].on = 0;
                digits[j] = 14;
            } else {
                D_8009B574->cells[i * 3 + j].on = 1;
                shown = 1;
            }
            D_8009B574->tex_idx[i * 3 + j] = digits[j];
        }

        /* Use the three special tiles for the first row at a bet of ten.
           The volatile middle store keeps the last layout read after it. */
        if (bet == 10 && i == 0) {
            D_8009B574->tex_idx[0] = 11;
            ((volatile short *)D_8009B574->tex_idx)[1] = 12;
            D_8009B574->tex_idx[2] = 13;
        }
    }
    CasinoTexLayout(D_8009B574);
}
