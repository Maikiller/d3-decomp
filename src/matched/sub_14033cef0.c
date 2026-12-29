extern void *g_14166f078;
extern void sub_14048b440(int);

void sub_14033cef0(int value)
{
    if (g_14166f078) {
        (*(int *)((char *)g_14166f078 + 0x228)) = value;
        sub_14048b440(value);
        if (!value)
            (*(int *)((char *)g_14166f078 + 0xc7c)) = 0;
    }
}
