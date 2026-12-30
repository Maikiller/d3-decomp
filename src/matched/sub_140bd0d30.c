#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern void sub_140bd0db0(char *);
extern char g_1414124b0[];
typedef void (*Release)(char *,char *);
struct sub_140bd0d30 {
    char * *object;
    bool owned;
    ~sub_140bd0d30();
};
sub_140bd0d30::~sub_140bd0d30() {
    if (owned) {
        char * value = *object;
        if (value) {
            sub_140bd0db0(value);
            (*(Release *)(P(g_1414124b0,0)+0x38))(g_1414124b0,value);
        }
    }
}
