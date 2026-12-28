extern int dirty;
void sub_1401a3df0(int *self, int x)
{
    int old = self[18];
    self[18] = x;
    if (old != x) dirty = 1;
}
