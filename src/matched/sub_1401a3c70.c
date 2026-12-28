extern int dirty;
void sub_1401a3c70(int *self, int x)
{
    int old = self[11];
    self[11] = x;
    if (old != x) dirty = 1;
}
