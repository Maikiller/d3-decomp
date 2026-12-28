extern void sub_14027cd60(unsigned *);
extern unsigned * g_1416f5250;

void sub_140275270(unsigned *self)
{
    if (self[0] && g_1416f5250[8] - self[0] > self[1]) {
        self[0] = 0;
        *(__int64 *)(self + 2) = 0;
        sub_14027cd60(self);
    }
}
