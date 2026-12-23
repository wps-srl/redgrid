/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command line tool that reads and writes the shared memories.
 */
#include <stdio.h>
#include <stdlib.h>
#include<sys/shm.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>


typedef struct
{

    char uid[64];
    char c_read[64];
    char c_instant[64];     //last value read, with correction and offset applied
    char c_sum[64];         // sum of the values used to compute the average
    char c_avg[64];         // average of the values
    int  c_counter;        //counter of the samples read
    char c_store[64];     //value to be stored
    int error;


} shmdatastructread;

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastructread data[256];

} shmstruct_read;

typedef struct
{

    char uid[64];
    int c_done;
    char c_val[64];     //last value read, with correction and offset applied

} shmdatastructwrite;

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastructwrite data[256];

} shmstruct_write;


char path[512];
char port[64];
char val[512];

int read()
{

    key_t key;

    void *shared_memory2 = (void *)0;
    shmstruct_read *shared_stuff2;
    int shmid2, count;
    char keyString[512];

   // sprintf(keyString,"/opt/redGrid/opcua_srv/ou_000000000001_r.shm");
   // sprintf(keyString,"/opt/redGrid/opcua_srv/ou_000000000001_w.shm");
    sprintf(keyString,"%s", path);
    FILE *w = fopen(keyString, "a+");
    fclose(w);
    key = ftok(keyString, 'R');

    shmid2 = shmget( key, sizeof(shmstruct_read), 0666 |IPC_CREAT );

    if (shmid2 == -1)
    {
        fprintf(stderr, "shmget2 failed\n");
        exit(EXIT_FAILURE);
    }
    shared_memory2 = shmat(shmid2,(void *)0, 0);

    if (shared_memory2 == (void *)-1)
    {
        fprintf(stderr, "shmat failed\n");
        exit(EXIT_FAILURE);
    }

    //printf("Memory2 Attached at %x width id %d\n", (int) shared_memory2, shmid2);
    shared_stuff2 = (shmstruct_read *)shared_memory2;




        for(count=0;count<shared_stuff2->n_data;count++){

            if(strcmp(shared_stuff2->data[count].uid,port)==0){
                printf("%s",shared_stuff2->data[count].c_instant);
            }

        }


}


int write()
{

    key_t key;

    void *shared_memory2 = (void *)0;
    struct shmid_ds info;
    size_t item_size, val_size;
    char *item;
    int shmid2,count;
    char keyString[512];

   // sprintf(keyString,"/opt/redGrid/weigher_srv/mw_000000000003_w.shm");
     sprintf(keyString,"%s", path);

    FILE *w = fopen(keyString, "r");
    if (w == NULL)
    {
        fprintf(stderr, "shared memory file not found: start the service first\n");
        return 0;
    }
    fclose(w);
    key = ftok(keyString, 'R');

    shmid2 = shmget( key, 0, 0666 ); // created by the service, which knows its size

    if (shmid2 == -1)
    {
        fprintf(stderr, "shmget2 failed\n");
        exit(EXIT_FAILURE);
    }
    shared_memory2 = shmat(shmid2,(void *)0, 0);

    if (shared_memory2 == (void *)-1)
    {
        fprintf(stderr, "shmat failed\n");
        exit(EXIT_FAILURE);
    }

   // printf("Memory2 Attached at %x width id %d\n", (int) shared_memory2, shmid2);

    // The length of c_val depends on the service (64, or 512 for printer_srv):
    // get the size of an item from the size of the shared memory
    shmctl(shmid2, IPC_STAT, &info);
    item_size = (info.shm_segsz - sizeof(int)) / 256;
    val_size = item_size - offsetof(shmdatastructwrite, c_val);


    for(count=0;count<*(int *)shared_memory2;count++){
        item = (char *)shared_memory2 + sizeof(int) + count * item_size;
        printf("Port: %s\n", item);
        if(strcmp(item,port)==0){
            snprintf(item + offsetof(shmdatastructwrite, c_val), val_size, "%s", val);
            printf("1");
            ((shmdatastructwrite *)item)->c_done=0;
            return 1;
        }

    }


    return 0;

    //shm_write->n_data = num_w_cycles;

}

int main(int argc, char *argv[])
{

    /*if (argc < 2)
    {
        printf("usage: path operation port [val] \n");
        return -1;
    }*/

    sprintf(path,"%s", argv[1]);
    sprintf(port,"%s", argv[3]);


    if(strcmp(argv[2],"r")==0)
        read();
    else{
        snprintf(val, sizeof(val), "%s", argv[4]);
        write();
    }


}
