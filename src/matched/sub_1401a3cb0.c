extern int dirty;
void sub_1401a3cb0(int *self, int x)
{
    int old = self[8];
    self[8] = x;
    if (old != x) dirty = 1;
}
