struct String { void *data; __int64 size, capacity, storage[2]; };
extern struct String *g_14180aec8;
extern void sub_140175be0(void *);
extern void sub_140175470(void *, unsigned __int64);
void sub_140a59260(char *p) {
    {
        struct String *s = *(void * *)(p + 0x38);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
    {
        struct String *s = *(void * *)(p + 0x40);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
    {
        struct String *s = *(void * *)(p + 0x48);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
    {
        struct String *s = *(void * *)(p + 0x50);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
    {
        struct String *s = *(void * *)(p + 0x58);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
    {
        struct String *s = *(void * *)(p + 0x60);
        if (s != g_14180aec8 && s) {
            if (s->capacity >= 0) sub_140175be0(s->data);
            sub_140175470(s, 0x28);
        }
    }
}
