class sub_140542f60 {
public:
    char data[0x2b0];
    ~sub_140542f60();
};
extern sub_140542f60 *sub_14166ef48;
void operator delete(void *, unsigned __int64) noexcept;

void sub_1402d5cf0()
{
    if (sub_14166ef48) {
        delete sub_14166ef48;
        sub_14166ef48 = 0;
    }
}
