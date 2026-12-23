/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/*
 * utils.cpp
 *
 */

#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>


char *itoa(int value, char *string, int radix)
{
  char tmp[33];
  char *tp = tmp;
  int i;
  unsigned v;
  int sign;
  char *sp;

  if (radix > 36 || radix <= 1)
  {
    return 0;
  }

  sign = (radix == 10 && value < 0);
  if (sign)
    v = -value;
  else
    v = (unsigned)value;
  while (v || tp == tmp)
  {
    i = v % radix;
    v = v / radix;
    if (i < 10)
      *tp++ = i+'0';
    else
      *tp++ = i + 'a' - 10;
  }

  if (string == 0)
    string = (char *)malloc((tp-tmp)+sign+1);
  sp = string;

  if (sign)
    *sp++ = '-';
  while (tp > tmp)
    *sp++ = *--tp;
  *sp = 0;
  return string;
}

void repl(char *s, char o, char n)
{
// replaces character o with character n in string s
	int i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == o)
			s[i] = n;
		i++;
	}
}

void swap_bytes(char *in, char *out)		// swaps pairs of 8 bits in a 16 bit string
{
		int i;
		for (i=0; i<8; i++)
			out[i] = in[i+8];
		for (i=8; i<16; i++)
			out[i] = in[i-8];
		out[16] = '\0';
}

double do_double(unsigned short a, unsigned short b, unsigned short c, unsigned short d, bool swap_word, bool swap_byte)
{
    //char s0[16];
    //if (swapped) sprintf(s0, "%X%X%X%X", d, c, b, a);
    //else sprintf(s0, "%X%X%X%X", a, b, c, d);

    char sa[17];
    char sb[17];
    char sc[17];
    char sd[17];
    char bsa[17];
    char bsb[17];
    char bsc[17];
    char bsd[17];
    itoa (a, sa, 2);		// in resultString binary
    itoa (b, sb, 2);
    itoa (c, sc, 2);
    itoa (d, sd, 2);
		sprintf(bsa, "%016s", sa);
		sprintf(bsb, "%016s", sb);
		sprintf(bsc, "%016s", sc);
		sprintf(bsd, "%016s", sd);
		repl(bsa, ' ', '0');
		repl(bsb, ' ', '0');
		repl(bsc, ' ', '0');
		repl(bsd, ' ', '0');

    if (swap_byte)		// swap i byte
    {
			char bsa0[17];
			char bsb0[17];
			char bsc0[17];
			char bsd0[17];
			strcpy(bsa0, bsa);
			strcpy(bsb0, bsb);
			strcpy(bsc0, bsc);
			strcpy(bsd0, bsd);
			swap_bytes(bsa0, bsa);
			swap_bytes(bsb0, bsb);
			swap_bytes(bsc0, bsc);
			swap_bytes(bsd0, bsd);
    }

    char s[65];
    if (swap_word)
    {
			strcpy(s, bsd);
			strcat(s, bsc);
			strcat(s, bsb);
			strcat(s, bsa);
    }
    else
    {
			strcpy(s, bsa);
			strcat(s, bsb);
			strcat(s, bsc);
			strcat(s, bsd);
    }
    s[64] = '\0';

// sign
	int sign;
	if (s[0] == '0')
		sign = 1;
	else
		sign = -1;

// exponent
	char s_exp[12];
	int i, j, k;
	for (i = 0; i < 11; i++)
		s_exp[i] = s[i+1];
	s_exp[11] = '\0';

	int v_exp = 0;
	for (j = 0; j < 11; j++)
	{
		if (s_exp[j] == '1')
			v_exp = v_exp + pow(2, 10-j);
	}

// mantissa
	char s_man[53];
	for (i = 0; i < 52; i++)
		s_man[i] = s[i+12];
	s_man[52] = '\0';

	double v_man = 1.0;
	for (k = 0; k < 52; k++)
	{
		if (s_man[k] == '1')
			v_man = v_man + pow(2.0, -(k+1));
	}

	double dv = sign * pow(2, v_exp - 1023) * v_man;
	return dv;
}

void dec2bin(long decimal, int *binary){
  int  k=0, n=0, remain;
  int temp[16]={0000000000000000};
  do{
    remain    = decimal % 2;
    decimal   = decimal / 2;
    temp[k++] = remain;
  } while (decimal > 0);
  k=15;
  while (k >= 0){
    binary[n] = temp[k];
    k=k-1;
    n=n+1;
  }
}

int bin2dec(int *bin, int len){
	int b, sum=0;
	float p, val=0;
  int i;
	for (i = 0; i < len; i++){
		p = pow(2,len-i-1);
		b = bin[i];
		val= p* b;
		sum = sum + val;
	}
	return sum;
}

float do_float(unsigned short a, unsigned short b, bool swap_word, bool swap_byte)
{
	char sa[17];
	char sb[17];
	char bsa[17];
	char bsb[17];
	itoa(a, sa, 2);
	itoa(b, sb, 2);
	sprintf(bsa, "%016s", sa);
	sprintf(bsb, "%016s", sb);
	repl(bsa, ' ', '0');
	repl(bsb, ' ', '0');

	if (swap_byte)		// swap i byte
	{
		char bsa0[17];
		char bsb0[17];
		strcpy(bsa0, bsa);
		strcpy(bsb0, bsb);
		swap_bytes(bsa0, bsa);
		swap_bytes(bsb0, bsb);
	}

	char s[33];
	if (swap_word)
	{
		strcpy(s, bsb);
		strcat(s, bsa);
	}
	else
	{
		strcpy(s, bsa);
		strcat(s, bsb);
	}
	s[32] = '\0';

// sign
	int sign;
	if (s[0] == '0')
		sign = 1;
	else
		sign = -1;

// exponent
	char s_exp[9];
	int i;
	for (i = 0; i < 8; i++)
		s_exp[i] = s[i+1];
	s_exp[8] = '\0';

	int v_exp = 0;
	int j;
	for (j = 0; j < 8; j++)
	{
		if (s_exp[j] == '1')
			v_exp = v_exp + pow(2, 7-j);
	}

// mantissa
	char s_man[24];
	for (i = 0; i < 23; i++)
		s_man[i] = s[i+9];
	s_man[23] = '\0';

	float v_man = 1.0;
	int k;
	for (k = 0; k < 23; k++)
	{
		if (s_man[k] == '1')
			v_man = v_man + pow(2.0, -(k+1));
	}

	float dv = sign * pow(2, v_exp - 127) * v_man;
	return dv;
}

long bin2long(char *binary)
{
	long final = 0;
	unsigned long po = 0x80000000;
	int i;
	for (i = 0; i < 32; i++)
	{
		final = final + (binary[i] - 0x30) * po;
		po = po / 2;
	}
	return final;
}

unsigned long bin2ulong(char *binary)
{
	unsigned long fin = 0;
	unsigned long po = 0x80000000;
	int i;
	for (i = 0; i < 32; i++)
	{
		fin = fin + (binary[i] - 0x30) * po;
		po = po / 2;
	}
	return fin;
}

/*
long catlong(int h, int l)
{
	int hb[16]={0000000000000000};
	int lb[16]={0000000000000000};
	int btot[32];
	long fin;
	dec2bin(h,hb);
	dec2bin(l,lb);

	for(int i=0;i<16;i++)
		  btot[i]=hb[i];
	for(int i=16;i<32;i++)
  	  btot[i]=lb[i-16];
	fin = bin2long(btot);
	return fin;
}
*/


long do_long(unsigned short a, unsigned short b, bool swap_word, bool swap_byte)
{
	char sa[17];
	char sb[17];
	char bsa[17];
	char bsb[17];
	itoa(a, sa, 2);
	itoa(b, sb, 2);
	sprintf(bsa, "%016s", sa);
	sprintf(bsb, "%016s", sb);
	repl(bsa, ' ', '0');
	repl(bsb, ' ', '0');

	if (swap_byte)		// swap i byte
	{
		char bsa0[17];
		char bsb0[17];
		strcpy(bsa0, bsa);
		strcpy(bsb0, bsb);
		swap_bytes(bsa0, bsa);
		swap_bytes(bsb0, bsb);
	}

	char s[33];
	if (swap_word)
	{
		strcpy(s, bsb);
		strcat(s, bsa);
	}
	else
	{
		strcpy(s, bsa);
		strcat(s, bsb);
	}
	s[32] = '\0';

	return bin2long(s);
}
/*
//temporary
unsigned long do_ulong(unsigned short a, unsigned short b, bool swap_word, bool swap_byte)
{
  unsigned long v;
	if (swap_word)
    v = a * 65536 + b;
	else
    v = b * 65536 + a;

  return v;
}
*/

unsigned long do_ulong(unsigned short a, unsigned short b, bool swap_word, bool swap_byte)
{
	char sa[17];
	char sb[17];
	char bsa[17];
	char bsb[17];
	itoa(a, sa, 2);
	itoa(b, sb, 2);
	sprintf(bsa, "%016s", sa);
	sprintf(bsb, "%016s", sb);
	repl(bsa, ' ', '0');
	repl(bsb, ' ', '0');

	if (swap_byte)		// swap i byte
	{
		char bsa0[17];
		char bsb0[17];
		strcpy(bsa0, bsa);
		strcpy(bsb0, bsb);
		swap_bytes(bsa0, bsa);
		swap_bytes(bsb0, bsb);
	}

	char s[33];
	if (swap_word)
	{
		strcpy(s, bsb);
		strcat(s, bsa);
	}
	else
	{
		strcpy(s, bsa);
		strcat(s, bsb);
	}
	s[32] = '\0';

	return bin2ulong(s);
}

