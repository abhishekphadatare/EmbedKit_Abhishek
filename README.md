Ring Buffer – Embedded C Assignment

Name: Abhishek Phadatare

Company: Embed Square Solutions Pvt. Ltd.

About the Project

This project implements a Ring Buffer (Circular Buffer) using C programming.

A Ring Buffer is a FIFO (First In, First Out) data structure. It stores data in a fixed-size buffer and allows data to be written and read efficiently.

 How It Works

- The buffer has a capacity of 8 bytes.
- HEAD points to the next write position.
- TAIL points to the next read position.
- Data is read in the same order in which it was written.
- Writing is not allowed when the buffer is full.
- Reading is not allowed when the buffer is empty.
- Bitwise AND is used for circular movement of the buffer.

Programming Language

C (C99)

File

ringbuf.c – Contains the complete Ring Buffer implementation and test program.

Author

Abhishek Phadatare