extern int dirty;
void sub_1401a3880(int *self, int x)
{
    int changed = self[19] != x;
    self[19] = x;
    if (changed) dirty = 1;
}
