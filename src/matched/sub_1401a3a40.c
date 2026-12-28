extern int dirty;
void sub_1401a3a40(int *self, int x)
{
    if (self[0] != x) {
        self[0] = x;
        dirty = 1;
    } else {
        self[0] = x;
    }
}
