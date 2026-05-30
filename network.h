#ifndef NETWORK_H
#define NETWORK_H

#define MAX_NODES 40

typedef struct {

    char type[20];

    char route[200];

} Message;

typedef struct {

    long mtype;

    Message msg;

} QueueMsg;

#endif
