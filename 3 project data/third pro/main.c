//nawras yacoob    1221904  dr:radi jarrar  sec:2  (: (:
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASH_TABLE_SIZE 101

// AVL Tree Node Structure
struct node
{
    char* district;
    char* town;
    int population;
    int elevation;
    char* hasMunicipality;
    int Height;
    struct node* Left;
    struct node* Right;
};

typedef struct node* AVLTree;
/////////////////////////////////////////////////////////////////////////////////
// Hash Table Node Structure
struct hashNode
 {
    char* town;
    char* district;
    int population;
    int elevation;
    char* hasMunicipality;
    struct hashNode* next;  // For handling collisions
};

typedef struct hashNode* HashTable[HASH_TABLE_SIZE];
////////////////////////////////////////////////////////////////////////////////////////
// AVL Tree functions
int getHeight(AVLTree tree)
{
    if (tree == NULL)
        return -1;
    else
        return tree->Height;
}

int MAX(int x, int y)
 {
    if (x > y) {
        return x;
    }
    return y;
}
///////////////////////////////////////////////////////////////////////////////////////
AVLTree singleRotateLeft(AVLTree x)
{
    AVLTree y = x->Right;
    x->Right = y->Left;
    y->Left = x;

    x->Height = 1 + MAX(getHeight(x->Left), getHeight(x->Right));
    y->Height = 1 + MAX(getHeight(y->Left), getHeight(y->Right));

    return y;
}
////////////////////////////////////////////////////////////////////////////////////////
AVLTree singleRotateRight(AVLTree y)
{
    AVLTree x = y->Left;
    y->Left = x->Right;
    x->Right = y;

    y->Height = 1 + MAX(getHeight(y->Left), getHeight(y->Right));
    x->Height = 1 + MAX(getHeight(x->Left), getHeight(x->Right));

    return x;
}
///////////////////////////////////////////////////////////////////////////////////////
AVLTree doubleRotateLeft(AVLTree tree)
{
    tree->Left = singleRotateLeft(tree->Left);
    return singleRotateRight(tree);
}

AVLTree doubleRotateRight(AVLTree tree)
 {
    tree->Right = singleRotateRight(tree->Right);
    return singleRotateLeft(tree);
}
////////////////////////////////////////////////////////////////////////////////////////
AVLTree searchNode(AVLTree t, char* town)
 {
    if (t == NULL)
        return NULL;
    if (strcasecmp(town, t->town) < 0)
        return searchNode(t->Left, town);
    else if (strcasecmp(town, t->town) > 0)
        return searchNode(t->Right, town);
    else
        return t;
}
////////////////////////////////////////////////////////////////////////////////////////
AVLTree findMin(AVLTree t)
 {
    while (t->Left != NULL)
        {
        t = t->Left;
    }
    return t;
}

////////////////////////////////////////////////////////////////////////////////////////
// Hash Table Functions
unsigned int hashFunction(char* town)
{
    unsigned int hash = 0;
    for (int i = 0; town[i] != '\0'; i++)
        {
        hash = (hash <<5) + tolower(town[i]);
    }
    return hash % HASH_TABLE_SIZE;
}

////////////////////////////////////////////////////////////////////////////////////////
AVLTree insert(AVLTree t, char* district, char* town, int population, int elevation, char* hasMunicipality)
{
    if (t == NULL) {
        t = (AVLTree)malloc(sizeof(struct node));
        t->district = strdup(district);
        t->town = strdup(town);
        t->population = population;
        t->elevation = elevation;
        t->hasMunicipality = strdup(hasMunicipality);
        t->Height = 0;
        t->Left = t->Right = NULL;
    }
     else if (strcasecmp(town, t->town) == 0)
        {
        return t;
    }
    else if (strcasecmp(town, t->town) < 0)
        {
        t->Left = insert(t->Left, district, town, population, elevation, hasMunicipality);
    }
    else
        {
        t->Right = insert(t->Right, district, town, population, elevation, hasMunicipality);
    }

    t->Height = 1 + MAX(getHeight(t->Left), getHeight(t->Right));

    if (getHeight(t->Left) - getHeight(t->Right) >= 2)
        {
        if (strcasecmp(town, t->Left->town) < 0)
        {
            t = singleRotateRight(t);
        }
    else
         {
            t = doubleRotateLeft(t);
        }
    }
    else if (getHeight(t->Right) - getHeight(t->Left) >= 2)
        {
        if (strcasecmp(town, t->Right->town) > 0)
        {
            t = singleRotateLeft(t);
        }
    else {
            t = doubleRotateRight(t);
        }
    }

    return t;
}
//////////////////////////////////////////////////////////////////////////////////////////////////
// AVL Tree Function Prototypes
int getHeight(AVLTree tree);
int MAX(int x, int y);
AVLTree singleRotateLeft(AVLTree x);
AVLTree singleRotateRight(AVLTree y);
AVLTree doubleRotateLeft(AVLTree tree);
AVLTree doubleRotateRight(AVLTree tree);
AVLTree insert(AVLTree t, char* district, char* town, int population, int elevation, char* hasMunicipality);
AVLTree searchNode(AVLTree t, char* town);
AVLTree findMin(AVLTree t);
AVLTree deleteNode(AVLTree t, char* town);
void printInOrder(AVLTree t);
void listTownsByPopulation(AVLTree t, int threshold);
void listTownsByMunicipality(AVLTree t, const char* municipalityStatus);
AVLTree loadFileToAVLTree();
void saveTreeToFileHelper(AVLTree t, FILE* output);
void saveTreeToFile(AVLTree t);
AVLTree updateTown(AVLTree t, char* town);
AVLTree insertNewTown(AVLTree tree);

// Hash Table Function Prototypes
unsigned int hashFunction(char* town);
void insertHashTable(HashTable table, char* town, char* district, int population, int elevation, char* hasMunicipality);
struct hashNode* searchHashTable(HashTable table, char* town, int* collisionCount);
void deleteHashTable(HashTable table, char* town);
void printHashTable(HashTable table);
void printHashTableSize(HashTable table);
void saveHashTableToFile(HashTable table);

////////////////////////////////////////////////////////////////////////////////////////
void displayMenu()
{
    printf("\n1. Load districts.txt and construct the tree\n");
    printf("2. Add a new town to the AVL Tree\n");
    printf("3. Modify a town in the AVL Tree\n");
    printf("4. Display towns in alphabetical order (AVL Tree)\n");
    printf("5. Display towns sorted by population (AVL Tree)\n");
    printf("6. Display towns by municipality (AVL Tree)\n");
    printf("7. Remove a town from the AVL Tree\n");
    printf("8. Export AVL Tree data to a file\n");
    printf("9. Import towns from towns.txt into Hash Table\n");
    printf("10. Display contents of the Hash Table\n");
    printf("11. Display Hash Table size and load factor\n");
    printf("12. Add a new entry to the Hash Table\n");
    printf("13. Search for a town in the Hash Table\n");
    printf("14. Remove a town from the Hash Table\n");
    printf("15. Export Hash Table data to a file\n");
    printf("16. Exit the program\n");
    printf("Please enter your choice: ");

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////// (: (: (: (: (:///////////////////////////////////////////////////////////////
// Main function
int main()
{
    AVLTree tree = NULL;
    HashTable hashTable = { NULL };
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                tree = loadFileToAVLTree();
                printf("doneee the operation of loaded. (: (: (:\n");
                break;
            case 2:
                tree = insertNewTown(tree);
                break;
            case 3:
                {
                    char town[50];
                    printf("Enter the town u need to update (: ");
                    scanf("%s", town);
                    tree = updateTown(tree, town);
                }
                break;
            case 4:
                printf("Listing towns in alphabetical order (:\n");
                printInOrder(tree);
                break;
            case 5:
                {
                    int numb;
                    printf("Enter population num(: ");
                    scanf("%d", &numb);
                    listTownsByPopulation(tree, numb);
                }
                break;
            case 6:
                {
                    char stat[5];
                    printf("Enter municipality status yes or no(: ");
                    scanf("%s", stat);
                    listTownsByMunicipality(tree, stat);
                }
                break;
            case 7:
                {
                    char town[50];
                    printf("Enter town u need to delete(: ");
                    scanf("%s", town);
                    tree = deleteNode(tree, town);
                    printf("Town deleted .\n");
                }
                break;
            case 8:
                saveTreeToFile(tree);
                break;
            case 9:
                {
                    FILE* input = fopen("towns.txt", "r");
                    if (input == NULL) {
                        printf("The file can't be opened.(:.\n");
                        break;
                    }
                    char line[200];
                    while (fgets(line, sizeof(line), input))
                        {
                        line[strcspn(line, "\n")] = 0; // Remove newline character
                        char* district = strtok(line, ":");
                        char* town = strtok(NULL, ":");
                        char* populationStr = strtok(NULL, ":");
                        char* elevationStr = strtok(NULL, ":");
                        char* hasMunicipality = strtok(NULL, ":");

                        if (district && town && populationStr && elevationStr && hasMunicipality)
                            {
                            int population = atoi(populationStr);
                            int elevation = atoi(elevationStr);
                            insertHashTable(hashTable, town, district, population, elevation, hasMunicipality);
                        }
                    }
                    fclose(input);
                    printf(" loaded hash table succs.\n");
                }
                break;
                case 10:
                printHashTable(hashTable);
                break;
            case 11:
                printHashTableSize(hashTable);
                break;

            case 12:
                {
                    char district[60], town[60], hasMunicipality[10];
                    int population, elevation;
                    printf("Enter town details for Hash Table:\n");
                    printf("Enter the district: ");
                    scanf("%s", district);
                    printf("Enter the town(: ");
                    scanf("%s", town);
                    printf("Enter population(: ");
                    scanf("%d", &population);
                    printf("Enter elevation(: ");
                    scanf("%d", &elevation);
                    printf("Enter municipality status yes or no(: ");
                    scanf("%s", hasMunicipality);

                    insertHashTable(hashTable, town, district, population, elevation, hasMunicipality);
                }
                break;
            case 13:
                {
                    char town[60];
                    printf("Enter town u need to search (: ");
                    scanf("%s", town);
                    int collisionCount = 0;
                    struct hashNode* node = searchHashTable(hashTable, town, &collisionCount);
                    if (node)
                        {
                        printf("Found town: %s, District: %s, Population: %d, Elevation: %d, Municipality: %s\n",
                               node->town, node->district, node->population, node->elevation, node->hasMunicipality);
                        printf("Collisions during search: %d\n", collisionCount);
                    }
                    else
                        {
                        printf("Town not found.\n");
                    }
                }
                break;
            case 14:
                {
                    char town[60];
                    printf("Enter town to delete from Hash Table: ");
                    scanf("%s", town);
                    deleteHashTable(hashTable, town);
                }
                break;

            case 15:
                saveHashTableToFile(hashTable);
                break;
            case 16:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
/////////////////////////////// (: (: (: (: (: (:///////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
//function 1:Read districts.txt file and create the tree. (:
AVLTree loadFileToAVLTree()
{
    AVLTree tree = NULL;
    FILE* input = fopen("districts.txt", "r");
    if (input == NULL) {
        printf(" theres a problem in oping file (:\n");
        return NULL;
    }

    char myString[200];
    char* line;
    while ((line = fgets(myString, sizeof(myString), input)) != NULL)
        {
        line[strcspn(line, "\n")] = 0; // Remove newline at the end

        // Split the line into tokens based on ":"
        char* district = strtok(line, ":");
        char* town = strtok(NULL, ":");
        char* populationStr = strtok(NULL, ":");
        char* elevationStr = strtok(NULL, ":");
        char* hasMunicipality = strtok(NULL, ":");

        // Check if all the tokens are present
        if (district && town && populationStr && elevationStr && hasMunicipality)
            {
            int population = atoi(populationStr);
            int elevation = atoi(elevationStr);

            // Only insert valid data
            if (population > 0 && elevation > 0)
                {
                tree = insert(tree, district, town, population, elevation, hasMunicipality);
            }
            else
                {
                printf("ErroooOOOoooor: %s\n", town);
            }
        }
    }
    fclose(input);
    return tree;
}
////////////////////////////////////////////////////////////////////////////////////////
//function 2 :Insert a new town from the user with all its associated information. (:
AVLTree insertNewTown(AVLTree tree)
{
    char district[60], town[60], hasMunicipality[10];
    int population, elevation;

     printf("Enter the town: ");
    scanf("%s", town);
    printf("Enter the district: ");
    scanf("%s", district);
    printf("Enter population: ");
    scanf("%d", &population);
    printf("Enter elevation: ");
    scanf("%d", &elevation);
    printf("Enter municipality status yes or no:");
    scanf("%s", hasMunicipality);

    tree = insert(tree, district, town, population, elevation, hasMunicipality);
    return tree;
}
////////////////////////////////////////////////////////////////////////////////////////
//function 3:Find a town and give the user the option to update its information (if found) (:
AVLTree updateTown(AVLTree t, char* town)
{
    AVLTree node = searchNode(t, town);
    if (node != NULL)
        {
        printf("Enter new population: ");
        scanf("%d", &node->population);
        printf("Enter new elevation: ");
        scanf("%d", &node->elevation);
        printf("Enter municipality status yes or no : ");
        scanf("%s", node->hasMunicipality);
    }
     else
        {
        printf(" cant found town.\n");
    }
    return t;
}
///////////////////////////////////////////////////////////////////////////////////////////////////
//function 4:List the towns in the tree in alphabetical order with their associated information. (:
void printInOrder(AVLTree t)
{
    if (t != NULL)
        {
        printInOrder(t->Left);
        printf("Town: %s, District: %s, Population: %d, Elevation: %d, Municipality: %s\n",
               t->town, t->district, t->population, t->elevation, t->hasMunicipality);
        printInOrder(t->Right);
    }
}
////////////////////////////////////////////////////////////////////////////////////////
//function 5:List all towns that have population greater than an input number. (:
void listTownsByPopulation(AVLTree t, int threshold)
 {
    if (t != NULL)
        {
        listTownsByPopulation(t->Left, threshold);
        if (t->population > threshold)
        {
            printf("Town: %s, Population: %d\n", t->town, t->population);
        }
        listTownsByPopulation(t->Right, threshold);
    }
}
////////////////////////////////////////////////////////////////////////////////////////
//function 6:List all towns that have municipalities or not. (:
void listTownsByMunicipality(AVLTree t, const char* municipalityStatus)
 {
    if (t != NULL)
        {
        listTownsByMunicipality(t->Left, municipalityStatus);
        if (strcasecmp(t->hasMunicipality, municipalityStatus) == 0)
         {
            printf("Town: %s, Municipality: %s\n", t->town, t->hasMunicipality);
        }
        listTownsByMunicipality(t->Right, municipalityStatus);
    }
}
////////////////////////////////////////////////////////////////////////////////////////
//function 7:Delete a town from the tree. (:
AVLTree deleteNode(AVLTree t, char* town)
 {
    if (t == NULL)
        return t;

    if (strcasecmp(town, t->town) < 0)
        {
        t->Left = deleteNode(t->Left, town);
    }
    else if (strcasecmp(town, t->town) > 0)
        {
        t->Right = deleteNode(t->Right, town);
    }
    else
        {
        if (t->Left == NULL && t->Right == NULL)
        {
            free(t->town);
            free(t->district);
            free(t->hasMunicipality);
            free(t);
            t = NULL;
        }
    else if (t->Left == NULL)
        {
            AVLTree temp = t;
            t = t->Right;
            free(temp->town);
            free(temp->district);
            free(temp->hasMunicipality);
            free(temp);
        }
    else if (t->Right == NULL)
        {
            AVLTree temp = t;
            t = t->Left;
            free(temp->town);
            free(temp->district);
            free(temp->hasMunicipality);
            free(temp);
        }
    else
        {
            AVLTree temp = findMin(t->Right);
            t->town = strdup(temp->town);
            t->district = strdup(temp->district);
            t->population = temp->population;
            t->elevation = temp->elevation;
            t->hasMunicipality = strdup(temp->hasMunicipality);
            t->Right = deleteNode(t->Right, temp->town);
        }
    }

    if (t == NULL)
        return t;

    t->Height = 1 + MAX(getHeight(t->Left), getHeight(t->Right));

    int balance = getHeight(t->Left) - getHeight(t->Right);

    if (balance > 1)
        {
        if (getHeight(t->Left->Left) >= getHeight(t->Left->Right)) {
            t = singleRotateRight(t);
        }
    else
        {
            t = doubleRotateLeft(t);
        }
    }
    if (balance < -1)
    {
        if (getHeight(t->Right->Right) >= getHeight(t->Right->Left))
         {
            t = singleRotateLeft(t);
        } else {
            t = doubleRotateRight(t);
        }
    }

    return t;
}
//function 8:Save all information to a file called towns.txt. (:
void saveTreeToFileHelper(AVLTree t, FILE* output)
{
    if (t != NULL)
        {
        fprintf(output, "%s:%s:%d:%d:%s\n", t->district, t->town, t->population, t->elevation, t->hasMunicipality);
        saveTreeToFileHelper(t->Left, output);
        saveTreeToFileHelper(t->Right, output);
    }
}

void saveTreeToFile(AVLTree t)
 {
    FILE* output = fopen("towns.txt", "w");
    if (output == NULL)
        {
        printf(" theres a problem.\n");
        return;
    }
    saveTreeToFileHelper(t, output);
    printf("save in succss (: (:");

    fclose(output);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//function 10:Print hashed table (:
void printHashTable(HashTable table)
{
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
        {
        printf("Index %d: ", i);
        struct hashNode* current = table[i];
        while (current != NULL) {
            printf("%s -> ", current->town);
            current = current->next;
        }
        printf("NULL\n");
    }
}
////////////////////////////////////////////////////////////////////////////////////////
//function 11:Print the size of hash table and the load factor. (:
void printHashTableSize(HashTable table)
{
    int count = 0;
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
        {
        struct hashNode* current = table[i];
        while (current != NULL)
         {
            count++;
            current = current->next;
        }
    }
    printf("Size of Hash Table: %d\n", count);
    printf("Load Factor: %.2f\n", (float)count / HASH_TABLE_SIZE);
}
////////////////////////////////////////////////////////////////////////////////////////////

//function 12:Insert a new record into the hash table. (:
void insertHashTable(HashTable table, char* town, char* district, int population, int elevation, char* hasMunicipality)
 {
    unsigned int index = hashFunction(town);
    struct hashNode* newNode = (struct hashNode*)malloc(sizeof(struct hashNode));
    newNode->town = strdup(town);
    newNode->district = strdup(district);
    newNode->population = population;
    newNode->elevation = elevation;
    newNode->hasMunicipality = strdup(hasMunicipality);
    newNode->next = table[index];
    table[index] = newNode;
}
////////////////////////////////////////////////////////////////////////////////////////
//function 13:Search for a specific town and print the number of collisions to reach the town (:
struct hashNode* searchHashTable(HashTable table, char* town, int* collisionCount)
{
    unsigned int index = hashFunction(town);
    struct hashNode* current = table[index];
    *collisionCount = 0;

    while (current != NULL) {
        (*collisionCount)++;
        if (strcasecmp(current->town, town) == 0)
            {
            return current;
        }
        current = current->next;
    }
    return NULL;
}
////////////////////////////////////////////////////////////////////////////////////////
//function 14:Delete a specific record.  (:
void deleteHashTable(HashTable table, char* town)
{
    unsigned int index = hashFunction(town);
    struct hashNode* current = table[index];
    struct hashNode* prev = NULL;

    while (current != NULL)
     {
        if (strcasecmp(current->town, town) == 0)
            {
            if (prev == NULL) {
                table[index] = current->next;
            }
        else
            {
                prev->next = current->next;
            }
            free(current->town);
            //free(current->district);
           // free(current->hasMunicipality);
            free(current);
            printf("Town %s deleted from hash table.\n", town);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Town %s not found in hash table.\n", town);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//function 15: Save the data back to the file towns.txt(:
void saveHashTableToFile(HashTable table)
{
    FILE* output = fopen("towns.txt", "w");
    if (output == NULL)
        {
        printf("cant open file (:.\n");
        return;
    }
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
     {
        struct hashNode* current = table[i];
        while (current != NULL) {
            fprintf(output, "%s:%s:%d:%d:%s\n", current->district, current->town, current->population, current->elevation, current->hasMunicipality);
            current = current->next;
        }
    }
    fclose(output);
}
