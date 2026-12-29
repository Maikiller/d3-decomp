extern void *sub_1404db550(int);
extern void *g_1416f5250;
extern void sub_1404dae10(void *, int);

void sub_1404db140(int id)
{
    if (sub_1404db550(id))
        sub_1404dae10(*(void **)(*(void **)((char *)g_1416f5250 + 0xb58)), id);
}
