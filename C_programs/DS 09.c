#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define MAXP 4

int jump[N + 1];

typedef struct {
    int items[MAXP];
    int front, rear, size;
} Queue;

void initQ(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

void enqueue(Queue *q, int x) {
    q->rear = (q->rear + 1) % MAXP;
    q->items[q->rear] = x;
    q->size++;
}

int dequeue(Queue *q) {
    int x = q->items[q->front];
    q->front = (q->front + 1) % MAXP;
    q->size--;
    return x;
}

void setupBoard() {
    int i;
    for (i = 0; i <= N; i++) jump[i] = i;

    /* Ladders */
    jump[2]  = 38;  jump[7]  = 14;  jump[8]  = 31;  jump[15] = 26;
    jump[21] = 42;  jump[28] = 84;  jump[36] = 44;  jump[51] = 67;
    jump[71] = 91;  jump[78] = 98;  jump[87] = 94;

    /* Snakes */
    jump[16] = 6;   jump[46] = 25;  jump[49] = 11;  jump[62] = 19;
    jump[64] = 60;  jump[74] = 53;  jump[89] = 68;  jump[92] = 88;
    jump[95] = 75;  jump[99] = 80;
}

int main() {
    int n, i;
    int pos[MAXP] = {0};
    Queue q;

    srand((unsigned)time(NULL));
    setupBoard();
    initQ(&q);

    printf("Enter number of players (2-%d): ", MAXP);
    scanf("%d", &n);
    if (n < 2 || n > MAXP) {
        printf("Invalid number of players\n");
        return 1;
    }

    /* clear leftover newline from scanf */
    while (getchar() != '\n');

    for (i = 0; i < n; i++) enqueue(&q, i);

    while (1) {
        int p = dequeue(&q);
        int dice, newPos;

        printf("\nPlayer %d - press Enter to roll...", p + 1);
        getchar();

        dice = rand() % 6 + 1;
        printf("Rolled: %d\n", dice);

        if (pos[p] + dice <= N) {
            pos[p] += dice;
            newPos = jump[pos[p]];

            if (newPos > pos[p])
                printf("Ladder! %d -> %d\n", pos[p], newPos);
            else if (newPos < pos[p])
                printf("Snake! %d -> %d\n", pos[p], newPos);

            pos[p] = newPos;
        } else {
            printf("Need exact roll to reach 100.\n");
        }

        printf("Player %d is at %d\n", p + 1, pos[p]);

        if (pos[p] == N) {
            printf("\nPlayer %d wins!\n", p + 1);
            break;
        }
        enqueue(&q, p);
    }

    return 0;
}



