typedef struct { void (*fn)(void *,int,int); } Entry;
typedef struct { Entry *entry; int a,id; } State;
extern State *g_14166efe8;
void sub_14031d440(void);
void sub_14031d580(void) {
    State *p = g_14166efe8;
    if (p) {
        if (p->entry && p->entry->fn)
            p->entry->fn((char *)p->entry+0x18,p->id,1);
        sub_14031d440();
    }
}
