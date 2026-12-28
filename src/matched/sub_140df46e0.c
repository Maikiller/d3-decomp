void sub_140eef380(void *);
void cleanup(void *);

extern "C" void sub_140df46e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eef380(p);
}
