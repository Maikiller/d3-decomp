class sub_14017b820 {
public:
    char data[48];
    sub_14017b820(void *, void *);
    ~sub_14017b820();
};
extern void sub_1402c44b0(sub_14017b820 *);

void sub_1402c0d60(void **src)
{
    sub_1402c44b0(&sub_14017b820(src[0], src[1]));
}
