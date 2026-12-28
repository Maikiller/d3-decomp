extern int dirty;
void sub_1401a3d70(int *self, int x)
{
    int old = self[6];
    self[6] = x;
    if (old != x) dirty = 1;
}
