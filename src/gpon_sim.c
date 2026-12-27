/* GPON ARM64 lab: offline, deliberately simplified user-space ONU model.
 * Not vendor RSDK, hardware PHY, wire-format OMCI or standards conformance. */
#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

enum state { DOWN, DISCOVERED, RANGED, OPERATIONAL };
enum result { OK, BAD_STATE, BAD_ID, DUP, FULL, NOT_FOUND, BAD_FRAME };
enum { NT = 8, NG = 16, MAX_FRAME = 1518 };
struct tcont { uint16_t alloc; uint8_t used; };
struct gem { uint16_t port, alloc, vlan; uint8_t used; uint64_t frames, bytes; };
struct onu { enum state state; struct tcont t[NT]; struct gem g[NG]; };
static int valid_id(unsigned id) { return id > 0 && id < 4095; }
static int tfind(const struct onu *o, unsigned id) {
    for (int i=0;i<NT;i++) if(o->t[i].used && o->t[i].alloc==id) return i;
    return -1;
}
static int gfind(const struct onu *o, unsigned id) {
    for (int i=0;i<NG;i++) if(o->g[i].used && o->g[i].port==id) return i;
    return -1;
}
static int advance(struct onu *o, enum state next) {
    if (o->state==OPERATIONAL || (int)next!=(int)o->state+1) return BAD_STATE;
    o->state=next; return OK;
}
static int add_tcont(struct onu *o,unsigned alloc) {
    if(o->state!=OPERATIONAL) return BAD_STATE;
    if(!valid_id(alloc)) return BAD_ID;
    if(tfind(o,alloc)>=0) return DUP;
    for(int i=0;i<NT;i++) if(!o->t[i].used) {
        o->t[i]=(struct tcont){(uint16_t)alloc,1}; return OK;
    }
    return FULL;
}
static int add_gem(struct onu *o,unsigned port,unsigned alloc,unsigned vlan) {
    if(o->state!=OPERATIONAL) return BAD_STATE;
    if(!valid_id(port)||!valid_id(alloc)||vlan>4094) return BAD_ID;
    if(tfind(o,alloc)<0) return NOT_FOUND;
    if(gfind(o,port)>=0) return DUP;
    for(int i=0;i<NG;i++) if(!o->g[i].used) {
        o->g[i]=(struct gem){(uint16_t)port,(uint16_t)alloc,(uint16_t)vlan,1,0,0}; return OK;
    }
    return FULL;
}
static int send_frame(struct onu *o,unsigned port,unsigned vlan,unsigned bytes) {
    if(o->state!=OPERATIONAL) return BAD_STATE;
    int i=gfind(o,port); if(i<0) return NOT_FOUND;
    if(o->g[i].vlan!=vlan || bytes<64 || bytes>MAX_FRAME) return BAD_FRAME;
    ++o->g[i].frames; o->g[i].bytes+=bytes; return OK;
}
static void reset_onu(struct onu *o) { memset(o,0,sizeof *o); }
static unsigned checks, failed;
static void check(const char *desc,int good) {
    ++checks; failed+=!good; printf("[%s] %02u %s\n",good?"PASS":"FAIL",checks,desc);
}
int main(void) {
    struct onu o={0}; struct timespec a,b;
    printf("GPON-SIM | offline logical model | pointer=%zu bit | ONU model=%zu bytes\n",sizeof(void*)*8,sizeof o);
    check("Reject provisioning while DOWN",add_tcont(&o,100)==BAD_STATE);
    check("Reject skipping discovery",advance(&o,RANGED)==BAD_STATE);
    check("ONU discovery",advance(&o,DISCOVERED)==OK);
    check("ONU ranging",advance(&o,RANGED)==OK);
    check("ONU operational",advance(&o,OPERATIONAL)==OK);
    check("Reject invalid alloc-ID",add_tcont(&o,4095)==BAD_ID);
    check("Allocate T-CONT 100",add_tcont(&o,100)==OK);
    check("Reject duplicate T-CONT",add_tcont(&o,100)==DUP);
    check("Reject GEM with unknown T-CONT",add_gem(&o,200,101,10)==NOT_FOUND);
    check("Create GEM 200 VLAN 10",add_gem(&o,200,100,10)==OK);
    check("Reject duplicate GEM",add_gem(&o,200,100,10)==DUP);
    check("Reject wrong VLAN",send_frame(&o,200,11,128)==BAD_FRAME);
    check("Reject oversized frame",send_frame(&o,200,10,1519)==BAD_FRAME);
    check("Reject unknown GEM",send_frame(&o,201,10,128)==NOT_FOUND);
    check("Accept valid frame",send_frame(&o,200,10,128)==OK);
    int idx=gfind(&o,200);
    check("Frame/byte counters match",idx>=0 && o.g[idx].frames==1 && o.g[idx].bytes==128);
    int filled=1;
    for(unsigned i=101;i<100+NT;i++) filled &= add_tcont(&o,i)==OK;
    check("Fill T-CONT table",filled && add_tcont(&o,500)==FULL);
    filled=1; for(unsigned i=201;i<200+NG;i++) filled &= add_gem(&o,i,100,10)==OK;
    check("Fill GEM table",filled && add_gem(&o,500,100,10)==FULL);
    if(clock_gettime(CLOCK_MONOTONIC,&a)!=0) return 2;
    unsigned errors=0;
    for(unsigned i=0;i<1000000;i++) errors += (send_frame(&o,200+i%NG,10,128)!=OK);
    if(clock_gettime(CLOCK_MONOTONIC,&b)!=0) return 2;
    double seconds=(double)(b.tv_sec-a.tv_sec)+(double)(b.tv_nsec-a.tv_nsec)/1e9;
    uint64_t frames=0,bytes=0; for(int i=0;i<NG;i++){frames+=o.g[i].frames;bytes+=o.g[i].bytes;}
    check("1,000,000 synthetic operations without errors",errors==0);
    check("Aggregate counters exact",frames==1000001 && bytes==128*UINT64_C(1000001));
    printf("BENCH synthetic frame-counter updates: %.6f s, %.0f operations/s; NOT optical throughput\n",seconds,seconds>0?1000000/seconds:0);
    reset_onu(&o);
    check("Reset clears ONU state and provisioning",o.state==DOWN && tfind(&o,100)<0 && gfind(&o,200)<0);
    printf("RESULT checks=%u pass=%u fail=%u\n",checks,checks-failed,failed);
    return failed?1:0;
}
