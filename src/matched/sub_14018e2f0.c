extern void **device;
typedef int (*Method)(void *);
int sub_14018e2f0(void)
{
    return (*(Method ** )device)[0x338 / 8](device);
}
