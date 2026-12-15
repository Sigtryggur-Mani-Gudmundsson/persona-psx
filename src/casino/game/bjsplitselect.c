/* Selects the active blackjack hand after splitting and updates the hand fades. */
#include <decomp/types.h>

#define HAND_RESOLVED 0x71

extern u_char D_800A8768[2], D_800A8678[2], D_800A8674;
extern u_char D_800B09F4[], g_bj_natural[], g_bj_play_step, g_casino_bet;
extern int g_casino_timer;

extern void func_8007F668(u_char mode);
extern void func_8007F7E8(u_char mode);

void func_8007B744(void)
{
    if (D_800A8768[0] == HAND_RESOLVED &&
        D_800A8768[1] == HAND_RESOLVED) {
        if (D_800A8678[1] == 1) {
            func_8007F668(2);
        }
        if ((g_bj_natural[0] == 1 || g_bj_natural[0] == 2) &&
            D_800A8678[0] == 1) {
            func_8007F7E8(2);
        }
        g_bj_play_step = 42;
    } else {
        int state;
        int code = D_800A8768[0];

        /* The all-ones mask keeps the tag distinct through register allocation. */
        if (code == ((code | ~code) & HAND_RESOLVED)) {
            state = D_800A8678[0];
            D_800A8674 = 1;
            g_bj_play_step = 44;
            if (state == 1) {
                func_8007F7E8(2);
            }
            if (D_800A8678[1] == 2) {
                func_8007F668(1);
            }
            g_casino_bet = D_800B09F4[D_800A8674];
        } else {
            g_bj_play_step = 44;
            D_800A8674 = 0;
            if (D_800A8678[1] == 1) {
                func_8007F668(2);
            }
        }
    }
    g_casino_timer = -1;
}
