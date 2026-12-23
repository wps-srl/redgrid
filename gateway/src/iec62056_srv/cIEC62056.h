/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
#ifndef CIEC62056_H_INCLUDED
#define CIEC62056_H_INCLUDED



#endif // CIEC62056_H_INCLUDED

#ifndef CIEC62056_H
#define CIEC62056_H


#include "cSerial.h"







		enum Mode
		{
			IEC62056_CHECKSUM_ERROR = -20,
			IEC62056_ERROR          = -10,
			IEC62056_SUCCESS        = 0,
			IEC62056_ASCII          = 10,
			IEC62056_HDLC           = 20
		};
		void cIEC62056(int mode, int fspeed);



#endif // CIEC62056_H
