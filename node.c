#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include "network.h"

#define MSG_KEY 1234

char self[10];

int qid;

int active = 1;

char current_route[200] = "NO ROUTE";

/* ---------- SHOW ROUTE ---------- */

void show_route()
{
    printf("\n====================\n");

    printf("NODE : %s\n",
           self);

    printf("ROUTE : %s\n",
           current_route);

    printf("====================\n");

    fflush(stdout);
}
/* ---------- MAIN ---------- */

int main(int argc,
         char *argv[])
{
    if (argc < 2)
        return 1;

    strcpy(self,
           argv[1]);

    qid = msgget(MSG_KEY,
                 0666 | IPC_CREAT);

    printf("NODE %s STARTED\n",
           self);

    while (active)
    {
        QueueMsg q;

        msgrcv(qid,
               &q,
               sizeof(Message),
               self[0],
               0);

        Message m = q.msg;

        /* ---------- UPDATE ---------- */

        if (strcmp(m.type,
                   "UPDATE") == 0)
        {
            strcpy(current_route,
                   m.route);

            printf("\n[%s] ROUTE UPDATED : %s\n",
       self,
       current_route);

fflush(stdout);`
	
        }

        /* ---------- SHOW ---------- */

        else if (strcmp(m.type,
                        "SHOW") == 0)
        {
            show_route();
        }

        /* ---------- EXIT ---------- */

        else if (strcmp(m.type,
                        "EXIT") == 0)
        {
            printf("\n%s BATTERY LOW\n",
                   self);

            active = 0;

            exit(0);
        }
    }

    return 0;
}
