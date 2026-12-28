struct Item { virtual ~Item(); };
struct Storage { void *data; __int64 size, capacity; };
extern Storage *g_14180aec8;
extern char *g_1417c4068;
extern void sub_140175be0(void *);
extern void sub_140175470(void *, unsigned __int64);

void sub_14089a380(char *p)
{
    Storage *s = *(Storage **)(p + 0x58);
    if (s != g_14180aec8 && s) {
        if (s->capacity >= 0)
            sub_140175be0(s->data);
        sub_140175470(s, 0x28);
    }
    if (p != g_1417c4068) {
        delete *(Item **)(p + 0x18);
        delete *(Item **)(p + 0x28);
        delete *(Item **)(p + 0x68);
    }
}
