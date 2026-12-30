struct Entry { char bytes[0x40]; };
struct Less { bool (*f)(); };
extern Entry *sub_1401929f0(Entry *, Entry *, Entry *, Less);
Entry *sub_140664660(Entry *first, Entry *end, Less cmp) {
    Entry *mid = first + (end - first) / 2;
    --end;
    __int64 step = ((end - first) + 1) / 8;
    Entry *a = sub_1401929f0(first, first + step, first + step * 2, cmp);
    Entry *b = sub_1401929f0(mid - step, mid, mid + step, cmp);
    Entry *c = sub_1401929f0(end - step * 2, end - step, end, cmp);
    return sub_1401929f0(a, b, c, cmp);
}
