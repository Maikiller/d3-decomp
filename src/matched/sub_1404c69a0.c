typedef unsigned short u16;
typedef unsigned int u32;
struct Item { u32 id; u16 next; char pad[0x96]; char rest[0x74]; };
struct Pool { char pad[0x108]; u16 maxUsed; u16 pad2; int total; u16 serial; u16 freeHead; int freeCount; int capacity; int pad3; Item *items; };
extern "C" int sub_1404c7e00(Pool *);
extern "C" void sub_140175490(void *, int);
extern "C" void sub_1404a7a10(void *);
extern "C" u32 sub_1404c69a0(Pool *p)
{
    if (!p->freeCount && (!p->capacity || !sub_1404c7e00(p)))
        return 0xffffffff;
    u16 index = p->freeHead;
    Item *item = &p->items[index];
    p->freeHead = item->next;
    sub_140175490(item, sizeof(Item));
    sub_1404a7a10((char *)item + 0x9c);
    p->freeCount--;
    item->id = (p->serial << 16) | index;
    if (item->id == 0xffffffff) {
        p->serial++;
        item->id = (p->serial << 16) | index;
    }
    p->serial++;
    p->total++;
    if (p->maxUsed == 0xffff || p->maxUsed < (u16)index)
        p->maxUsed = (u16)index;
    return item->id;
}
