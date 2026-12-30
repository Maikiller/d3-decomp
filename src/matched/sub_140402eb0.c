typedef struct { unsigned __int64 id; char data[0x200]; int index; } Record;
extern Record *g_14167da68;
Record *sub_1401ba3b0(void);
void sub_1401ba4e0(Record *, unsigned __int64, char *);
void sub_140402cf0(void);
void sub_140402eb0(void) {
    Record *dst = g_14167da68;
    Record *src = sub_1401ba3b0();
    if (dst != src)
        sub_1401ba4e0(dst, src->id, src->data);
    dst->index = -1;
    sub_140402cf0();
}
