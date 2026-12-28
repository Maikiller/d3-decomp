extern char *state;
char *sub_1401a7800(void *, int);
extern void **device;
typedef void (*Method)(void *, void *);
void sub_1401a9da0(int id)
{
    if (id == -1) { (*(Method **)device)[0x300 / 8](device, 0);
    return;
    } char *entry = sub_1401a7800(*(void **)(state + 0x44c8), (unsigned short)id);
    (*(Method **)device)[0x300 / 8](device, *(void **)(entry + 8));
}
