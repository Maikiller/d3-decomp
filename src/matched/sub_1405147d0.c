extern void sub_14022a360(void *self, void *a, void *msg);
extern void *sub_1401d5f30(void *msg, int key);
extern void *sub_1401bab30(void *p);

void sub_1405147d0(char *self, void *a, void *msg)
{
    sub_14022a360(self, a, msg);
    *(void **)(self + 0xb58) = sub_1401bab30(sub_1401d5f30(msg, 0x47));
}
