extern void **device;
typedef int (*Method)(void *);
int sub_14018f500(void)
{
    return (*(Method ** )device)[0xc8 / 8](device);
}
