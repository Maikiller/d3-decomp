void sub_140a93600(void *);
void cleanup(void *);

extern "C" void sub_140a935a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a93600(p);
}
