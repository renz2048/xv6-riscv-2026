# sleep

This exercise makes you familiar with writing a user program on xv6 and the `pause` system call\.
本练习让你熟悉在 xv6 上编写用户程序，以及 `pause` 系统调用。

> Implement a user\-level `sleep` program for xv6, along the lines of the UNIX sleep command\. Your `sleep` should pause for a user\-specified number of ticks\. A tick is a notion of time defined by the xv6 kernel, namely the time between two interrupts from the timer chip\. Your solution should be in the file `user/sleep.c`\.
> 为 xv6 实现一个用户级的 `sleep` 程序，沿用 UNIX 中 sleep 命令的思路。你的 `sleep` 应当暂停用户指定的时钟滴答数（tick 数）。一个 tick 是 xv6 内核定义的时间概念，即定时器芯片两次中断之间的时间。你的实现应放在文件 `user/sleep.c` 中。
> 
> 

Some hints:
一些提示：

- Before you start coding, read Chapter 1 of the [xv6 book](https://pdos.csail.mit.edu/6.S081/2025/xv6/book-riscv-rev5.pdf)\.
- 在开始编码之前，请阅读 [xv6 book](https://pdos.csail.mit.edu/6.S081/2025/xv6/book-riscv-rev5.pdf) 的第 1 章。

- Put your code in `user/sleep.c`\. Look at some of the other programs in `user/` \(e\.g\., `user/echo.c`, `user/grep.c`, and `user/rm.c`\) to see how command\-line arguments are passed to a program\.
- 将你的代码放在 `user/sleep.c` 中。参考 `user/` 目录下的一些其他程序（例如 `user/echo.c`、`user/grep.c` 和 `user/rm.c`）以了解如何向程序传递命令行参数。

- Add your `sleep` program to `UPROGS` in Makefile; once you've done that, `make qemu` will compile your program and you'll be able to run it from the xv6 shell\.
- 将你的 `sleep` 程序添加到 Makefile 的 `UPROGS` 中；完成这一步后，`make qemu` 会编译你的程序，你就可以在 xv6 shell 中运行它了。

- If the user forgets to pass an argument, sleep should print an error message\.
- 如果用户忘记传入参数，sleep 应该打印一条错误信息。

- The command\-line argument is passed as a string; you can convert it to an integer using `atoi` \(see `user/ulib.c`\)\.
- 命令行参数以字符串形式传入；你可以使用 `atoi`（参见 `user/ulib.c`）将其转换为整数。

- Use the system call `pause()`\.
- 使用系统调用 `pause()`。

- See `kernel/sysproc.c` for the xv6 kernel code that implements the `pause()` system call \(look for `sys_pause`\), `user/user.h` for the C definition of `pause()` callable from a user program, and `user/usys.S` for the assembler code that jumps from user code into the kernel for `pause()`\.
- 在 `kernel/sysproc.c` 中查看实现 `pause()` 系统调用的 xv6 内核代码（查找 `sys_pause`），在 `user/user.h` 中查看用户程序可调用的 `pause()` 的 C 定义，在 `user/usys.S` 中查看从用户代码跳转到内核以执行 `pause()` 的汇编代码。

- Look at Kernighan and Ritchie's book *The C programming language \(second edition\)* \(K\&R\) to learn about C\.
- 阅读 Kernighan 和 Ritchie 所著的《*C 程序设计语言（第二版）*》（K&R）以学习 C 语言。

Run the program from the xv6 shell:
在 xv6 shell 中运行该程序：

```Bash
$ **make qemu**
$ **make qemu**
      ...
      ...
      init: starting sh
      init: starting sh
$ **sleep 10**
$ **sleep 10**
      (nothing happens for a little while)
      (nothing happens for a little while)
      $
      $
```

Your program should pause when run as shown above\. Run `make grade` in your command line \(outside of qemu\) to see if you pass the sleep tests\.
你的程序在如上所示方式运行时应当暂停。在你的命令行中运行 `make grade`（在 qemu 之外）以查看是否通过了 sleep 的测试。

Note that `make grade` runs all tests, including the ones for the tasks below\. If you want to run the grade tests for one task, type:
注意 `make grade` 会运行所有测试，包括下面任务的测试。如果只想运行单个任务的评分测试，请输入：

```Bash
$ ./grade-lab-util sleep
$ ./grade-lab-util sleep
```

This will run the grade tests that match "sleep"\. Or, you can type:
这将运行匹配 "sleep" 的评分测试。或者，你也可以输入：

```Bash
$ make GRADEFLAGS=sleep grade
$ make GRADEFLAGS=sleep grade
```

which does the same\.
效果相同。


