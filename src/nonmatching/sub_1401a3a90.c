extern int dirty;
void sub_1401a3a90(int *self, int x)
{
    int changed = x != self[5];
    self[5] = x;
    if (changed) dirty = 1;
}
