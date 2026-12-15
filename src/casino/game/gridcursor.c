/* Persona 1 (JP) - move the 3 by 3 grid cursor one axis at a time. */
#include <persona/casino/casino.h>
#include <libsnd.h>

extern CasinoLayout *D_800A2BC8[];
extern void CasinoCursorStep(CasinoCursor *, u_char);
extern void CasinoTween(); /* (CasinoLayout *, int, short, short, short, short) */

void func_8008BB84(void)
{
    int prev_x, prev_y;
    short dx, dy;

    if (D_800A2BC8[56]->busy == 0) {
        CasinoCursorStep(&g_casino_cursor, 2);
        prev_x = (u_char)g_casino_cursor.prev_x;
        prev_y = (u_char)g_casino_cursor.prev_y;
        dx = (short)(g_casino_cursor.x - (s8)prev_x);
        dy = (short)(g_casino_cursor.y - (s8)prev_y);

        /* A wrap crosses two cells in one frame. An ordinary step takes eight. */
        if (dx) {
            SsSeqStop(g_casino_seqs[8]);
            SsSeqPlay(g_casino_seqs[8], 1, 1);
            if (dx == 2 || dx == -2)
                CasinoTween(D_800A2BC8[56], dx * 32, 0, 0, 0, 1);
            else
                CasinoTween(D_800A2BC8[56], dx * 32, 0, 0, 0, 8);
        }
        if (dy) {
            SsSeqStop(g_casino_seqs[8]);
            SsSeqPlay(g_casino_seqs[8], 1, 1);
            if (dy == 2 || dy == -2)
                CasinoTween(D_800A2BC8[56], 0, dy * 32, 0, 0, 1);
            else
                CasinoTween(D_800A2BC8[56], 0, dy * 32, 0, 0, 8);
        }
    }
}
