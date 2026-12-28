void sub_140b77ff0(void *);
void cleanup(void *);

extern "C" void sub_140b78010(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b77ff0(p);
}
