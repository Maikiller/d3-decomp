void sub_140ecd1b0(void *);
void cleanup(void *);

extern "C" void sub_140ecd350(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ecd1b0(p);
}
