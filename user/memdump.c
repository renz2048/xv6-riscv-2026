#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data);

int
main(int argc, char *argv[])
{
  if(argc == 1){
    printf("Example 1:\n");
    int a[2] = { 61810, 2025 };
    memdump("ii", (char*) a);
    
    printf("Example 2:\n");
    memdump("S", "a string");
    
    /*
    s 本身是一个 char *（指针），指向字符串 "another"
    &s 取的是指针变量 s 自己的地址（即 char **)，
    强转成 char *传给data
    */
    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *) &s);

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;
    
    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");
    
    printf("Example 4:\n");
    memdump("pihcS", (char*) &example);
    
    printf("Example 5:\n");
    memdump("sccccc", (char*) &example);
  } else if(argc == 2){
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while(n < sizeof(data)){
      int nn = read(0, data + n, sizeof(data) - n);
      if(nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data)
{
  // Your code here.
  int i = 0;
  char flag;
  //char cont[65];

  flag = fmt[i++];

  while (flag != '\0') {
    switch (flag) {
    case 'i':
      int xint;
      memcpy(&xint, data, 4);
      printf("%d\n", xint);
      data = data + 4;
      break;
    case 'p':
      int val;
      memcpy(&val, data, 8);
      printf("%x\n", val);
      data += 8;
      break;
    case 'h':
      uint16 ui;
      memcpy(&ui, data, 2);
      printf("%u\n", (uint32)ui);
      data = data + 2;
      break;
    case 'c':
      printf("%c\n", *data);
      data += 1;
      break;
    case 'S':
      printf("%s\n", data);
      break;
    case 's':
      char *ptr;
      /*
       * data = &s，&s是变量 s 自身在栈上的地址
       */
      memcpy(&ptr, data, 8);
      printf("%s\n", ptr);
      data = data + 8;
      break;
    default:
      printf("memdump do not suport %s\n", &flag);
      exit(1);
      break;
    }

    flag = fmt[i++];
  }
}