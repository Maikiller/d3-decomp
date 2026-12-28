extern int dirty;
void sub_1401a3d10(int *self, int x)
{
    int old = self[9];
    self[9] = x;
    if (x != old) dirty = 1;
}
