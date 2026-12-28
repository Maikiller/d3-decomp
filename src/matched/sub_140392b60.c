typedef struct C { void (**vt)(struct C *, void *); } C;
typedef struct { char b[0x34]; } It;
typedef struct { char p0[0x78]; C **arr; int f80, f84; It items[16]; } O;
void f(O *o)
{
    int i;
    if (o->f80 == 0 && o->f84 == 0) {
        if (o->arr) {
            for (i = 0; i < 16; i++)
                o->arr[i]->vt[7](o->arr[i], &o->items[i]);
            o->arr[24]->vt[7](o->arr[24], (char *)o + 0x488);
            o->arr[26]->vt[7](o->arr[26], (char *)o + 0x4c0);
            o->arr[28]->vt[7](o->arr[28], (char *)o + 0x504);
        }
        o->f84 = 1;
    }
}
