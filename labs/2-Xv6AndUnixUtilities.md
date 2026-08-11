# sleep

This exercise makes you familiar with writing a user program on xv6 and the `pause` system call\.
本练习让你熟悉在 xv6 上编写用户程序，以及 `pause` 系统调用。

> Implement a user\-level `sleep` program for xv6, along the lines of the UNIX sleep command\. Your `sleep` should pause for a user\-specified number of ticks\. A tick is a notion of time defined by the xv6 kernel, namely the time between two interrupts from the timer chip\. Your solution should be in the file `user/sleep.c`\.
> 为 xv6 实现一个用户级的 `sleep` 程序，沿用 UNIX 中 sleep 命令的思路。你的 `sleep` 应当暂停用户指定的时钟滴答数（tick 数）。一个 tick 是 xv6 内核定义的时间概念，即定时器芯片两次中断之间的时间。你的实现应放在文件 `user/sleep.c` 中。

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
$ make qemu
...
init: starting sh
$ sleep 10
(nothing happens for a little while)
$
```

Your program should pause when run as shown above\. Run `make grade` in your command line \(outside of qemu\) to see if you pass the sleep tests\.
你的程序在如上所示方式运行时应当暂停。在你的命令行中运行 `make grade`（在 qemu 之外）以查看是否通过了 sleep 的测试。

Note that `make grade` runs all tests, including the ones for the tasks below\. If you want to run the grade tests for one task, type:
注意 `make grade` 会运行所有测试，包括下面任务的测试。如果只想运行单个任务的评分测试，请输入：

```Bash
$ ./grade-lab-util sleep
```

This will run the grade tests that match "sleep"\. Or, you can type:
这将运行匹配 "sleep" 的评分测试。或者，你也可以输入：

```Bash
$ make GRADEFLAGS=sleep grade
```

which does the same\.
效果相同。

# sixfive (moderate)

In this exercise you'll use the system calls open and read, C strings, and processing text files in C.
在本练习中，你将使用系统调用 open 和 read、C 字符串，以及在 C 中处理文本文件。

> For each input file, sixfive must print all the numbers in the file that are multiples of 5 or 6. Number are a sequence of decimal digits separated by characters in the string " -\r\t\n./,". Thus, for the six in "xv6" sixfive shouldn't print 6 but, for example, "/6," it should.
> 对于每个输入文件，sixfive 必须打印文件中所有 5 或 6 的倍数的数字。数字是由字符串 " -\r\t\n./," 中的字符分隔的十进制数字序列。因此，"xv6" 中的 6（属于单词的一部分）不应被打印，而例如 "/6," 中的 6 则应当被打印。

The following example illustrates sixfive's behavior:
下面的示例说明了 sixfive 的行为：

```Shell
    $ sixfive sixfive.txt
    5
    100
    18
    6
    $
```

Some hints:
一些提示：

* Read the input file a character at the time
* 一次读取输入文件的一个字符
* You can test if a character matches any of the separators using `strchr` (see user/ulib.c).
* 你可以使用 `strchr`（参见 user/ulib.c）来检测某个字符是否为分隔符。
* Start and end of file are implicit separators.
* 文件开头和结尾是隐含的分隔符。

# memdump ([easy](https://pdos.csail.mit.edu/6.1810/2025/labs/guidance.html))

This exercise will give you more practice using C pointers. Before starting read section 5.1 (Pointers and addresses) through 5.6 (Pointer arrays) and 6.4 (pointers to structures) in "The C programming language (second edition)" by Kernighan and Ritchie (K&R).
本练习将让你进一步练习使用 C 指针。开始之前，请阅读 Kernighan 和 Ritchie 所著《*C 程序设计语言（第二版）*》（K&R）一书的 5.1 节（Pointers and addresses）至 5.6 节（Pointer arrays）以及 6.4 节（pointers to structures）。

Have a look at `user/memdump.c`. Your job is to implement the function `memdump(char *fmt, char *data)`. `memdump()`'s purpose is to print the contents of the memory pointed to by data in the format described by the fmt argument. The format is a C string. Each character of the string indicates how to print successive parts of the data. Thus, for example, a C struct with multiple fields can be printed with a format string containing multiple characters.
请查看 `user/memdump.c`。你的任务是实现函数 `memdump(char *fmt, char *data)`。`memdump()` 的目的是按照 fmt 参数所描述的格式，打印 data 所指向内存的内容。格式是一个 C 字符串。字符串中的每个字符指明了如何打印数据的各个连续部分。因此，例如，一个具有多个字段的 C 结构体可以用包含多个字符的格式字符串来打印。

Your memdump() should handle the following format characters:
你的 memdump() 应当能处理以下格式字符：

* i: print the next 4 bytes of the data as a 32-bit integer, in decimal.
* i：以十进制形式将数据的下一个 4 字节作为一个 32 位整数打印。
* p: print the next 8 bytes of the data as a 64-bit integer, in hex.
* p：以十六进制形式将数据的下一个 8 字节作为一个 64 位整数打印。
* h: print the next 2 bytes of the data as a 16-bit integer, in decimal.
* h：以十进制形式将数据的下一个 2 字节作为一个 16 位整数打印。
* c: print the next 1 byte of the data as an 8-bit ASCII character.
* c：将数据的下一个 1 字节作为一个 8 位 ASCII 字符打印。
* s: the next 8 bytes of the data contain a 64-bit pointer to a C string; print the string.
* s：数据的下一个 8 字节包含一个指向 C 字符串的 64 位指针；打印该字符串。
* S: the rest of the data contains the bytes of a null-terminated C string; print the string.
* S：数据的其余部分包含一个以空字符结尾的 C 字符串的字节；打印该字符串。

Feel free to use C's `printf()` in your `memdump()`.
在你的 `memdump()` 中可以自由使用 C 的 `printf()`。

The `memdump` program, if executed with no arguments, calls memdump() with some example format strings and data. If memdump() is correctly implemented, the output will be:
如果 `memdump` 程序执行时没有带参数，它将使用一些示例格式字符串和数据调用 memdump()。如果 memdump() 实现正确，输出将是：

```
$ memdump
Example 1:
61810
2025
Example 2:
a string
Example 3:
another
Example 4:
BD0
1819438967
100
z
xyzzy
Example 5:
hello
w
o
r
l
d
```

You will likely get a different hex address for the first line of the Example 4 output.
你可能会得到一个不同的十六进制地址，作为示例 4 输出的第一行。

If the `memdump` program is invoked with an argument, it will read its standard input up to an end of file, and then call `memdump()` with the format and input data. So, once `memdump()` is implemented:
如果 `memdump` 程序被调用时带有一个参数，它将读取其标准输入直到文件结束，然后用该格式和输入数据调用 `memdump()`。因此，一旦 `memdump()` 实现完成：

```
$ echo deadc0de | memdump hhcccc
25956
25697
c
0
d
e
$ echo deadc0de | memdump p
64616564
$
```

> Implement `memdump()`.
> 实现 `memdump()`

# find ([moderate](https://pdos.csail.mit.edu/6.S081/2025/labs/guidance.html))

This exercise explores pathnames and directories, and the system calls open, read, and fstat.
本练习探索路径名和目录，以及系统调用 open、read 和 fstat。

> Write a simple version of the UNIX find program for xv6: find all the files in a directory tree with a specific name. Your solution should be in the file user/find.c.
> 为 xv6 编写一个简化版的 UNIX find 程序：在目录树中查找具有特定名称的所有文件。你的实现应放在文件 user/find.c 中。

Some hints:
一些提示：

* Look at user/ls.c to see how to read a directory.
* 查看 user/ls.c 以了解如何读取目录。
* Use recursion to allow find to descend into sub-directories.
* 使用递归，使得 find 能够进入子目录。
* Don't recurse into "." and "..".
* 不要递归进入 "." 和 ".."。
* Each time you invoke `make qemu`, it will build a new fs.img, removing files created in a previous run. If you would like to start qemu with the file system from a previous use `make qemu-fs`.
* 每次调用 `make qemu` 时，它都会构建一个新的 fs.img，删除之前运行中创建的文件。如果你想使用上次的文件系统启动 qemu，请改用 `make qemu-fs`。
* You'll need to use C strings. Have a look at K&R (the C book), for example Section 5.5.
* 你将需要使用 C 字符串。请参考 K&R（C 语言经典教材），例如第 5.5 节。
* Note that == does not compare strings as in Python. Use `strcmp()` instead.
* 注意 == 不像 Python 中那样比较字符串。请改用 `strcmp()`。
* Add the program to UPROGS in Makefile.
* 将该程序添加到 Makefile 的 UPROGS 中。

Your solution should produce the following output (when the file system contains the files `b`, `a/b` and `a/aa/b`):
你的实现应当产生以下输出（当文件系统中包含文件 `b`、`a/b` 和 `a/aa/b` 时）：

```Shell
    $ make qemu
    ...
    init: starting sh
    $ echo > b
    $ mkdir a
    $ echo > a/b
    $ mkdir a/aa
    $ echo > a/aa/b
    $ find . b
    ./b
    ./a/b
    ./a/aa/b
    $
```

Run `make grade` to see what our tests think.
运行 `make grade` 来查看我们的测试结果。
