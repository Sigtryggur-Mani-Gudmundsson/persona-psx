/* Persona JP1: present winning reel lines and carry matching highlights forward. */
#include <decomp/types.h>

extern u8  D_800AF9E4[], D_800AF9E8[];
extern s8  D_800A85F8[];
extern s16 D_8009E8E8[][6], D_80099A38[];
extern s16 g_casino_seqs[], g_casino_vab;
extern int g_casino_win;

/* Byte views of the casino workspace. The line state starts at +0x1B0. */
extern u8  reel_workspace[] __asm__("D_800AF834");
extern s16 award_timer __asm__("D_800AF834+218");
extern u8  award_row __asm__("D_800AF9E4+0");

extern void           CasinoPlaySeq(short*, unsigned int, short);
extern void           CasinoQueueCluts(short, short, int), CasinoSpritesSetOn(short, short, int);
extern unsigned short GetClut(short, short);
extern void           func_80084D50(s8, u8), func_80084E4C(s8, u8, s8);
extern void           func_80084FC4(s8, int), func_80085090(s8, int);

void func_80084584(void)
{
    u8   changes;
    s16* ticks;

    /* func_80083BFC starts at phase 1. Phase 5 runs only on a winning line
     * below the limit. It computes changes before any phase 6 dispatch in this
     * same call, so the mask never has to survive between frames. */
dispatch:
    switch (D_800AF9E4[3])
    {
        case 6:
            switch (changes)
            {
                case 1:
                    func_80085090((s8)D_800AF9E4[0], 0);
                    break;
                case 2:
                    func_80084FC4((s8)D_800AF9E4[0], 0);
                    break;
                case 3:
                    func_80085090((s8)D_800AF9E4[0], 0);
                    func_80084FC4((s8)D_800AF9E4[0], 0);
                    break;
            }
            {
                s8  rank;
                int count;
                int group, entry;
                rank  = D_800A85F8[13 + D_800AF9E4[0]];
                count = D_800A85F8[D_800AF9E4[0]];
                group = (rank * 3) * 8;
                entry = count * 4 + 196;
                CasinoQueueCluts(group + entry, 4, 0x7C25);
            }
            {
                s8  count;
                int rank;
                int group, entry;
                count = D_800A85F8[D_800AF9E4[0]];
                rank  = D_800A85F8[13 + D_800AF9E4[0]];
                group = (count - 3) * 8;
                entry = rank + 161;
                CasinoQueueCluts(group + entry, 1, 0x7D65);
            }
            D_800AF9E4[3] = 7;
            return;
        case 1:
            if (D_800AF9E4[0] < D_800AF9E4[2])
            {
                if (D_800A85F8[D_800AF9E4[0]] > 0)
                {
                    D_800AF9E4[3] = 2;
                }
                else
                {
                    D_800AF9E4[3] = 3;
                }
                goto dispatch;
            }
        default:
            return;
        case 2:
            /* Each successive win uses the next sound in this sequence. */
            switch (D_800AF9E8[4])
            {
                case 0:
                    CasinoPlaySeq(g_casino_seqs, 0x125BD4, g_casino_vab);
                    break;
                case 1:
                    CasinoPlaySeq(g_casino_seqs, 0x125D00, g_casino_vab);
                    break;
                case 2:
                    CasinoPlaySeq(g_casino_seqs, 0x125D3C, g_casino_vab);
                    break;
                case 3:
                    CasinoPlaySeq(g_casino_seqs, 0x125D78, g_casino_vab);
                    break;
                case 4:
                    CasinoPlaySeq(g_casino_seqs, 0x125DB4, g_casino_vab);
                    break;
                case 5:
                    CasinoPlaySeq(g_casino_seqs, 0x125DF0, g_casino_vab);
                    break;
                case 6:
                    CasinoPlaySeq(g_casino_seqs, 0x125E2C, g_casino_vab);
                    break;
                case 7:
                    CasinoPlaySeq(g_casino_seqs, 0x125E68, g_casino_vab);
                    break;
                case 8:
                    CasinoPlaySeq(g_casino_seqs, 0x125EA4, g_casino_vab);
                    break;
                case 9:
                    CasinoPlaySeq(g_casino_seqs, 0x125C10, g_casino_vab);
                    break;
                case 10:
                    CasinoPlaySeq(g_casino_seqs, 0x125C4C, g_casino_vab);
                    break;
                case 11:
                    CasinoPlaySeq(g_casino_seqs, 0x125C88, g_casino_vab);
                    break;
                case 12:
                    CasinoPlaySeq(g_casino_seqs, 0x125CC4, g_casino_vab);
                    break;
            }
            D_800AF9E8[4]++;
            g_casino_win += D_8009E8E8[D_800A85F8[13 + award_row]][D_800A85F8[award_row] - 3];
            {
                unsigned row = award_row;
                s8       offset;
                if (row < 4)
                    offset = 0;
                else
                    offset = ((row >> 1) + 2 - award_row);
                func_80084D50((s8)(offset + D_800AF9E4[0]), 1);
            }
            CasinoSpritesSetOn(0x219, 0x15, 0);
            {
                int row = D_800AF9E4[0];
                if (((u8*)D_800A85F8)[26 + row])
                {
                    if (!(row & 1))
                        func_80084E4C((s8)(D_800AF9E4[0] + 1), 1, -1);
                    else
                        func_80084E4C((s8)(D_800AF9E4[0] - 1), 1, 1);
                }
                else
                {
                    func_80084E4C((s8)D_800AF9E4[0], 1, 0);
                }
            }
            {
                s8  rank;
                int count;
                int group, entry;
                int color;
                color = GetClut(D_80099A38[4], D_80099A38[5]);
                rank  = D_800A85F8[13 + D_800AF9E4[0]];
                count = D_800A85F8[D_800AF9E4[0]];
                group = (rank * 3) * 8;
                entry = count * 4 + 196;
                CasinoQueueCluts(group + entry, 4, color);
            }
            {
                s8  count;
                int rank;
                int group, entry;
                count = D_800A85F8[D_800AF9E4[0]];
                rank  = D_800A85F8[13 + D_800AF9E4[0]];
                group = (count - 3) * 8;
                entry = rank + 161;
                CasinoQueueCluts(group + entry, 1, 0x7DA5);
            }
            if (D_800AF9E4[4] != D_800A85F8[D_800AF9E4[0]])
            {
                func_80084FC4((s8)D_800AF9E4[0], 1);
            }
            if (D_800AF9E4[5] != D_800A85F8[13 + D_800AF9E4[0]])
            {
                func_80085090((s8)D_800AF9E4[0], 1);
            }
            {
                D_800AF9E4[4] = D_800A85F8[D_800AF9E4[0]];
                D_800AF9E4[5] = D_800A85F8[13 + D_800AF9E4[0]];
                award_timer   = 0;
                D_800AF9E4[3] = 5;
            }
            return;
        case 3:
        {
            u8*      line = D_800AF9E4;
            unsigned row  = line[0];
            s8       offset;
            if (row < 4)
                offset = 0;
            else
                offset = ((row >> 1) + 2 - *line);
            func_80084D50((s8)(offset + D_800AF9E4[0]), 0);
        }
            D_800AF9E4[3] = 1;
            D_800AF9E4[0]++;
            goto dispatch;
        case 5:
            ticks = (s16*)(reel_workspace + 0xDA);
            if (*ticks >= 181)
            {

                /* D_800A85F8 holds counts, ranks and reversal flags in groups of 13.
                 * Look ahead to the next winning line, keeping unchanged palettes. */
                {
                    int i = award_row;
                    u8* line_limit;
                    D_800AF9E4[3] = 6;
                    if (i < D_800AF9E4[2])
                    {
                        u8 limit;
                        line_limit = (u8*)ticks + (0x1B2 - 0xDA);
                        limit      = line_limit[0];
                        do
                        {
                            s8 matches = D_800A85F8[i + 1];
                            changes    = 3;
                            if (matches > 0)
                            {
                                if (i != line_limit[0] - 1)
                                {
                                    int current = line_limit[-2];
                                    changes     = D_800A85F8[i + 14] != D_800A85F8[current + 13];
                                    if (matches != D_800A85F8[current])
                                        changes |= 2;
                                }
                                break;
                            }
                        } while (++i < limit);
                    }
                }
                {
                    u8*      line = D_800AF9E4;
                    unsigned row  = line[0];
                    s8       offset;
                    if (row < 4)
                        offset = 0;
                    else
                        offset = ((row >> 1) + 2 - *line);
                    func_80084D50((s8)(offset + D_800AF9E4[0]), 0);
                }
                if (!changes)
                {
                    D_800AF9E4[3] = 7;
                }
                goto dispatch;
            }
            (*ticks)++;
            return;
        case 7:
        {
            u8*      line = D_800AF9E4;
            unsigned row  = line[0];
            s8       offset;
            if (row < 4)
                offset = 0;
            else
                offset = ((row >> 1) + 2 - *line);
            func_80084D50((s8)(offset + D_800AF9E4[0]), 0);
        }
            D_800AF9E4[3] = 1;
            D_800AF9E4[0]++;
            break;
    }
}