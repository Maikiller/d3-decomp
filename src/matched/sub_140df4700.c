void sub_140eef380(void *);
void cleanup(void *);

extern "C" void sub_140df4700(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eef380(p);
}
