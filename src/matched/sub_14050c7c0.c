extern void sub_14050a1c0(void *self, void *a, void *msg);
extern int sub_1401d5fe0(void *msg, int key);

void sub_14050c7c0(char *self, void *a, void *msg)
{
    sub_14050a1c0(self, a, msg);
    *(float *)(self + 0xa50) = (float)sub_1401d5fe0(msg, 0xbe);
}
