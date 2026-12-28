extern int dirty;
void sub_1401a38a0(int *self, int x)
{
    int changed = self[21] != x;
    self[21] = x;
    if (changed) dirty = 1;
}
