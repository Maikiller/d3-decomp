typedef struct { char header[0x18]; char *current, *end; } Range;
typedef struct { Range *range; int count; } Writer;
extern void sub_140b29fa0(void *, int);
static __forceinline void put(Writer *w, unsigned value) {
    Range *r = w->range;
    if (1 > (__int64)(r->end - r->current)) sub_140b29fa0(r, 1);
    { char *p = r->current++; *p = (char)value; }
    ++w->count;
}
void sub_140b29e10(Writer *w, unsigned code) {
    if (code <= 0x7f) put(w, code);
    else if (code <= 0x7ff) {
        put(w, 0xc0 | (code >> 6));
        put(w, 0x80 | (code & 0x3f));
    } else if (code <= 0xffff) {
        put(w, 0xe0 | (code >> 12));
        put(w, 0x80 | ((code >> 6) & 0x3f));
        put(w, 0x80 | (code & 0x3f));
    } else {
        put(w, 0xf0 | (code >> 18));
        put(w, 0x80 | ((code >> 12) & 0x3f));
        put(w, 0x80 | ((code >> 6) & 0x3f));
        put(w, 0x80 | (code & 0x3f));
    }
}
