extern void **device;
typedef int (*Method)(void *);
int sub_14018ea40(void)
{
    return (*(Method ** )device)[0x68 / 8](device);
}
