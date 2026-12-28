extern int dirty;
void sub_1401a3d50(int *self, int x)
{
    int old = self[4];
    self[4] = x;
    if (old != x) dirty = 1;
}
