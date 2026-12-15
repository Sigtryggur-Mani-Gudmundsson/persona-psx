/* Persona 1 (JP) - cycle the selected tile and toggle its palette. */
#include <persona/casino/casino.h>
#include <libsnd.h>

extern s8 D_800AF738[], D_800AF73C[];
extern s8 D_800AFC00[3][3];
extern u_short D_800A86FC[];
extern u_char *cell_objects[9][5] __asm__("D_800A2BC8+0x11E0");
extern s8 D_800A9424[3][3];
/* Reload the flag table after the sequence calls, as the overlay does. */
extern s8 grid_flags[3][3] __asm__("D_800A9424");
extern short grid_off __asm__("g_casino_seqs+8");
extern short grid_on __asm__("g_casino_seqs+10");
extern void func_8008B428(void);
extern void func_8008B870(short duration), func_8008B93C(short duration);
extern void CasinoQueueCluts(short first, short n, int clut);

static inline void UpdateGridMask(void)
{
    int row, col;
    s8 *start;

    D_800A86FC[0] = 0;
    for (row = 0; row < 3; row++) {
        start = D_800AFC00[row];
        for (col = 0; col < 3; col++)
            D_800A86FC[0] |= 1 << start[col];
    }
    if (D_800A86FC[0] != D_800A86FC[1]) {
        func_8008B428();
        D_800A86FC[1] = D_800A86FC[0];
    }
}

void func_8008B4A0(void)
{
    short *seq;
    u_char x = g_casino_cursor.x;
    u_char y = g_casino_cursor.y;

    if (D_800AF738[2]) {
        int row = (short)y * 3;
        u_char col = x;
        if (!cell_objects[row + col][0][0]) {
            SsSeqStop(g_casino_seqs[9]);
            SsSeqPlay(g_casino_seqs[9], 1, 1);
            D_800AFC00[(short)y][col] = (D_800AFC00[(short)y][col] + 1) % 9;
            func_8008B870(128);
            UpdateGridMask();
            D_800AF738[2] = 0;
        }
    }
    if (D_800AF73C[1]) {
        int row = (short)y * 3;
        u_char col = x;
        if (!cell_objects[row + col][0][0]) {
            SsSeqStop(g_casino_seqs[9]);
            SsSeqPlay(g_casino_seqs[9], 1, 1);
            D_800AFC00[(short)y][col] = (D_800AFC00[(short)y][col] - 1) % 9;
            if (D_800AFC00[(short)y][col] < 0)
                D_800AFC00[(short)y][col] = 8;
            func_8008B93C(128);
            UpdateGridMask();
            D_800AF73C[1] = 0;
        }
    }

    /* Palette flags are indexed by column first, unlike the tile numbers. */
    if (D_800AF738[3] || D_800AF73C[0]) {
        int col, line;

        seq = &grid_on;
        if (D_800A9424[(short)x][(short)y])
            seq = &grid_off;
        SsSeqStop(*seq);
        SsSeqPlay(*seq, 1, 1);
        col = x;
        line = y;
        grid_flags[col][line] = !grid_flags[col][line];
        CasinoQueueCluts((line * 3 + col) * 2 + 26, 2, ((grid_flags[col][line] | 8) << 6) | 0x7C24);
    }
    D_800AF73C[0] = 0;
    D_800AF738[3] = 0;
}
