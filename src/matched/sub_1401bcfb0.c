extern "C" void *sub_14017dce0(void *);
extern "C" int sub_1401be930(void *, int);
extern "C" void sub_14017db80(void *);
struct Arg { void *data[3]; ~Arg() { sub_14017db80(this); } };
int sub_1401bcfb0(Arg a, int n) {
    return sub_1401be930(sub_14017dce0(&a), n);
}
