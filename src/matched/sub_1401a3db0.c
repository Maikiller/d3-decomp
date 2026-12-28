extern int dirty;
void sub_1401a3db0(int *self, int x)
{
    int old = self[12];
    self[12] = x;
    if (x != old) dirty = 1;
}
