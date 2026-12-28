extern void sub_1401e6820(void *self, void *a, void *msg);
extern void *sub_1401d5f30(void *msg, int key);
extern void *sub_1401bab30(void *p);

void sub_140514b80(char *self, void *a, void *msg)
{
    sub_1401e6820(self, a, msg);
    *(void **)(self + 0x4a8) = sub_1401bab30(sub_1401d5f30(msg, 0x65));
}
