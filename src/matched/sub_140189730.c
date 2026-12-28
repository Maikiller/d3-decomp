extern void *context;
void sub_1401895e0(void *, void *, void *, int, int, int);
char *F(char *self, void *arg, int x, int y, __int64 value, int z)
{
    sub_1401895e0(self, arg, context, x, 0, y);
    *(__int64 *)(self + 56) = value;
    *(int *)(self + 64) = z;
    return self;
}
