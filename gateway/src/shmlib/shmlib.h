/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Creates and opens the shared memories used by the services.
 */
#include <sys/shm.h>



struct shmstruct* create_shm(char* keyString, int shmsize);

struct shmstruct* open_shm(char* keyString, int shmsize);
