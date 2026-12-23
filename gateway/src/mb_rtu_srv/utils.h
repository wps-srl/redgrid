/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

#ifndef UTILS_H_
#define UTILS_H_

#define bool char
#define true 1
#define false 0

char *itoa(int value, char *string, int radix);
void swap_bytes(char *in, char *out);
double do_double(unsigned short a, unsigned short b, unsigned short c, unsigned short d, bool swap_word, bool swap_byte);
void dec2bin(long decimal, int *binary);
int bin2dec(int *bin, int len);
float do_float(unsigned short a, unsigned short b, bool swap_word, bool swap_byte);
long bin2long(char *binary);
unsigned long bin2ulong(char *binary);
//long catlong(int h, int l);
long do_long(unsigned short a, unsigned short b, bool swap_word, bool swap_byte);
unsigned long do_ulong(unsigned short a, unsigned short b, bool swap_word, bool swap_byte);

#endif

