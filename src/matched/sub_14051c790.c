extern void sub_1401ec0f0(void *self, void *a, void *msg);
extern void *sub_1401d5f30(void *msg, int key);
extern void *sub_1401bab30(void *p);

void sub_14051c790(char *self, void *a, void *msg)
{
    sub_1401ec0f0(self, a, msg);
    *(void **)(self + 0x9f8) = sub_1401bab30(sub_1401d5f30(msg, 0x64));
}
