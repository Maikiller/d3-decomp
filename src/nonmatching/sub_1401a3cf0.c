extern int dirty;
void sub_1401a3cf0(int *self, int x)
{
    int old = self[5];
    self[5] = x;
    if (old != x) dirty = 1;
}
