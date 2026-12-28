extern char *state;
char *sub_1401a7800(void *, int);
extern void **device;
typedef void (*Method)(void *, void *);
void sub_1401a9df0(int id)
{
    char *entry = sub_1401a7800(*(void **)(state + 0x44c8), (unsigned short)id);
    if (*(int *)(entry + 16)) { --*(int *)(entry + 16);
    return;
    } (*(Method **)device)[0x2d0 / 8](device, *(void **)(entry + 8));
}
