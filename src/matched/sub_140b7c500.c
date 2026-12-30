struct sub_140179870 {
    char * token;
    ~sub_140179870();
};
struct Guard : sub_140179870 {
    Guard(char *);
    ~Guard() {}
};
extern void sub_140b77db0(sub_140179870 *,char *), sub_140b7c4f0(char *), sub_140b7c440(char *);
inline Guard::Guard(char *p) { sub_140b77db0(this,p); }
void sub_140b7c500(char * p) {
    Guard guard(p);
    sub_140b7c4f0(p+0x10);
    sub_140b7c440(p+0x20);
}
