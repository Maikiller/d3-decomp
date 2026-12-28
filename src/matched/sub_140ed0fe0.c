extern "C" void sub_140ed14c0(void*, void**, void*);
__int64 sub_140ed0fe0(void* a, void* b){ struct { char* p; char pad[0x10]; } o; sub_140ed14c0(a,(void**)&o,b); return o.p ? *(__int64*)(o.p+0x50) : 0; }
