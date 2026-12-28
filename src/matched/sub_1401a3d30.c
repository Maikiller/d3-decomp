extern int dirty;
void sub_1401a3d30(int *self, int x)
{
    int old = self[3];
    self[3] = x;
    if (old != x) dirty = 1;
}
