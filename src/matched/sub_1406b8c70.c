extern char *g_1418085b0;
extern int sub_1406bda80(void *);
unsigned char sub_1406b8c70(char *first, char *last)
{
    for (; first != last; first += 0x28) {
        void *item = *(void **)(first + 0x18);
        if (!item)
            item = *(void **)(g_1418085b0 + 0x18);
        if (sub_1406bda80(item))
            return 1;
    }
    return 0;
}
