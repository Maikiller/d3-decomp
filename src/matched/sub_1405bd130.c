#define B(p,n) (*(char *)((char *)(p) + (n)))
extern char g_14106abb8[], g_14106aba0[];
extern void sub_14017c050(char *);
struct Base {
    char * table;
    __forceinline ~Base() { table = g_14106aba0; }
};
struct sub_1405bd130 : Base {
    ~sub_1405bd130();
};
sub_1405bd130::~sub_1405bd130() {
    table = g_14106abb8;
    if (B(this,0x128)) sub_14017c050((char *)this+0x8);
}
