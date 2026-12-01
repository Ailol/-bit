#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* NITMAP: typed semantic interning, not an NLP classifier. */
typedef struct {
    uint32_t subject, predicate, object, context, time, unit, scope;
    uint8_t polarity, modality;
} Meaning;

typedef struct {
    Meaning meaning;
    const unsigned char *source;
    size_t length;
} Entry;

typedef struct { Entry rows[64]; uint32_t count; } Register;

static int equivalent(Meaning a, Meaning b)
{
    return a.subject==b.subject && a.predicate==b.predicate &&
           a.object==b.object && a.context==b.context &&
           a.time==b.time && a.unit==b.unit && a.scope==b.scope &&
           a.polarity==b.polarity && a.modality==b.modality;
}

static void put32(unsigned char *p, uint32_t x)
{
    for (unsigned i=0;i<4;i++) p[i]=(unsigned char)(x>>(8*i));
}
static uint32_t get32(const unsigned char *p)
{
    uint32_t x=0;
    for (unsigned i=0;i<4;i++) x|=(uint32_t)p[i]<<(8*i);
    return x;
}

/* Borrowed immutable source bytes; caller owns their lifetime.
 * Unknown meaning is represented by class ID zero, never merged. */
static int compact(Register *r, Meaning m, int known,
                   const unsigned char *src, size_t len, unsigned char out[8])
{
    uint32_t cls=0;
    if (r->count>=64 || !src || !out || m.polarity>1 || m.modality>2) return 0;
    if (known) {
        if (!m.subject || !m.predicate || !m.object || !m.context ||
            !m.time || !m.unit || !m.scope) return 0;
        for (uint32_t i=0;i<r->count;i++)
            if (r->rows[i].meaning.subject && equivalent(m,r->rows[i].meaning)) {
                cls=i+1; break;
            }
        if (!cls) cls=r->count+1;
    } else memset(&m,0,sizeof m);
    r->rows[r->count]=(Entry){m,src,len};
    put32(out,cls); put32(out+4,++r->count);
    return 1;
}

static int restore(const Register *r, const unsigned char rec[8],
                   const unsigned char **src, size_t *len)
{
    uint32_t cls=get32(rec), id=get32(rec+4), expected=0;
    if (!id || id>r->count || cls>id) return 0;
    Meaning m=r->rows[id-1].meaning;
    if (m.subject)
        for (uint32_t i=0;i<id;i++)
            if (equivalent(m,r->rows[i].meaning)) { expected=i+1; break; }
    if (cls!=expected) return 0;
    *src=r->rows[id-1].source; *len=r->rows[id-1].length;
    return 1;
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    Register r={0}; unsigned char rec[8][8];
    const unsigned char *p; size_t n;
    const unsigned char a[]="Valve is open", b[]="The valve is open";
    Meaning m={1,2,3,4,5,6,7,0,0}, neg=m, future=m, maybe=m, unit=m;
    neg.polarity=1; future.time=8; maybe.modality=1; unit.unit=9;
    CHECK(compact(&r,m,1,a,sizeof a-1,rec[0]));
    CHECK(compact(&r,m,1,b,sizeof b-1,rec[1]));
    CHECK(get32(rec[0])==get32(rec[1]));
    CHECK(compact(&r,neg,1,a,sizeof a-1,rec[2]));
    CHECK(compact(&r,future,1,a,sizeof a-1,rec[3]));
    CHECK(compact(&r,maybe,1,a,sizeof a-1,rec[4]));
    CHECK(compact(&r,unit,1,a,sizeof a-1,rec[5]));
    for (unsigned i=2;i<6;i++) CHECK(get32(rec[i])==i+1);
    CHECK(compact(&r,m,0,a,sizeof a-1,rec[6]));
    CHECK(compact(&r,m,0,a,sizeof a-1,rec[7]));
    CHECK(get32(rec[6])==0 && get32(rec[7])==0 && get32(rec[6]+4)!=get32(rec[7]+4));
    for (unsigned i=0;i<8;i++) {
        CHECK(restore(&r,rec[i],&p,&n));
        CHECK(n==(i==1?sizeof b-1:sizeof a-1));
        CHECK(!memcmp(p,i==1?b:a,n));
    }
    put32(rec[1],2); CHECK(!restore(&r,rec[1],&p,&n));
    put32(rec[1]+4,65); CHECK(!restore(&r,rec[1],&p,&n));
    while (r.count<64) CHECK(compact(&r,m,1,a,sizeof a-1,rec[0]));
    CHECK(!compact(&r,m,1,a,sizeof a-1,rec[0]));
    puts("PASS: semantic key, polarity/time/modality/unit separation, abstention, exact source, invalid IDs, capacity");
    return 0;
}
