void sub_140b78120(void *);
void cleanup(void *);

extern "C" void sub_140b878b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b78120(p);
}
