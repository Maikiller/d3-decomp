unsigned f(const unsigned char*p,unsigned n,unsigned h){while(n){h^=*p++; h*=0x1000193; n--;} return h;}
