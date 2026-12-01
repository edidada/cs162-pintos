# CS162 Memory：Pintos sbrk

基于已完成userprog的c6e7e8e独立分支edidada/hw-memory-sbrk，未改原userprog工作树。官方要求：https://cs162.org/static/hw/hw-memory/docs/sbrk/syscall-implementation/ 。该基础使用独立process控制块支持fork，因此heap_start/heap_break存入PCB，属于每进程状态。

ELF各可加载段末尾取最大页对齐地址作为空堆起点；sbrk返回旧break。用64位有符号中间值拒绝向下越界/用户地址溢出，按跨页边界分配零页及释放。增长途中遇内存耗尽、页表失败或既有映射则撤销本次新增映射，保持旧break及数据。fork复制堆界限并沿用已有深复制地址空间；退出统一释放页目录。

独立hw-memory-sbrk.yml仅在远端编译、运行QEMU并执行原回归。新增heap-contract验证页对齐、sbrk(0)、负增量下界、跨页增长/缩减、新页清零、fork隔离、16MiB机器下64MiB请求失败回滚及随后小请求成功。原有测试未改，仅将独立测试程序加入构建列表。现待首轮CI，不能视为已验证或整个Memory作业完成。用户态分配器仍在cs162-homework独立分支，此次没有直接移植其Linux动态链接测试。