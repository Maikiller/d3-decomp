extern int dirty;
void sub_1401a3bf0(int *self, int x)
{
    int old = self[17];
    self[17] = x;
    if (old != x) dirty = 1;
}
