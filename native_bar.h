#pragma once
#include "bar_policy.h"
#include <psp2kern/kernel/sysmem.h>
#include <psp2kern/kernel/sysroot.h>

static tai_hook_ref_t dev_ref,mode_ref,vol_ref;
static int ready,streaming,shell,flags=-1,mode=-1;
static int is_shell(void) {
    int pid=getv(shell);
    return pid>0 && pid==ksceKernelGetProcessId();
}
static tai_hook_ref_t wait_ref(tai_hook_ref_t *r) {
    for(unsigned i=0;i<200000;i++) {
        tai_hook_ref_t t=getv(*r);
        if(t) return t;
    }
    return 0;
}
static int read_word(const int *p) {
    int n;
    return p && ksceKernelCopyFromUser(&n,p,sizeof(n))>=0 ? n : -1;
}
static int write_word(int *p,int n) {
    if(p && ksceKernelCopyToUser(p,&n,sizeof(n))>=0) return 1;
    return 0;
}
static int get_device(int *p) {
    tai_hook_ref_t t=wait_ref(&dev_ref);
    if(!t) return -1;
    int rc=TAI_CONTINUE(int,t,p);
    if(is_shell()) putv(flags,rc>=0 ? read_word(p) : -1);
    return rc;
}
static int get_mode(int *p,int *muted,int *avls) {
    tai_hook_ref_t t=wait_ref(&mode_ref);
    if(!t) return -1;
    int rc=TAI_CONTINUE(int,t,p,muted,avls);
    if(!is_shell()) return rc;
    int m=rc>=0 ? read_word(p) : -1;
    putv(mode,m);
    if(getv(ready) && bar_allowed(1,getv(streaming),m,getv(flags))) {
        /* Only adjust the Shell's query result. Never clear AVLS or real mute. */
        if(write_word(p,1)) {
            if((getv(level)&MUTE) && muted && muted!=p && muted!=avls)
                write_word(muted,1);
        }
    }
    return rc;
}
static int get_volume(int *p) {
    tai_hook_ref_t t=wait_ref(&vol_ref);
    if(!t) return -1;
    int rc=TAI_CONTINUE(int,t,p);
    if(rc>=0 && getv(ready) && bar_allowed(is_shell(),getv(streaming),getv(mode),getv(flags))) {
        int step=(int)bar_step(getv(level));
        write_word(p,step);
    }
    return rc;
}
static void bar_install(void) {
    int a=taiHookFunctionExportForKernel(KERNEL_PID,&dev_ref,"SceAVConfig",0x79E0F03F,0x32A0CECF,get_device);
    int b=taiHookFunctionExportForKernel(KERNEL_PID,&vol_ref,"SceAVConfig",0x79E0F03F,0xFC227CC8,get_volume);
    int c=taiHookFunctionExportForKernel(KERNEL_PID,&mode_ref,"SceAVConfig",0x79E0F03F,0x830B950B,get_mode);
    putv(ready,a>=0 && b>=0 && c>=0);
}
static void bar_poll(unsigned now,unsigned live) {
    static unsigned refresh;
    if(now-refresh>=1000000) {
        int pid=ksceKernelSysrootGetShellPid();
        if(pid!=getv(shell)) {
            putv(shell,0);
            putv(flags,-1);
            putv(mode,-1);
            putv(shell,pid);
        }
        refresh=now;
    }
    putv(streaming,(int)live);
}
