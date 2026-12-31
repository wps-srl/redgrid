/*
 * SPDX-FileCopyrightText: 2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Writes a reading as text in the 64 byte fields of the shared memory.
 */
#ifndef FORMAT_VALUE_H
#define FORMAT_VALUE_H

#include <math.h>
#include <stdio.h>

/** Six decimals, or the exponential form for numbers too long for the field. */
static inline void format_value(char *buffer, double value)
{
    snprintf(buffer, 64, isfinite(value) && fabs(value) < 1e15 ? "%f" : "%.15g", value);
}

#endif
