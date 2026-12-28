struct B { ~B(); };   /* ~B = sub_1401ffa90 */
struct D : B { __forceinline ~D() {} void *sub_140200160(unsigned int flags); };
extern void sub_140175470(void *p, unsigned __int64 size);

void *D::sub_140200160(unsigned int flags)
{
    this->~D();
    if (flags & 1)
        sub_140175470(this, 0xf0);
    return this;
}
