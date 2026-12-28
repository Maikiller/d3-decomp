extern void **device;
typedef void (*Method)(void *, int);
void sub_14018da20(int x)
{
    (*(Method ** )device)[0x4a0 / 8](device, x);
}
