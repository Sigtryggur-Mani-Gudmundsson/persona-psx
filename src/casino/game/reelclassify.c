typedef unsigned char u8;

typedef struct {
    u8 rows[39];
    struct {
        u8 kind;
        u8 symbol;
        u8 matched[5];
    } diagonal;
} ReelResults;

extern ReelResults D_800A85F8;
/* Alternate view beginning at the selected symbol, followed by the five flags. */
extern u8 D_800A8620[];

void func_80087B08(u8 *symbols)
{
    int symbol, i;
    u8 count;

    D_800A85F8.diagonal.kind = 0;
    for (symbol = 0; symbol < 7; symbol++) {
        count = 0;
        for (i = 0; i < 5; i++) {
            D_800A8620[1 + i] = 0;
            if (symbol == (signed char)symbols[i]) {
                D_800A8620[1 + i] = 1;
                count++;
            }
        }
        if (count >= 3) {
            switch (count) {
            case 5:
                D_800A85F8.diagonal.kind = 5;
                D_800A85F8.diagonal.symbol = symbol;
                break;
            case 4:
                i = 0;
                D_800A85F8.diagonal.kind = 3;
                D_800A85F8.diagonal.symbol = symbol;
                for (; i < 5; i++) {
                    if (!D_800A8620[i + 1]) {
                        if (i == 2)
                            D_800A85F8.diagonal.kind = 4;
                        else
                            D_800A85F8.diagonal.matched[4 - i] = 0;
                        break;
                    }
                }
                break;
            case 3:
                if (D_800A8620[3] == 1) {
                    for (i = 0; i < 5; i++) {
                        if (i != 2 && D_800A8620[i + 1] == 1 &&
                            D_800A85F8.diagonal.matched[4 - i] == D_800A8620[i + 1]) {
                            D_800A85F8.diagonal.kind = 3;
                            D_800A85F8.diagonal.symbol = symbol;
                            break;
                        }
                    }
                }
                break;
            }
            return;
        }
    }
}
