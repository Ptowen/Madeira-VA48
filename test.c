#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#define GB (1ULL<<30)
typedef struct { uint64_t max_address; } task_vm_info_data_t;
typedef uint64_t mach_vm_address_t;
typedef task_vm_info_data_t *task_info_t;
typedef unsigned mach_msg_type_number_t;
#define TASK_VM_INFO_COUNT 1
#define TASK_VM_INFO 1
#define KERN_SUCCESS 0
#define VM_FLAGS_FIXED 0
#define MEMORY_OBJECT_NULL 0
#define PROT_NONE 0
#define VM_PROT_ALL 7
#define VM_INHERIT_COPY 1
#define mach_task_self() 1
#define dprintf(fd,...) printf(__VA_ARGS__)
static uint64_t ceiling_test, allowed, attempts, ios_jumbo_hold_size,ios_jumbo_hold_base,ios_jumbo_hold_min,ios_jumbo_hold_keep;
static int enabled;
#define madeira_cfg_int(k,d) enabled
#define task_info(a,b,v,c) ((void)(c), (v)->max_address=ceiling_test,0)
static int mach_vm_map(int task, uint64_t *a,uint64_t n,int mask,int flags,int obj,int off,int copy,int prot,int max,int inheritance){
 assert(!flags && !prot && n==48*GB && (*a%65536)==0 && *a+n<=ceiling_test);
 assert((*a>=456*GB && *a+n<=508*GB) || (*a>=4*GB && *a+n<=64*GB));
 attempts++;return *a==allowed?0:3;
}
#include "va48.c"
int main(void){
 ceiling_test=454*GB;
 ios_va48_early();assert(!attempts);
 enabled=49152;ios_va48_early();assert(attempts && !ios_jumbo_hold_size);
 ceiling_test=512*GB;allowed=458*GB;ios_va48_early();
 assert(ios_jumbo_hold_size==48*GB && ios_jumbo_hold_min==48*GB && ios_jumbo_hold_keep==48*GB && ios_jumbo_hold_base==allowed);
 uint64_t prev=attempts;ios_va48_early();assert(attempts==prev);
 ios_jumbo_hold_size=0;allowed=8*GB;ceiling_test=454*GB;ios_va48_early();assert(ios_jumbo_hold_base==allowed && ios_jumbo_hold_size==48*GB);
 puts("PASS");
}
