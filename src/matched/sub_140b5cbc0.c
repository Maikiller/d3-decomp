typedef struct { __int64 fields[2]; } Entry;
void sub_140b591c0(Entry *, Entry *, int *);

void sub_140b5cbc0(char *p, int value) {
    Entry *items = *(Entry **)(p + 0x710);
    sub_140b591c0(items, items + *(__int64 *)(p + 0x718), &value);
}
