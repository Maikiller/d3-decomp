extern int dirty;
void sub_1401a3c50(int *self, int x)
{
    int old = self[7];
    self[7] = x;
    if (old != x) dirty = 1;
}
