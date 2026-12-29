extern void *g_1417a8cb0;
typedef void (*Destroy)(void *, int);
void sub_14086a5d0(char *p) {
    if (p == g_1417a8cb0) return;
    if (*(void **)(p + 0x18)) (**(Destroy **)*(void **)(p + 0x18))(*(void **)(p + 0x18), 1);
    if (*(void **)(p + 0x20)) (**(Destroy **)*(void **)(p + 0x20))(*(void **)(p + 0x20), 1);
    if (*(void **)(p + 0x28)) (**(Destroy **)*(void **)(p + 0x28))(*(void **)(p + 0x28), 1);
    if (*(void **)(p + 0x48)) (**(Destroy **)*(void **)(p + 0x48))(*(void **)(p + 0x48), 1);
    if (*(void **)(p + 0x70)) (**(Destroy **)*(void **)(p + 0x70))(*(void **)(p + 0x70), 1);
    if (*(void **)(p + 0x78)) (**(Destroy **)*(void **)(p + 0x78))(*(void **)(p + 0x78), 1);
}
