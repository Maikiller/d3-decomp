extern void sub_140746040(int, void *);
void sub_140744f90(int index, void *p) {
    if (index != -1) {
        sub_140746040(index, p);
        return;
    }
    for (int i = 0; i < 0x34; ++i)
        sub_140746040(i, p);
}
