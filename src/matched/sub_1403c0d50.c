extern int sub_14019f6b0(void *p);
extern int sub_1401f2610(void *p, int n);
extern int sub_1401fa660(void *p, int a, int b, int c);
typedef struct { char pad[8]; int v; } Item;
typedef struct { char pad[0x28]; Item **items; } Tbl;
extern Tbl *sub_1401f9da0(void *p);

void sub_1403c0d50(char *self, int sel)
{
    int max = sub_1401f2610(self + 0xa60, sub_14019f6b0(self + 0xa60));
    long long idx;
    if (sel < 0)
        sel = 0;
    else if (sel > max)
        sel = max;
    *(int *)(self + 0xc90) = sel;
    idx = sub_1401fa660(self, sel, 0, 0);
    if ((int)idx != -1) {
        Item *it = sub_1401f9da0(self)->items[idx];
        *(int *)(self + 0xc90) = it->v;
    }
}
