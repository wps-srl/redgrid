/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
#include "cIEC62056.h"
#include <stdio.h>
#include <time.h>

#define DATA_LEN 40960
		int get_data(char *slave, int timeout);
		int get_obis_value(char *data, char *code, char *value);
		char	serial_number[16];


		int     mode;
		char	data[DATA_LEN];
		int data_read;		// true if already read with get_data
		int	bytes_read;		// count byte bytesRead
        int fixed_speed;



void cIEC62056(int pmode, int fspeed)
{
	data_read = 0;
	mode = pmode;
	fixed_speed = fspeed;
	memset(data, 0, DATA_LEN);
}



int get_data(char *slave, int timeout)
{
// slave: meter number; data output
	int wb, rb = 0;
	char ack[6] = {0x6,0x30,0x35,0x30,0xD,0xA};
	char req[32];
	memset(data, 0, DATA_LEN);
	data_read = 0;

	strcpy(req, "/?");
	strcat(req, slave);
	strcat(req, "!\r\n\0");
	printf("\nsending request... ");
	wb = send_serial(req);
	if (wb > 0)
	{
		printf("OK\nreceiving response... ");
		rb = read_serial(data, DATA_LEN, timeout);
		if (rb > 0)
		{
			printf("OK\nresponse: %s\n", data);
			//Sleep(100);
			ack[2] = data[4];
			printf("\nsending ACK... ");
			wb = send_serial(ack);
			if (wb > 0)
			{
				sleep(1);
				switch (data[4])
				{
					case '0':
						set_baudrate(CBR_300);
					break;
					case '1':
						set_baudrate(CBR_600);
					break;
					case '2':
						set_baudrate(CBR_1200);
					break;
					case '3':
						set_baudrate(CBR_2400);
					break;
					case '4':
						set_baudrate(CBR_4800);
					break;
					case '5':
						set_baudrate(CBR_9600);
					break;
					case '6':
						set_baudrate(CBR_19200);
					break;
					default:
                        set_baudrate(CBR_9600);
					break;
				}
				if (data[0] == '/')
				{
					printf("OK. Reading data...\n");
					rb = read_serial(data, DATA_LEN, timeout);
				}
				else rb = -1;

				if (rb > 0)
				{
					data_read = 1;
					bytes_read = rb;
				}
				else
				{
					data_read = 0;
					bytes_read = 0;
				}
				//reset_baudrate();
			}
		}
	}
	return rb;
}

int get_obis_value(char *data, char *code, char *value)
{
	// code: input x.x.x; value:output value
	int n=0;
	for (n=0; n<bytes_read; n++)
		if (data[n] == 0) data[n] = 255;		// replace any zeros

	char *o = strstr((const char *)data, code);
	if (o != NULL)
	{
		char *p = strchr(o, '(');		// find brackets isOpen
		if (p != NULL)
		{
			int k = 1, i = 0;
			//char value2[64];
			while (p[k] != '*' && p[k] != ')' && p[k] != ' ')
			{
				value[i] = p[k];
				k++; i++;
			}
			value[i] = '\0';
			return 0;
		}
		else return -1;
	}
	else return -1;
}
