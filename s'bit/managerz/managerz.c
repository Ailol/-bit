/* managerz: proposed logical mapping, no licensing or semantic assignments. */
#include <stdio.h>
#include <limits.h>
typedef unsigned long word;
#define MASK 0xfffffUL
#define OP 0x07c00UL
#define XOR_CODE 1UL
static word signal_rotation(word w,word v,word f){return w^((w^(v*(f&-f)))&f);}
static word pack(word a,word b,word op,word mgr){return a|(b<<5)|(op<<10)|(mgr<<15);}
static word field(word w,unsigned i){return (w>>(5*i))&31UL;}
static int execute(word w,word *out){
    if(!out||w>MASK||field(w,0)>=26||field(w,1)>=26||field(w,2)!=XOR_CODE||field(w,3)!=0)return 0;
    *out=field(w,0)^field(w,1);return 1;
}
#define CHECK(c) do{++checks;if(!(c)){fprintf(stderr,"FAIL line %d state %05lx\n",__LINE__,w);return 1;}}while(0)
int main(void){
    unsigned long checks=0,admitted=0;word w=0;
    for(;w<=MASK;w++){
        word a=field(w,0),b=field(w,1),op=field(w,2),mgr=field(w,3);
        word t=w^(XOR_CODE<<10),out=ULONG_MAX;
        int valid=a<26&&b<26&&op==XOR_CODE&&mgr==0;
        int got=execute(w,&out);
        CHECK(pack(a,b,op,mgr)==w);
        CHECK((t&~OP)==(w&~OP));
        CHECK((t^(XOR_CODE<<10))==w);
        CHECK(signal_rotation(w,op^XOR_CODE,OP)==t);
        CHECK(got==valid);
        CHECK(out==(valid?(a^b):ULONG_MAX));
        CHECK(signal_rotation(w,0,0)==w);
        admitted+=(unsigned)got;
    }
    CHECK(admitted==676);
    for(word a=0;a<26;a++)for(word b=a+1;b<26;b++)CHECK(pack(a,0,0,0)!=pack(b,0,0,0));
    word out=ULONG_MAX;
    CHECK(!execute(MASK+1,&out)&&out==ULONG_MAX);
    CHECK(!execute(pack(0,0,XOR_CODE,0),0));
    printf("managerz: %lu PASS; %lu admitted XOR frames; 1048576 mapped states\n",checks,admitted);
    return 0;
}
