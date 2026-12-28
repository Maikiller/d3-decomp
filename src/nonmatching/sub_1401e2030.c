typedef struct { void *key; char pad[0x220]; } Record;
extern Record g_141494a88[18];

int sub_1401e2030(void **p)
{
    int index = 0;
    for (Record *it = g_141494a88;
    it < g_141494a88 + 18;
    ++it, ++index)
        if (it->key == *p) return index;
    return -1;
}
