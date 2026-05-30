#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include "network.h"

#define MSG_KEY 1234
#define MAX 40

char nodes[MAX][10];

int graph[MAX][MAX];

int node_count = 0;

int active[MAX];

int qid;

/* ---------- GET INDEX ---------- */

int get_index(char *id)
{
    for (int i = 0; i < node_count; i++) {

        if (strcmp(nodes[i], id) == 0)
            return i;
    }

    return -1;
}

/* ---------- ADD NODE ---------- */

void add_node(char *id)
{
    strcpy(nodes[node_count], id);

    active[node_count] = 1;

    node_count++;
}

/* ---------- LOAD TOPOLOGY ---------- */

void load_topology()
{
    FILE *fp = fopen("topology.txt", "r");

    char line[200];

    while (fgets(line,
                 sizeof(line),
                 fp))
    {
        char *token =
            strtok(line, " \n");

        if (!token)
            continue;

        int src =
            get_index(token);

        if (src == -1) {

            add_node(token);

            src =
            get_index(token);
        }

        while ((token =
            strtok(NULL, " \n")))
        {
            int dest =
                get_index(token);

            if (dest == -1) {

                add_node(token);

                dest =
                get_index(token);
            }

            graph[src][dest] = 1;
        }
    }

    fclose(fp);
}

/* ---------- SEND ---------- */

void send_message(char node,
                  char *type,
                  char *route)
{
    QueueMsg q;

    q.mtype = node;

    strcpy(q.msg.type,
           type);

    strcpy(q.msg.route,
           route);

    msgsnd(qid,
           &q,
           sizeof(Message),
           0);
}

/* ---------- BFS ROUTE ---------- */

void find_route(char *src,
                char *dest,
                char *result)
{
    int visited[MAX] = {0};

    int parent[MAX];

    int queue[MAX];

    int front = 0;
    int rear = 0;

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    int s = get_index(src);

    int d = get_index(dest);

    queue[rear++] = s;

    visited[s] = 1;

    while (front < rear)
    {
        int u = queue[front++];

        for (int v = 0; v < node_count; v++)
        {
            if (graph[u][v] &&
                !visited[v] &&
                active[v])
            {
                visited[v] = 1;

                parent[v] = u;

                queue[rear++] = v;
            }
        }
    }

    int path[MAX];

    int len = 0;

    int crawl = d;

    while (crawl != -1)
    {
        path[len++] = crawl;

        crawl = parent[crawl];
    }

    result[0] = '\0';

    for (int i = len - 1; i >= 0; i--)
    {
        strcat(result,
               nodes[path[i]]);

        if (i != 0)
            strcat(result,
                   "->");
    }
}

/* ---------- UPDATE ROUTE ---------- */

void update_routes()
{
    char route[200];

    find_route("A",
               "D",
               route);

    printf("\nNEW ROUTE:\n");

    printf("%s\n",
           route);

    for (int i = 0; i < node_count; i++)
    {
        if (active[i]) {

            send_message(
                nodes[i][0],
                "UPDATE",
                route
            );
        }
    }
}

/* ---------- MAIN ---------- */

int main()
{
    qid = msgget(MSG_KEY,
                 0666 | IPC_CREAT);

    load_topology();

    printf("\nWAITING FOR NODES...\n");

    sleep(5);

    printf("\nINITIAL ROUTE UPDATE\n");

update_routes();

    int choice;

    char node[10];

    while (1)
    {
        printf("\n===== CONTROLLER =====\n");

        printf("1. Show Route\n");

        printf("2. Exit Node\n");

        printf("Choice : ");

        scanf("%d",
              &choice);

        if (choice == 1)
        {
            printf("Node : ");

            scanf("%s",
                  node);

            send_message(
                node[0],
                "SHOW",
                ""
            );
        }

        else if (choice == 2)
        {
            printf("Node : ");

            scanf("%s",
                  node);

            int idx =
                get_index(node);

            active[idx] = 0;

            send_message(
                node[0],
                "EXIT",
                ""
            );

            sleep(1);

            update_routes();
        }
    }
}
