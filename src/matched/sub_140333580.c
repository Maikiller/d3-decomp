typedef void (*Callback)(void);
namespace a { void sub_140113190(void); }
namespace b { void sub_140113190(void); }
extern "C" Callback *sub_140208c70(void);
extern "C" Callback **sub_140333580(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = a::sub_140113190;
    (*p)[1] = b::sub_140113190;
    return p;
}
