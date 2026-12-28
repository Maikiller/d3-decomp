struct Item { virtual ~Item(); };
struct Storage { void *data; __int64 size, capacity; };
extern Storage *g_14180aec8;
extern char *g_1417e9518;
extern void sub_140175be0(void *);
extern void sub_140175470(void *, unsigned __int64);

void sub_1408b1ac0(char *p)
{
    Storage *s = *(Storage **)(p + 0x30);
    if (s != g_14180aec8 && s) {
        if (s->capacity >= 0)
            sub_140175be0(s->data);
        sub_140175470(s, 0x28);
    }
    if (p != g_1417e9518) {
        delete *(Item **)(p + 0x20);
        delete *(Item **)(p + 0x28);
        delete *(Item **)(p + 0x38);
    }
}
