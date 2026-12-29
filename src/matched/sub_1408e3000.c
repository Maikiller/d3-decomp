struct E { char d[40]; };
struct M { char pad[0x120]; E *arr; };
extern "C" M **sub_1408e2f00();
extern "C" E *sub_1408e3000(unsigned i)
{
    return &(*sub_1408e2f00())->arr[(unsigned short)i];
}
