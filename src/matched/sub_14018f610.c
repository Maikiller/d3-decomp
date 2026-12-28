extern void **device;
typedef int (*Method)(void *);
int sub_14018f610(void)
{
    return (*(Method ** )device)[0xd0 / 8](device);
}
