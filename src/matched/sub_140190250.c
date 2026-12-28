extern void **device;
typedef void (*Method)(void *, int);
void sub_140190250(int x)
{
    (*(Method ** )device)[0x80 / 8](device, x);
}
