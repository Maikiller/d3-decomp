extern int dirty;
void sub_1401a3e10(int *self, int x)
{
    int old = self[12];
    self[12] = x;
    if (old != x) dirty = 1;
}
