extern void **device;
typedef void (*Method)(void *, void*);
void sub_14018da00(void* x)
{
    (*(Method ** )device)[0x4a8 / 8](device, x);
}
