extern void sub_1402982a0(void *, int *, char *);

void sub_1402970d0(void *self, int *src, char *out)
{
    *(int *)(out + 0xc74) = src[0];
    *(int *)(out + 0xc78) = src[1];
    *(int *)(out + 0xc7c) = src[2];
    *(int *)(out + 0xc80) = src[3];
    sub_1402982a0(self, src, out);
}
