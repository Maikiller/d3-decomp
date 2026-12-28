extern void *sub_140172fc0(void *pool);
void *sub_1408a6420(char *pools, unsigned int size)
{
    int *p = 0;
    void *r;
    if (size <= 8) {
        r = sub_140172fc0(pools + 0);
        if (r) p = (int *)r;
        *p = 8;
        return p;
    }
    else if (size <= 0x20) {
        r = sub_140172fc0(pools + 0x30);
        if (r) p = (int *)r;
        *p = 0x20;
        return p;
    }
    else if (size <= 0x80) {
        r = sub_140172fc0(pools + 0x60);
        if (r) p = (int *)r;
        *p = 0x80;
        return p;
    }
    else if (size <= 0x200) {
        r = sub_140172fc0(pools + 0x90);
        if (r) p = (int *)r;
        *p = 0x200;
        return p;
    }
    else if (size <= 0x400) {
        r = sub_140172fc0(pools + 0xc0);
        if (r) p = (int *)r;
        *p = 0x400;
        return p;
    }
    else {
        r = sub_140172fc0(pools + 0xf0);
        if (r) p = (int *)r;
        *p = 0x8000;
        return p;
    }
}
