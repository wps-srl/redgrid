/*
 * SPDX-FileCopyrightText: 2002 R. Lehrig
 * SPDX-FileCopyrightText: 2004 Zertrox GbR
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
/***************************************************************************
 *  cSerial.h
 *
 *  Derived from rlserial.h of rllib, part of pvbrowser
 *  (https://github.com/pvbrowser/pvb).
 *
 *  Original copyright notice:
 *    begin      : Sat Dec 21 2002
 *    copyright  : (C) 2002 by R. Lehrig
 *    email      : lehrig@t-online.de
 *
 *    RMOS implementation:
 *    Copyright  : (C) 2004 Zertrox GbR
 *    Written by : Alexander Feller
 *    Email      : feller@zertrox.de
 *
 *  This library is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU LESSER GENERAL PUBLIC LICENSE as
 *  published by the Free Software Foundation
 *
 *  Modified by WPS S.R.L.: converted from C++ to C and adapted for
 *  iec62056_srv.
 ***************************************************************************/
#ifndef cSerial_H_
#define cSerial_H_

#ifdef RLWIN32
#include <windows.h>
#endif

#ifdef RLUNIX
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#endif

#include <stdio.h>
#include <stdlib.h>

#include <stdio.h>



#define DWORD unsigned int


#define CBR_300 300
#define CBR_600 600
#define CBR_1200 1200
#define CBR_2400 2400
#define CBR_4800 4800
#define CBR_9600 9600
#define CBR_19200 19200
#define CBR_38400 38400
#define CBR_57600 57600
#define CBR_115200 115200


		int openDevice(char *devicename, int speed, int block, int rtscts, int bits, int stopbits, char parity);
		void closeDevice(void);
		DWORD write_serial(char data);
		DWORD send_serial(char data[]);
		DWORD read_serial(char data[], int length, int timeout);
		DWORD read_eof(char data[]);
		int set_baudrate(int baudrate);
		int reset_baudrate();
		int wait_timeout(int timeout);
		int readChar();


struct termios save_termios;


		int fTXContinueOnXoff;
		enum { RESET, RAW, CBREAK } ttystate;
		int ttysavefd;
		int fd, trace;




#endif // cSerial_H_INCLUDED
