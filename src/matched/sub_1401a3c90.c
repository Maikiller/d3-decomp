extern int dirty;
void sub_1401a3c90(int *self, int x)
{
    int old = self[9];
    self[9] = x;
    if (old != x) dirty = 1;
}
