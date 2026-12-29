struct Result {
    Result(void *);
    ~Result();
};
extern "C" void *sub_1406e8250(void *,void *);
extern "C" void *sub_1404a01a0(void *);
inline Result::Result(void *p) { sub_1406e8250(p,this); }
struct Owner { Result sub_14056e990(); };
Result Owner::sub_14056e990()
{
    return Result(sub_1404a01a0(this));
}
