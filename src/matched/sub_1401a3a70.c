extern int dirty;
void sub_1401a3a70(int *self, int x)
{
    bool changed = x != self[4];
    self[4] = x;
    if (changed) dirty = 1;
}
