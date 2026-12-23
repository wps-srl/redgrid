/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Makes the values received from the network safe to be used in SQL queries.
 */
#ifndef SQL_VALUE_H
#define SQL_VALUE_H

#include <cstdlib>
#include <string>
#include <vector>
#include "mysql.h"

/** Escapes a value placed between quotes. */
inline std::string sql_text(MYSQL *mysql, const std::string &value)
{
    std::vector<char> buffer(value.size() * 2 + 1);
    unsigned long length = mysql_real_escape_string(mysql, &buffer[0], value.c_str(), value.size());
    return std::string(&buffer[0], length);
}

/** Returns a value used without quotes, or an empty text if it is not a number: the query then fails. */
inline std::string sql_number(const std::string &value)
{
    if (value.empty() || value.find_first_not_of("0123456789+-.eE") != std::string::npos)
        return "";
    char *end;
    strtod(value.c_str(), &end);
    return *end == '\0' ? value : "";
}

#endif
