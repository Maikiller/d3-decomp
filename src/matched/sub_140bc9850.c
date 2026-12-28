void sub_140b9eca0(void *);
void cleanup(void *);

extern "C" void sub_140bc9850(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b9eca0(p);
}
