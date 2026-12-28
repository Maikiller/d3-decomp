void sub_1409356b0(void *);
void cleanup(void *);

extern "C" void sub_140dec7b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409356b0(p);
}
