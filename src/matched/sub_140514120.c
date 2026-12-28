extern void sub_1401e6820(void *self, void *a, void *msg);
extern void *sub_1401d5f30(void *msg, int key);
extern int sub_140514160(void *p);

void sub_140514120(char *self, void *a, void *msg)
{
    sub_1401e6820(self, a, msg);
    *(int *)(self + 0x4a8) = sub_140514160(sub_1401d5f30(msg, 0x2c));
}
