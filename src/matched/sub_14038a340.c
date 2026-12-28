struct S;
void init(void*);
#define Q(o) (*(unsigned __int64*)(self + (o)))
#define D(o) (*(int*)(self + (o)))
void f(char* self)
{
    D(0x20) = -1;
    Q(0) = 0;
    D(8) = 0;
    Q(0x10) = 0;
    Q(0x18) = 0;
    Q(0x78) = 0;
    Q(0x28) = 0;
    Q(0x40) = 0;
    Q(0x4c) = 0;
    Q(0x58) = (unsigned __int64)-1;
    Q(0x30) = 0;
    Q(0x38) = 0;
    D(0x48) = 0;
    D(0x54) = 0;
    D(0x60) = -1;
    Q(0x68) = 0;
    Q(0x70) = 0;
    init(self);
    *(float*)(self + 0x60c) = 1.0f;
    *(float*)(self + 0x610) = 1.0f;
    Q(0x614) = 0x3f800000;
}
