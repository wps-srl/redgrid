/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
#include<stdio.h>
#include<stdlib.h>
#include <errno.h>
#include "shmlib.h"



struct shmstruct* create_shm(char* keyString, int shmsize){

    void *shared_memory = (void *)0;
    int shmid;
    key_t key;

    /* create phisical file for key */
    FILE *r = fopen(keyString, "a+");
    fclose(r);

    /* make the key: */
    if ((key = ftok(keyString, 'R')) == -1) {
        //perror("ftok");
        printf(" 1 ");
      //  return -1;
    }



    /* get shared memory id */
    shmid = shmget( key, shmsize, 0777 |IPC_CREAT );
    if (shmid == -1)
    {
       // perror (errno);
        fprintf(stderr, "shmget failed--\n");

      //  return -1;
    }

    /* open shared memory */
    shared_memory = shmat(shmid,(void *)0, 0);
    if (shared_memory == (void *)-1)
    {
        fprintf(stderr, "shmat failed-\n");

      //  return -1;
    }

    return (struct shmstruct *)shared_memory;

    //return 1;

}


struct shmstruct* open_shm(char* keyString, int shmsize){

    void *shared_memory = (void *)0;
    int shmid;
    key_t key;

    /* make the key: */
    if ((key = ftok(keyString, 'R')) == -1) {
        //perror("ftok");
        printf(" 2 ");
      //  return -1;
    }

    /* get shared memory id */
    shmid = shmget( key, shmsize, 0 );
    if (shmid == -1)
    {
        fprintf(stderr, "shmget failed\n");
       // return -1;
    }

    /* open shared memory */
    shared_memory = shmat(shmid,(void *)0, 0);
    if (shared_memory == (void *)-1)
    {
        fprintf(stderr, "shmat failed\n");
       // return -1;
    }



     return (struct shmstruct *)shared_memory;;


}
