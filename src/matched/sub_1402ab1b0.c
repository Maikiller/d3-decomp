struct sub_1402aaf60 {
    char data[0x140];
    ~sub_1402aaf60();
};
extern sub_1402aaf60 *sub_14166eef8;
void operator delete(void *, unsigned __int64) noexcept;

void sub_1402ab1b0()
{
    delete sub_14166eef8;
    sub_14166eef8 = 0;
}
