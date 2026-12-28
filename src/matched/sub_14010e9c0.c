extern char sub_140fc6ead;
extern void sub_140175be0(void *, int, int, int, void *);
typedef struct {
    union { char text[16]; char *data; } storage;
    unsigned __int64 size, capacity;
} String;

void sub_14010e9c0(String *s)
{
    if (s->capacity > 15)
        sub_140175be0(s->storage.data, 0, 0, 0, &sub_140fc6ead);
    s->size = 0;
    s->capacity = 15;
    s->storage.text[0] = 0;
}
