struct Temp { void *ptr; Temp(); ~Temp(); };
struct Block { int size; char data[204]; };
extern void sub_14011b690(void *, void *);
extern void sub_14011e5a0(void);
void f(void) {
    {
        Temp obj;
        Block block;
        block.size = 248;
        sub_14011b690(&obj, &block);
    }
    sub_14011e5a0();
}
