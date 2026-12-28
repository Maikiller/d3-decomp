extern void sub_1403a67e0(void *, __int64 *);
extern void sub_14022ab70(void *, int, __int64 *);

void sub_14022abd0(char *self, int index, void *src)
{
    __int64 value = -1;
    sub_1403a67e0(src, &value);
    sub_14022ab70(self, index, &value);
}
