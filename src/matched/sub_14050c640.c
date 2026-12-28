typedef unsigned __int64 u64;
extern char *sub_140509ee0(void *a);
extern char *sub_1401983c0(void *p);
int sub_14050c640(void *a)
{
    int sum = 0;
    char *o = sub_140509ee0(a);
    unsigned int i;
    for (i = 0; i < *(u64 *)(o + 0x478); i++)
        sum += *(int *)(sub_1401983c0(*(char **)(o + 0x470) + (u64)i * 0x218) + 0x478);
    return sum;
}
