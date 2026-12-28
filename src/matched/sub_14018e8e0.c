extern void **device;
typedef int (*Method)(void *);
int sub_14018e8e0(void)
{
    return (*(Method ** )device)[0x198 / 8](device);
}
