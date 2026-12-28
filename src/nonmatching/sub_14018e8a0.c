extern char *state;
extern void **device;
typedef int (*Method)(void *);
int sub_14018e8a0(void)
{
    if ((*(Method **)device)[51](device)) return 1;
    return *(int *)(state + 0x254);
}
