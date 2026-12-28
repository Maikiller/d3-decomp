struct B { ~B(); };   /* ~B = sub_1403a0ce0 */
struct D : B { __forceinline ~D() {} void *sub_1403a0ad0(unsigned int flags); };
extern void sub_140175470(void *p, unsigned __int64 size);

void *D::sub_1403a0ad0(unsigned int flags)
{
    this->~D();
    if (flags & 1)
        sub_140175470(this, 0x1b0);
    return this;
}
