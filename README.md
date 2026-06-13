Ring Buffer Implementation

Author : Farzana

Description : This project implements a Ring Buffer (Circular Buffer) using Embedded C.

The buffer stores uint8_t data with a fixed size of 8 bytes and supports FIFO (First In First Out) operations.

Features :

* Buffer Initialization
* Write Operation
* Read Operation
* Buffer Full Check
* Buffer Empty Check
* Count Stored Elements

Files : ringbuf.c

Implements Ring Buffer using :

* RB_Init()
* RB_IsFull()
* RB_IsEmpty()
* RB_Write()
* RB_Read()
* RB_Count()

Compile : gcc -Wall -std=c99 ringbuf.c -o ringbuf

Run : ./ringbuf

