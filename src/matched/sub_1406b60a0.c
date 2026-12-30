typedef unsigned __int64 Size;
typedef struct { char data[0x28]; } Item;
struct List { Item *data; Size count; Size capacity : 63; Size borrowed : 1; };
struct Tag {};
extern "C" bool sub_140113ef0(List *);
extern "C" Size sub_1406abd50(Item *,Item *);
extern "C" char g_140fcd0f0[];
extern "C" Item *sub_140175bf0(Size,char *,int);
extern "C" void sub_1406aac10(Item *,Item *,Item *,Tag);
extern "C" void sub_1406b60a0(List *dst, List *src)
{
    if (!sub_140113ef0(dst) && !src->borrowed) {
        dst->data = src->data;
        dst->borrowed = 0;
        dst->count = src->count;
        dst->capacity = src->capacity;
        src->data = 0;
        src->count = 0;
        src->capacity = 0;
        return;
    }
    dst->count = 0;
    Item *end = src->data + src->count;
    Item *first = src->data;
    Size count = sub_1406abd50(first,end);
    if (count > dst->capacity || !dst->borrowed) {
        dst->data = sub_140175bf0(count * sizeof(Item),g_140fcd0f0,0x34);
        *(Size *)&((Size *)dst)[2] = count & 0x7fffffffffffffff;
    }
    sub_1406aac10(first,end,dst->data,Tag());
    dst->count = count;
}
