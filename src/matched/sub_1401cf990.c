void g(char*);
struct S { int a; char p[0x24]; char m; S *ctor(int v); };
S *S::ctor(int v)
{
    a = v;
    g((char*)this + 0x28);
    return this;
}
