void sub_140eef380(void *);
void cleanup(void *);

extern "C" void sub_140df4740(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eef380(p);
}
