extern void *context;
void sub_1401895e0(void *, void *, void *, int, int, int);
char *F(char *self, void *arg, __int64 value, int x, int y, int z)
{
    sub_1401895e0(self, arg, context, x, 0, y);
    *(int *)(self + 64) = z;
    *(__int64 *)(self + 56) = value;
    return self;
}
