

// The 3 most important representations of numbers
// - 1.) Unsigned - representing numbers greater than or equal to 0
// - 2.) Two's complement - most common way to represent signed integers
//   that is numbers that may be either positive or negative
// - 3.) Floating-point - representing real numbers for example: 10.225



// Computer representations use a limited number of bits to encode a number,
// and hence some operations can overflow when the results are too large to be rep-
// resented.

// #include <stdio.h>

// int main()
// {
//     int bigNum = 200 * 300 * 400 * 500;

//     printf("%d\n", bigNum);

//     return 0;
// }


// representations—integer representations can encode a compar-
// atively small range of values, but do so precisely, while floating-point representa-
// tions can encode a wide range of values, but only approximately.

// Rather than accessing individual bits in memory, most computers use blocks of
// 8 bits, or bytes, as the smallest addressable unit of memory. A machine-level
// program views memory as a very large array of bytes, referred to as virtual
// memory.

// Every byte of memory is identified by a unique number, known as its
// address, and the set of all possible addresses is known as the virtual address space.

// Instead, we write bit patterns as base-16, or hexadecimal numbers.
// Hexadecimal (or simply “hex”) uses digits ‘0’ through ‘9’ along with characters
// ‘A’ through ‘F’ to represent 16 possible values. Figure 2.2 shows the decimal and
// binary values associated with the 16 hexadecimal digits. Written in hexadecimal,
// the value of a single byte can range from 0016 to FF16.
// In C, numeric constants starting with 0x or 0X are interpreted as being in
// hexadecimal. The characters ‘A’ through ‘F’ may be written in either upper- or
// lowercase. For example, we could write the number FA1D37B16 as 0xFA1D37B, as
// 0xfa1d37b, or even mixing upper- and lowercase (e.g., 0xFa1D37b). We will use
// the C notation for representing hexadecimal values in this book.

// A common task in working with machine-level programs is to manually con-
// vert between decimal, binary, and hexadecimal representations of bit patterns.


// Hex digit 01234567
// Decimal value 01234567
// Binary value 0000 0001 0010 0011 0100 0101 0110 0111
// Hex digit 8 9 A B C D E F
// Decimal value 8 9 10 11 12 13 14 15
// Binary value 1000 1001 1010 1011 1100 1101 1110 1111

// PRACTICE PROBLEM
// Perform the following number conversions:
// A. 0x25B9D2 to binary
// B. binary 1010111001001001 to hexadecimal
// C. 0xA8B3D to binary
// D. binary 1100100010110110010110 to hexadecimal

// To avoid the vagaries of relying on “typical” sizes and different compiler set-
// tings, ISO C99 introduced a class of data types where the data sizes are fixed

// regardless of compiler and machine settings. Among these are data types int32_t
// and int64_t, having exactly 4 and 8 bytes, respectively. Using fixed-size integer

// types is the best way for programmers to have close control over data represen-
// tations.




