#include <stdio.h>
#include <stdlib.h>

// Node structure for linked list implementation of Queue and Stack
typedef struct Node {
    int id;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

typedef struct Stack {
    Node* top;
} Stack;

// Function to create a new node
Node* create_node(int id) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->id = id;
    new_node->next = NULL;
    return new_node;
}

// Queue operations
Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, int id) {
    Node* new_node = create_node(id);
    if (q->rear == NULL) {
        q->front = q->rear = new_node;
        return;
    }
    q->rear->next = new_node;
    q->rear = new_node;
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        return -1; // Queue is empty
    }
    Node* temp = q->front;
    int id = temp->id;
    q->front = q->front->next;
    free(temp);
    return id;
}

// Stack operations
Stack* create_stack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    return s;
}

void push(Stack* s, int id) {
    Node* new_node = create_node(id);
    new_node->next = s->top;
    s->top = new_node;
}

int pop(Stack* s) {
    if (s->top == NULL) {
        return -1; // Stack is empty
    }
    Node* temp = s->top;
    int id = temp->id;
    s->top = s->top->next;
    free(temp);
    return id;
}

// Function to simulate a match between two teams
int simulate_match(int team1, int team2, int round) {
    if (round % 2 == 1) {
        return (team1 < team2) ? team1 : team2; // Smaller ID wins if round is odd
    } else {
        return (team1 > team2) ? team1 : team2; // Larger ID wins if round is even
    }
}

// Function to print teams in a Queue
void print_teams(Queue* q) {
    printf("Teams: [");
    Node* current = q->front;
    while (current != NULL) {
        printf("%d", current->id);
        if (current->next != NULL) {
            printf(", ");
        }
        current = current->next;
    }
    printf("]\n");
}

// Function to simulate the cup tournament and track teams that lost to the champion
int simulate_tournament(Queue* teams, Stack* losers, Stack* champion_losers) {
    int round = 1;
    int champion = -1;

    while (teams->front != NULL && teams->front->next != NULL) {
        Queue* next_round = create_queue();
        printf("\nRound %d:\n", round);
        print_teams(teams);

        while (teams->front != NULL && teams->front->next != NULL) {
            int team1 = dequeue(teams);
            int team2 = dequeue(teams);
            int winner = simulate_match(team1, team2, round);
            int loser = (winner == team1) ? team2 : team1;

            // Print the match result
            printf("Match: %d vs %d → Winner: %d (round is %s, %s ID wins)\n",
                   team1, team2, winner,
                   (round % 2 == 1) ? "odd" : "even",
                   (round % 2 == 1) ? "smaller" : "larger");

            // Track losers who lost to the champion
            if (round == 1 || loser == champion) {
                push(losers, loser);  // Loser lost to the champion or is from the first round
            } else {
                push(champion_losers, loser);  // Loser lost to the champion in an earlier round
            }

            enqueue(next_round, winner);
        }

        // If there's an odd number of teams, the last one automatically advances
        if (teams->front != NULL) {
            int last_team = dequeue(teams);
            printf("Team %d automatically qualifies, so it's moved to the next round at the front.\n", last_team);
            enqueue(next_round, last_team);
        }

        // Move to the next round
        teams = next_round;
        round++;
    }

    champion = teams->front->id; // The remaining team is the champion
    return champion;
}

// Function to simulate the runner-up tournament (only teams that lost to the champion)
int simulate_runner_up_tournament(Stack* champion_losers) {
    Queue* runner_up_teams = create_queue();

    // Reverse the order of teams that lost to the champion
    Stack* reversed_stack = create_stack();
    while (champion_losers->top != NULL) {
        int loser = pop(champion_losers);
        push(reversed_stack, loser);
    }

    // Move the reversed stack into a queue for the runner-up tournament
    while (reversed_stack->top != NULL) {
        enqueue(runner_up_teams, pop(reversed_stack));
    }

    printf("\nNow, for the Runner-Up Tournament, we look at the teams that lost to the champion (Team %d) in the previous rounds, which are: ", runner_up_teams->front->id);
    print_teams(runner_up_teams);

    printf("\nRunner-Up Tournament:\n");
    int round = 1;
    while (runner_up_teams->front != NULL && runner_up_teams->front->next != NULL) {
        Queue* next_round = create_queue();
        printf("\nRound %d:\n", round);
        print_teams(runner_up_teams);

        while (runner_up_teams->front != NULL && runner_up_teams->front->next != NULL) {
            int team1 = dequeue(runner_up_teams);
            int team2 = dequeue(runner_up_teams);
            int winner = simulate_match(team1, team2, round);
            printf("Match: %d vs %d → Winner: %d (round is %s, %s ID wins)\n",
                   team1, team2, winner,
                   (round % 2 == 1) ? "odd" : "even",
                   (round % 2 == 1) ? "smaller" : "larger");

            enqueue(next_round, winner);
        }
        // If there's an odd number of teams, the last one automatically advances
        if (runner_up_teams->front != NULL) {
            int last_team = dequeue(runner_up_teams);
            printf("Team %d automatically qualifies, so it's moved to the next round at the front.\n", last_team);
            enqueue(next_round, last_team);
        }

        // Move to the next round
        runner_up_teams = next_round;
        round++;
    }

    int runner_up = runner_up_teams->front->id;
    free(runner_up_teams);  // Free the queue after the runner-up tournament
    free(reversed_stack);   // Free the temporary stack
    return runner_up;
}

int main() {
    int n;
    while (1) {
        // Ask the user for the number of teams (matches)
        printf("Enter the number of teams (matches), or enter -9999 to stop: ");
        scanf("%d", &n);
        if (n == -9999) break;  // End of input signal

        // Ensure we have a valid number of teams (must be greater than 1)
        if (n <= 1) {
            printf("Invalid number of teams. Must be greater than 1.\n");
            continue;
        }

        // Read team IDs
        Queue* teams = create_queue();
        printf("Enter the team IDs: ");
        for (int i = 0; i < n; i++) {
            int team_id;
            scanf("%d", &team_id);
            enqueue(teams, team_id);
        }

        Stack* losers = create_stack();
        Stack* champion_losers = create_stack();

        // Simulate the main tournament
        int champion = simulate_tournament(teams, losers, champion_losers);

        // Now, simulate the runner-up tournament only for teams that lost to the champion
        int runner_up = simulate_runner_up_tournament(champion_losers);

        // Output the result (real runner up)
        printf("\nReal Runner-Up: %d\n", runner_up);

        // Free memory for losers stack
        free(losers);
        free(champion_losers);
    }
    return 0;
}
