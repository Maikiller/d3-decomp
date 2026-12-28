extern void *sub_1401c4cc0(void *);
extern int sub_140701fe0(int);
extern void *sub_14040a530(int, int, void *);
extern void sub_140409c50(void *, void *);

void sub_1404092d0(void *p) {
    void *data = sub_1401c4cc0(p);
    int id = sub_140701fe0(0x60f);
    void *item = sub_14040a530(id, 0, data);
    if (item)
        sub_140409c50(p, item);
}
