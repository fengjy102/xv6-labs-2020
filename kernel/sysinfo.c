
#include "types.h"
#include "param.h"
#include "proc.h"
#include "spinlock.h"
#include "defs.h"
#include "sysinfo.h"
#include "syscall.h"


// 收集系统信息
uint64
sys_sysinfo(void) {
    struct sysinfo info;
    kama_freebytes(&info.freemem);	// 获取空闲内存
    kama_procnum(&info.nproc);		// 获取进程数量

    //获取用户虚拟地址
    uint64 dstaddr;
    argaddr(0, &dstaddr);

    //从内核空间拷贝数据到用户空间
    if (copyout(myproc()->pagetable, dstaddr, (char*)&info, sizeof info) < 0)
        return -1;

    return 0;
}