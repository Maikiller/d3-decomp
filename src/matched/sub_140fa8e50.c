unsigned long _exception_code(void);
#define GetExceptionCode _exception_code
int sub_x(void);
void sub_140fa8e50(void)
{
    __try {
        sub_x();
    } __except (GetExceptionCode() == 0xC0000008 ? 1 : 0) {
    }
}
