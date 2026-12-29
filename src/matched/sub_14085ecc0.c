extern void *g_1417a8af8;
typedef void (*Destroy)(void *, int);
void sub_14085ecc0(char *p) {
    if (p == g_1417a8af8) return;
    if (*(void **)(p + 0x68)) (**(Destroy **)*(void **)(p + 0x68))(*(void **)(p + 0x68), 1);
    if (*(void **)(p + 0x70)) (**(Destroy **)*(void **)(p + 0x70))(*(void **)(p + 0x70), 1);
    if (*(void **)(p + 0x80)) (**(Destroy **)*(void **)(p + 0x80))(*(void **)(p + 0x80), 1);
    if (*(void **)(p + 0x88)) (**(Destroy **)*(void **)(p + 0x88))(*(void **)(p + 0x88), 1);
    if (*(void **)(p + 0x90)) (**(Destroy **)*(void **)(p + 0x90))(*(void **)(p + 0x90), 1);
    if (*(void **)(p + 0xc8)) (**(Destroy **)*(void **)(p + 0xc8))(*(void **)(p + 0xc8), 1);
}
