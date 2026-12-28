extern int dirty;
void sub_1401a3860(int *self, int x)
{
    bool changed = self[13] != x;
    self[13] = x;
    if (changed) dirty = 1;
}
