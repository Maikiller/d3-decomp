extern char *state;
extern void **device;
typedef int (*Method)(void *);
int sub_140190fb0(void)
{
    if (!(*state & 1)) return 1;
    if (!(*(Method **)device)[19](device)) return 0;
    *(int *)state &= ~1;
    return 1;
}
