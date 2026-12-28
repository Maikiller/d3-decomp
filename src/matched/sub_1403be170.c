typedef struct V V; typedef struct O { V *vt; } O;
struct V { void (*d)(O *, int); };
void sub_1403ac9b0(int); void sub_1404d2c00(int);
void sub_1403be170(char *a)
{
    O *o;
    sub_1403ac9b0(*(int *)(a + 0xb38));
    *(int *)(a + 0xb38) = -1;
    sub_1404d2c00(*(int *)(a + 0xb3c));
    *(int *)(a + 0xb3c) = -1;
    o = *(O **)(a + 0xb78);
    if (o) o->vt->d(o, 5);
    *(O **)(a + 0xb78) = 0;
}
