/*
 * SPDX-FileCopyrightText: 2002 R. Lehrig
 * SPDX-FileCopyrightText: 2004 Zertrox GbR
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
/***************************************************************************
 *  cSerial.c
 *
 *  Derived from rlserial.cpp of rllib, part of pvbrowser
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


#include "cSerial.h"

#define DWORD unsigned int

//CONSTRUCTOR
/*cSerial::cSerial()
{
	error = 0;
}

cSerial::cSerial(int tx)
{
     error = 0;
     fTXContinueOnXoff = tx;
}*/



//SETUP SERIAL PORT AND SPEED
int openDevice(char *devicename, int speed, int block, int rtscts, int bits, int stopbits, char parity)
{
#ifdef RLUNIX
  struct termios buf;

  if(fd == -1) return -1;
  fd = open(devicename, O_RDWR | O_NOCTTY | O_NDELAY);
  if(fd < 0) { return -1; }

  //signal(SIGINT, sighandler);

  if(tcgetattr(fd, &save_termios) < 0) { return -1; }
  buf = save_termios;
  buf.c_cflag = speed | CLOCAL | CREAD;
  if(rtscts   == 1)  buf.c_cflag |= CRTSCTS;
  else if (fTXContinueOnXoff == 1) buf.c_iflag |= IXOFF;

  int controlbits = TIOCM_DTR;
  ioctl(fd, TIOCMBIC, &controlbits);

  if(bits     == 7)  buf.c_cflag |= CS7;
  else               buf.c_cflag |= CS8;
  if(stopbits == 2)  buf.c_cflag |= CSTOPB;
  if(parity == 'O')  buf.c_cflag |= (PARENB | PARODD);
  if(parity == 'E') buf.c_cflag |= PARENB;
  buf.c_lflag = IEXTEN; //ICANON;
  buf.c_oflag     = OPOST;
  buf.c_cc[VMIN]  = 1;
  buf.c_cc[VTIME] = 0;
#ifndef PVMAC
  buf.c_line      = 0;
#endif
  buf.c_iflag     = IGNBRK | IGNPAR | IXANY;
  if(tcsetattr(fd, TCSAFLUSH, &buf) < 0) { return -1; }
  //if(tcsetattr(fd, TCSANOW, &buf) < 0) { return -1; }
  ttystate = RAW;
  ttysavefd = fd;
  if(block == 1) fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) & ~O_NONBLOCK);
  tcflush(fd,TCIOFLUSH);
  return 0;
#endif

#ifdef RLWIN32
	//SELECT BAUD RATE
	if(speed == B50     ) baudrate = 50;
	if(speed == B75     ) baudrate = 75;
	if(speed == B110    ) baudrate = CBR_110;
	if(speed == B134    ) baudrate = 134;
	if(speed == B150    ) baudrate = 150;
	if(speed == B200    ) baudrate = 200;
	if(speed == B300    ) baudrate = CBR_300;
	if(speed == B600    ) baudrate = CBR_600;
	if(speed == B1200   ) baudrate = CBR_1200;
	if(speed == B1800   ) baudrate = 1800;
	if(speed == B2400   ) baudrate = CBR_2400;
	if(speed == B4800   ) baudrate = CBR_4800;
	if(speed == B9600   ) baudrate = CBR_9600;
	if(speed == B19200  ) baudrate = CBR_19200;
	if(speed == B38400  ) baudrate = CBR_38400;
	if(speed == B57600  ) baudrate = CBR_57600;
	if(speed == B115200 ) baudrate = CBR_115200;
	if(speed == B230400 ) baudrate = 230400;
	if(speed == B460800 ) baudrate = 460800;
	if(speed == B500000 ) baudrate = 500000;
	if(speed == B576000 ) baudrate = 576000;
	if(speed == B921600 ) baudrate = 921600;
	if(speed == B1000000) baudrate = 1000000;
	if(speed == B1152000) baudrate = 1152000;
	if(speed == B1500000) baudrate = 1500000;
	if(speed == B2000000) baudrate = 2000000;
	if(speed == B2500000) baudrate = 2500000;
	if(speed == B3000000) baudrate = 3000000;
	if(speed == B3500000) baudrate = 3500000;
	if(speed == B4000000) baudrate = 4000000;

	//OPEN COM PORT
	serialHandle = CreateFile(devicename, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

	//Throw error if com port does not exist
	if (serialHandle == INVALID_HANDLE_VALUE)
	{
		if(GetLastError() == ERROR_FILE_NOT_FOUND)
			printf("ERROR: serial port does not exist\n");
		else
			printf("ERROR: invalid handle");
		error = -1;
	}

	//SET SERIAL PARAMETERS
	if (error == 0)
	{
		DCB dcbParamaters = {0};
		dcbParamaters.DCBlength = sizeof(dcbParamaters);

		if (!GetCommState(serialHandle, &dcbParamaters))
		{
			printf("ERROR: error getting state\n");
			error = -1;
		}

		//use chosen baud rate and standart settings, change these if required
	  dcbParamaters.fOutxCtsFlow  = 0;           // CTS output flow control
		if (rtscts == 1) dcbParamaters.fOutxCtsFlow = 1; else dcbParamaters.fOutxCtsFlow = 0;

		dcbParamaters.BaudRate = baudrate;
		dcbParamaters.ByteSize = bits;

		dcbParamaters.StopBits = ONESTOPBIT;  // 0,1,2 = 1, 1.5, 2
		if(stopbits == 2) dcbParamaters.StopBits = TWOSTOPBITS;

		dcbParamaters.Parity = 0;           // 0-4=no,odd,even,mark,space
		if (parity == 'O') dcbParamaters.Parity = 1;
		if (parity == 'E') dcbParamaters.Parity = 2;

		dcbParamaters.fTXContinueOnXoff = fTXContinueOnXoff;

		if(!SetCommState(serialHandle, &dcbParamaters))
		{
				printf("ERROR: error setting state\n");
				error = -1;
		}
	}

	//SET TIMEOUTS
	if (error == 0)
	{
		COMMTIMEOUTS timeout = {0};

		timeout.ReadIntervalTimeout = 2000;
		timeout.ReadTotalTimeoutMultiplier = 100;
		timeout.ReadTotalTimeoutConstant = 500;
		timeout.WriteTotalTimeoutConstant = 500;
		timeout.WriteTotalTimeoutMultiplier = 100;

		if(!SetCommTimeouts(serialHandle, &timeout))
		{
			printf("ERROR: timeout error\n");
			error = -1;
		}
	}
	return error;
#endif

}

int set_baudrate(int baudrate)
{
#ifdef RLWIN32
	DCB dcbParamaters = {0};
	error = 0;
	dcbParamaters.DCBlength = sizeof(dcbParamaters);

	if (!GetCommState(serialHandle, &dcbParamaters))
	{
		printf("ERROR: error getting state\n");
		error = -1;
	}

	//use chosen baud rate and standart settings, change these if required
	dcbParamaters.BaudRate = baudrate;

	if(!SetCommState(serialHandle, &dcbParamaters))
	{
			printf("ERROR: error setting state\n");
			error = -1;
	}
	return error;
#endif

#ifdef RLUNIX
  struct termios buf;
  int speed;
	//SELECT BAUD RATE
	if(baudrate == CBR_300   ) speed = B300;
	if(baudrate == CBR_600   ) speed = B600;
	if(baudrate == CBR_1200  ) speed = B1200;
	if(baudrate == CBR_9600  ) speed = B9600;
	if(baudrate == CBR_19200 ) speed = B19200;
	if(baudrate == CBR_38400 ) speed = B38400;
	if(baudrate == CBR_57600 ) speed = B57600;
	if(baudrate == CBR_115200 ) speed = B115200;

  if(tcgetattr(fd, &save_termios) < 0) { return -1; }
  buf = save_termios;
  buf.c_cflag = speed | CLOCAL | CREAD;
  if(tcsetattr(fd, TCSAFLUSH, &buf) < 0) { return -1; }

  return 1;
#endif

}

int reset_baudrate(int baudrate)	// reset to the initial baudrate
{
	set_baudrate(baudrate);
	return 1;
}

//CLOSE PORT, do this at end of program otherwise the comport may get stuck open
void closeDevice(void)
{
#ifdef RLUNIX
  if(fd == -1) return -1;
  //if(::tcsetattr(fd,TCSAFLUSH,&save_termios) < 0) return -1;
  if(tcsetattr(fd,TCSANOW,&save_termios) < 0) return -1;
  close(fd);
  ttystate = RESET;
  fd = -1;
  return 0;
#endif

#ifdef RLWIN32
  CloseHandle(serialHandle);
  return 0;
#endif
}

//SEND A SINGLE CHARACTER
DWORD write_serial(char data)
{
#ifdef RLUNIX
	unsigned char uchar = (unsigned char)data;
  int ret;
  if(fd == -1) return -1;
  if(trace == 1) printf("writeChar %d\n",(int)uchar);
  ret = write(fd,&uchar,1);
  if(ret < 0) return -1;
  //tcflush(fd, TCIOFLUSH);
  return ret;
#endif

#ifdef RLWIN32
    char buf[1] = {data};
       DWORD dwBytesWrite = 0;

    if(!WriteFile(serialHandle, buf, 1, &dwBytesWrite, NULL))
    {
        printf("ERROR: write error\n");
    }
    return dwBytesWrite;
#endif
}

//SEND STRING, or any array of bytes
DWORD send_serial(char data[])
{
	DWORD dwBytesWrite = 0;
	while (*data)
		dwBytesWrite = dwBytesWrite + write_serial(*data++);

	return dwBytesWrite;
}

DWORD read_serial(char data[], int length, int timeout)
{
#ifdef RLUNIX

  int c, retlen;

    int i;
  retlen = 0;
  for(i=0; i<length; i++)
  {
    if(timeout >= 0)
    {
      if(wait_timeout(timeout) == 0) break; // timeout
    }
    c = readChar();
    if(c < 0) return c;
    data[i] = (unsigned char) c;
    retlen = i+1;
  }
  if(retlen <= 0) return -1;
  sleep(2);
  tcflush(fd,TCIOFLUSH);
  return retlen;
#endif

#ifdef RLWIN32
	DWORD dwBytes = 0;

	if (!ReadFile(serialHandle, data, length, &dwBytes, NULL))
	{
		return 0;
	}

	return dwBytes;
#endif
}

int wait_timeout(int timeout)
{
#ifdef RLUNIX
  struct timeval timout;
  fd_set wset,rset,eset;
  int    ret,maxfdp1;

  if(timeout <= 0) return 1;
  /* setup sockets to read */
  maxfdp1 = fd+1;
  FD_ZERO(&rset);
  FD_SET (fd,&rset);
  FD_ZERO(&wset);
  FD_ZERO(&eset);
  timout.tv_sec  =  timeout / 1000;
  timout.tv_usec = (timeout % 1000) * 1000;

  ret = select(maxfdp1,&rset,&wset,&eset,&timout);
  if (ret == 0) return 0; /* timeout */
  return 1;
#endif

#ifdef __VMS
  return 1;
#endif

#ifdef RLWIN32
  COMMTIMEOUTS ctimeout;

  ctimeout.ReadIntervalTimeout          = timeout;
  ctimeout.ReadTotalTimeoutMultiplier   = 1;
  ctimeout.ReadTotalTimeoutConstant     = timeout;
  ctimeout.WriteTotalTimeoutMultiplier  = 1;
  ctimeout.WriteTotalTimeoutConstant    = timeout;

  SetCommTimeouts(serialHandle, &ctimeout);
  return 1;
#endif

#ifdef RM3
  return 1;
#endif
}

int readChar()
{
#ifdef RLUNIX
  int  ret;
  unsigned char buf[2];

  if(fd == -1) return -1;
  ret = read(fd,buf,1);
  if(ret == 1) return buf[0];
  if(ret == 0) return -2;
  return -1;
#endif

#ifdef __VMS
  unsigned char buf[2];

  if(readBlock(buf, 1) < 0) return -1;
  return buf[0];
#endif

#ifdef RLWIN32
  BOOL ret;
  unsigned char buf[2];
  unsigned long len;

  ret = ReadFile(
                 serialHandle,  // handle of file to read
                 buf,  // pointer to buffer that receives data
                 1,    // number of bytes to read
                 &len, // pointer to number of bytes read
                 NULL  // pointer to structure for data
                );
  if(len > 0)
  {
    if(trace == 1) printf("readChar %d\n",(int) buf[0]);
    return buf[0];
  }
  return -1;
#endif

#ifdef RM3
  int ret;
  unsigned char buf[2];

  ret = readBlock(buf,1);
  if(ret < 0) return ret;
  return buf[0];
#endif
}
