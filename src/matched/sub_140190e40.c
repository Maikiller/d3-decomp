extern void **device;
typedef void (*Method)(void *, void*);
void sub_140190e40(void* x)
{
    (*(Method ** )device)[0x488 / 8](device, x);
}
