typedef unsigned short Word;
extern "C" int sub_1403caf00(void *);
extern "C" void sub_140175490(void *, int);
extern "C" void sub_1404a7a10(void *);
struct Entry { unsigned id; Word next; char pad[0x108 - 6]; };
extern "C" unsigned sub_1403c7730(char *p) {
    if (!*(int *)(p + 0x114) && (!*(int *)(p + 0x118) || !sub_1403caf00(p)))
        return -1;
    Word index = *(Word *)(p + 0x112);
    Entry *entry = *(Entry **)(p + 0x120) + index;
    *(Word *)(p + 0x112) = entry->next;
    sub_140175490(entry, sizeof(Entry));
    sub_1404a7a10((char *)entry + 0xdc);
    --*(int *)(p + 0x114);
    entry->id = (*(Word *)(p + 0x110) << 16) | index;
    if (entry->id == 0xffffffff) {
        ++*(Word *)(p + 0x110);
        entry->id = (*(Word *)(p + 0x110) << 16) | index;
    }
    ++*(Word *)(p + 0x110);
    ++*(int *)(p + 0x10c);
    if (*(Word *)(p + 0x108) == 0xffff || *(Word *)(p + 0x108) < index)
        *(Word *)(p + 0x108) = index;
    return entry->id;
}
