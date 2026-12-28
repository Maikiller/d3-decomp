extern int dirty;
void sub_1401a3cd0(int *self, int x)
{
    int old = self[2];
    self[2] = x;
    if (old != x) dirty = 1;
}
