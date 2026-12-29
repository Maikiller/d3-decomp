struct Stream { virtual void first() = 0; virtual void second() = 0; virtual bool ready() = 0; };
extern void sub_1409f4740(char *);
bool sub_1409f5170(char *p) {
    bool ok = (*(Stream **)(p + 0x8))->ready();
    if (ok) sub_1409f4740(p);
    return ok;
}
