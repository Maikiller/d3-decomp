extern "C" int sub_1406e7ea0(void *);
extern "C" void sub_140525ee0(void);
struct O;
extern "C" int sub_140525c90(char *);
extern "C" int sub_140525ca0(char *p)
{
    return sub_1406e7ea0(p + 0x48) ^ sub_140525c90(p);
}
