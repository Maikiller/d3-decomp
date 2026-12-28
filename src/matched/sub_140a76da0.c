void sub_140a76d40(void *);
void cleanup(void *);

extern "C" void sub_140a76da0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a76d40(p);
}
