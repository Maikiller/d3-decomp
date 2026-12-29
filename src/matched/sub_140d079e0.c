typedef unsigned char Byte;
typedef struct Link { struct Link *next; } Link;
typedef struct Object Object;
typedef struct {
    Byte (*kind)(Object *);
    void (*slots[9])(void);
    int (*process)(Object *, void *, Byte, Byte);
} Methods;
struct Object { Methods *methods; Link link; };

int sub_140d079e0(char *p, void *ctx, Byte kind, Byte mode) {
    Link *head = (Link *)(p + 0x28);
    for (Link *it = head->next; it != head; it = it->next) {
        Object *obj = it ? (Object *)((char *)it - 8) : 0;
        if (obj->methods->kind(obj) == kind) {
            int result = obj->methods->process(obj, ctx, kind, mode);
            if (result) return result;
        }
    }
    return 0;
}
