extern int dirty;
void sub_1401a3910(int *self, int x)
{
    int old = self[20];
    self[20] = x;
    if (old != x) dirty = 1;
}
