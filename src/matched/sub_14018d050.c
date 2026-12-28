extern void **device;
typedef void (*Method)(void *, int);
void sub_14018d050(int x)
{
    (*(Method ** )device)[0x328 / 8](device, x);
}
