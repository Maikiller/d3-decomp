extern int dirty;
void sub_1401a3c10(int *self, int x)
{
    int old = self[16];
    self[16] = x;
    if (old != x) dirty = 1;
}
