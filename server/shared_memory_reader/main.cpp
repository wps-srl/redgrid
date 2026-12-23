/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Prints a live value for the web API.
 */
#include <iostream>
#include <cstdlib>

#include "rldataacquisition.h"

using namespace std;

rlDataAcquisition *buffer = NULL;

int main( int argc, char *argv[])
{
    if (argc != 5)
    {
        cerr << "usage: " << argv[0] << " shared_memory mailbox size variable" << endl;
        return 1;
    }

    buffer = new rlDataAcquisition(argv[2], argv[1], atol(argv[3]));

    cout << buffer->stringValue(argv[4]);

    return 0;
}
