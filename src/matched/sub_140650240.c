typedef unsigned __int64 Size;
struct Allocator {};
struct Item { char data[0x38]; };
struct Array { struct Item *data; Size count, capacity; };
extern char g_140fcd0f0;
Size sub_14064f420(struct Item *, struct Item *);
void *sub_140175bf0(Size, const char *, int);
void sub_14064e9b0(struct Item *, struct Item *, void *, Allocator);
struct Array *sub_140650240(struct Array *dst, const struct Array *src) {
    dst->data = 0;
    dst->count = 0;
    dst->capacity = 0;
    struct Item *start = src->data;
    struct Item *end = start + src->count;
    Size n = sub_14064f420(start, end);
    dst->data = (Item *)sub_140175bf0(n * 0x38, &g_140fcd0f0, 0x34);
    dst->capacity = n & 0x7fffffffffffffff;
    sub_14064e9b0(start, end, dst->data, Allocator());
    dst->count = n;
    return dst;
}
