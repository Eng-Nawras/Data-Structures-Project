// name:nawras yacoob     num: 1221904     Dr: radi jarrar   sec:2
#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct node
{
    int lostto;
    int team_id;
    struct node* next;
} node;

typedef struct queue
 {
    node* front;
    node* rear;
} queue;
///////////////////////////////////////////////////////////////////////////////////
// Function to create
node* create_node(int team_id)
 {
    node* new_node = (node*)malloc(sizeof(node));
    new_node->team_id = team_id;
    new_node->lostto = -1;  // Initialize lostto as -1 (not lost to anyone yet)
    new_node->next = NULL;

    return new_node;
}

// creat queue
queue* create_queue()
{
    queue* q = (queue*)malloc(sizeof(queue));
    q->front = q->rear = NULL;

    return q;
}
//////////////////////////////////////////////////////////////////////////////////////////////////
//let me add to queue
void enqueue(queue* q, int team_id)
 {
    node* new_node = create_node(team_id);
    if (q->rear == NULL)
        {
        q->front = q->rear = new_node;
        return;
    }
    q->rear->next = new_node;
    q->rear = new_node;
}
//let me add to quueue from first
void enqueue_front(queue* q, int team_id)
{
    node* new_node = create_node(team_id);
    if (q->front == NULL)
        {
        q->front = q->rear = new_node;
    } else {
        new_node->next = q->front;
        q->front = new_node;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////
//delet from queue
int dequeue(queue* q)
 {
    if (q->front == NULL)
        {
        return ;  // Queue is empty
    }
    node* temp = q->front;
    int team_id = temp->team_id;
    q->front = q->front->next;
    if (q->front == NULL)
     {
        q->rear = NULL;
    }
    free(temp);
    return team_id;
}
//////////////////////////////////////////////////////////////////////////////////////////////////
// Function to simulate a match between two teams
int simulate_round(int team1, int team2, int round)
 {
    if (round % 2 == 1)
        {
        if (team1 < team2)
         {
            return team1;
        } else {
            return team2;
        }
    } else {
        if (team1 > team2)
         {
            return team1;
        } else {
            return team2;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////

// Function to simulate the first tournamet
int simulate_tournament(queue* teamqueue, queue* all_losers)
 {
    int round = 1;
    int champion = -1;

    while (teamqueue->front != NULL && teamqueue->front->next != NULL)
        {
        queue* next_round = create_queue();

        while (teamqueue->front != NULL && teamqueue->front->next != NULL)
            {
            int team1 = dequeue(teamqueue);
            int team2 = dequeue(teamqueue);
            int winner = simulate_round(team1, team2, round);
           int loser;

              if (winner == team1)
                {
                  loser = team2;
                 } else {
                          loser = team1;
               }
            enqueue(all_losers, loser);
            all_losers->rear->lostto = winner;

            enqueue(next_round, winner);
        }

        if (teamqueue->front != NULL)
            {//add the last team in first round to front from next round
            int last_team = dequeue(teamqueue);
            enqueue_front(next_round, last_team);
        }

        teamqueue = next_round;
        round++;
    }

    champion = teamqueue->front->team_id;
    printf("\nThe Champion: %d\n", champion);

    return champion;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
// Function to simulate the secand tournament to determent the runnerup
int simulate_runner_up_tournament(queue* all_losers, int champion)
{
    queue* runner_up_teams = create_queue();

    // Collect teams that lost to the champion, in reverse order
    node* current = all_losers->front;
    while (current != NULL)
        {
        if (current->lostto == champion)
         {  // Filter teams that lost to the champion
            enqueue_front(runner_up_teams, current->team_id);  // Reverse order
        }
        current = current->next;
    }

    int round = 1;
    while (runner_up_teams->front != NULL && runner_up_teams->front->next != NULL)
        {
        queue* next_round = create_queue();

        while (runner_up_teams->front != NULL && runner_up_teams->front->next != NULL)
            {
            int team1 = dequeue(runner_up_teams);
            int team2 = dequeue(runner_up_teams);
            int winner = simulate_round(team1, team2, round);

            enqueue(next_round, winner);
        }

        if (runner_up_teams->front != NULL) {
            int last_team = dequeue(runner_up_teams);
            enqueue_front(next_round, last_team);
        }

        runner_up_teams = next_round;
        round++;
    }

    int runner_up = runner_up_teams->front->team_id;
    printf("\nThe Runner-Up: %d\n", runner_up);

    free(runner_up_teams);
    return runner_up;
}
///////////////////////////////////////////////////////////////////////////////////////////////////
// Main function
int main()
{
    while (1) {
        int numT;
        printf("\nEnter the number of teames that participant in tournament: ");
        scanf("%d", &numT);
        if (numT == -9999)
            {
            break;
        }

        queue* teamqueue = create_queue();
        printf("Enter the teame (participant in tournament)IDs: ");
        for (int i = 0; i < numT; i++)
            {
            int idT;
            scanf("%d", &idT);
            enqueue(teamqueue,idT);
        }

        queue* all_losers = create_queue();

        int champion = simulate_tournament(teamqueue, all_losers);
        int runner_up = simulate_runner_up_tournament(all_losers, champion);

        free(all_losers);
    }
    return 0;
}
