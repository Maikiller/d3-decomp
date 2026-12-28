void sub_14026d870(void *);
void cleanup(void *);

extern "C" void sub_14026d7e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14026d870(p);
}
