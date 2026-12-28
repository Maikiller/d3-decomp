extern char *state;
char *sub_1401a7800(void *, int);
extern void **device;
typedef void (*Method)(void *, void *);
void sub_1401a7c10(int id)
{
    char *entry = sub_1401a7800(*(void **)(state + 0x44d0), (unsigned short)id);
    (*(Method **)device)[0x268 / 8](device, *(void **)(entry + 8));
}
