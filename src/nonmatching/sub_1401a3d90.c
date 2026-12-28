extern int dirty;
void sub_1401a3d90(int *self, int x)
{
    int old = self[14];
    self[14] = x;
    if (old != x) dirty = 1;
}
