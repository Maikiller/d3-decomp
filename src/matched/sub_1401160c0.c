typedef unsigned long long u64; u64 f(const unsigned char*p,unsigned n,u64 h){while(n){h=(h^*p++)*0x100000001b3ull; n--;} return h;}
