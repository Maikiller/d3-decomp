extern int dirty;
void sub_1401a3c30(int *self, int x)
{
    int old = self[10];
    self[10] = x;
    if (old != x) dirty = 1;
}
