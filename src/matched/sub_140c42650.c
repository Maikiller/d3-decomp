struct Item { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual unsigned char check();
};
bool sub_140c42650(char *p) {
    Item *q = *(Item **)(p + 0x8);
    return (q ? q->check() : 0) != 0;
}
