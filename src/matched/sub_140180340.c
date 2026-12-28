extern void (*g_140fc16f0)(void *);
struct sub_140180340 {
    ~sub_140180340();
};
sub_140180340::~sub_140180340()
{
    g_140fc16f0(*(void **)((char *)this + 0x30));
}
