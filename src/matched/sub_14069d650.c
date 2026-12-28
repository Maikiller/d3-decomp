struct R { void* p; void* q[3]; R(){} };
struct M { R find(void* k); };
int sub_140214e90(void* o);
extern "C" int sub_14069d650(char* o, void* b)
{
    if (sub_140214e90(o))
        return ((M*)(o + 0x658))->find(b).p != 0;
    return 1;
}
