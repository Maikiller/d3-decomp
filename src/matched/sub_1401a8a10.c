extern char *state;
char *sub_1401a7800(void *, int);
extern void **device;
typedef void (*Method)(void *, void *);
void sub_1401a8a10(int id)
{
    char *entry = sub_1401a7800(*(void **)(state + 0x44d0), (unsigned short)id);
    if ((*(int *)(entry + 4) & 0xe00000) != 0x400000) return;
    (*(Method **)device)[0x250 / 8](device, *(void **)(entry + 8));
}
