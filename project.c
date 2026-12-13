#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BACKPACK 5


// DATA MODELS & NODE DEFINITIONS


// Standard Node from Part 2 for Linked Stack & Linked Queue
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Monster Node for Singly Linked List (The Monster Line)
typedef struct MonsterNode {
    char name[30];
    int hp;
    int damage;
    int lootID;      // Weapon ID dropped upon defeat
    struct MonsterNode *next;
} MonsterNode;

// Weapon Reference Table (Maps Weapon IDs to Names & Damage)
typedef struct {
    int id;
    char name[25];
    int damage;
} WeaponInfo;

WeaponInfo weaponCatalog[] = {
    {101, "Rusty Dagger", 12},
    {102, "Iron Shiv", 18},
    {103, "Steel Broadsword", 28},
    {104, "Dragon Slayer", 50}
};
int catalogSize = 4;

int getWeaponDamage(int id) {
    for (int i = 0; i < catalogSize; i++) {
        if (weaponCatalog[i].id == id) return weaponCatalog[i].damage;
    }
    return 10;
}

const char* getWeaponName(int id) {
    for (int i = 0; i < catalogSize; i++) {
        if (weaponCatalog[i].id == id) return weaponCatalog[i].name;
    }
    return "Unknown Weapon";
}


// 1. LINKED LIST: THE MONSTER LINE

MonsterNode *monsterHead = NULL;

void addMonster(char name[], int hp, int damage, int lootID) {
    MonsterNode *newNode = (MonsterNode *)malloc(sizeof(MonsterNode));
    strcpy(newNode->name, name);
    newNode->hp = hp;
    newNode->damage = damage;
    newNode->lootID = lootID;
    newNode->next = NULL;

    if (monsterHead == NULL) {
        monsterHead = newNode;
    } else {
        MonsterNode *curr = monsterHead;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

void removeFrontMonster() {
    if (monsterHead == NULL) return;
    MonsterNode *temp = monsterHead;
    monsterHead = monsterHead->next;
    free(temp);
}

void displayMonsterLine() {
    printf("\n--- HALLWAY MONSTER LINE (Linked List) ---\n");
    if (monsterHead == NULL) {
        printf("Empty (Hallway Cleared!)\n");
    } else {
        MonsterNode *curr = monsterHead;
        int pos = 1;
        while (curr != NULL) {
            printf("%d. %s [HP: %d | ATK: %d]%s\n",
                   pos++, curr->name, curr->hp, curr->damage,
                   curr == monsterHead ? " <-- FRONT TARGET" : "");
            curr = curr->next;
        }
    }
}


// 2. LINKED STACK: THE LOOT PILE (LIFO)

Node *lStackTop = NULL;

void pushLinkedStack(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = lStackTop;
    lStackTop = newNode;
}

int popLinkedStack() {
    if (lStackTop == NULL) return -1;
    Node *temp = lStackTop;
    int val = temp->data;
    lStackTop = lStackTop->next;
    free(temp);
    return val;
}

void displayLinkedStack() {
    printf("Loot Pile (Linked Stack - Top to Bottom): ");
    if (lStackTop == NULL) {
        printf("Empty\n");
    } else {
        Node *curr = lStackTop;
        while (curr != NULL) {
            printf("[%d: %s]%s", curr->data, getWeaponName(curr->data), curr->next == NULL ? "" : " -> ");
            curr = curr->next;
        }
        printf("\n");
    }
}


// 3. LINKED QUEUE: THE COMBAT NOTEBOOK (FIFO)

Node *lQueueFront = NULL;
Node *lQueueRear = NULL;

void enqueueLinked(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (lQueueRear == NULL) {
        lQueueFront = lQueueRear = newNode;
    } else {
        lQueueRear->next = newNode;
        lQueueRear = newNode;
    }
}

int dequeueLinked() {
    if (lQueueFront == NULL) return -1;
    Node *temp = lQueueFront;
    int val = temp->data;
    lQueueFront = lQueueFront->next;
    if (lQueueFront == NULL) {
        lQueueRear = NULL;
    }
    free(temp);
    return val;
}

// Reads and clears the FIFO Combat Notebook chronologically after a round
void displayAndClearCombatNotebook() {
    printf("\n--- COMBAT NOTEBOOK (Linked Queue - Chronological Log) ---\n");
    if (lQueueFront == NULL) {
        printf("Empty\n");
        return;
    }
    while (lQueueFront != NULL) {
        int eventCode = dequeueLinked();
        if (eventCode > 0) {
            printf("> Player dealt %d DMG to front monster!\n", eventCode);
        } else if (eventCode < 0) {
            printf("> Front monster counter-attacked Player for %d DMG!\n", -eventCode);
        } else {
            printf("> Monster defeated and dropped loot onto the pile!\n");
        }
    }
}

// 4. ARRAY, BUBBLE SORT & LINEAR SEARCH: BACKPACK

int insert(int a[], int n, int idx, int value) {
    if (n >= MAX_BACKPACK) {
        printf("Backpack Full! Drop an item first.\n");
        return n;
    }
    for (int i = n; i > idx; i--) {
        a[i] = a[i - 1];
    }
    a[idx] = value;
    return n + 1;
}

int deleteByValue(int a[], int n, int delVal) {
    int delidx = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] == delVal) {
            delidx = i;
            break;
        }
    }
    if (delidx == -1) return n;

    for (int i = delidx; i < n - 1; i++) {
        a[i] = a[i + 1];
    }
    return n - 1;
}

// Bubble Sort: Push strongest weapons right, keep weakest left
void bubbleSort(int a[], int n) {
    for (int i = n - 1; i >= 1; i--) {
        for (int j = 0; j < i; j++) {
            if (getWeaponDamage(a[j]) > getWeaponDamage(a[j + 1])) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

// Linear Search: Scan slots sequentially for target Weapon ID
int linearSearch(int a[], int n, int target, int *comps) {
    *comps = 0;
    for (int i = 0; i < n; i++) {
        (*comps)++;
        if (a[i] == target) return i;
    }
    return -1;
}

void printBackpack(int a[], int n) {
    printf("\n--- YOUR BACKPACK (%d/%d Slots) ---\n", n, MAX_BACKPACK);
    if (n == 0) {
        printf("Empty\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("Slot %d: [ID: %d] %s (DMG: %d)\n",
               i, a[i], getWeaponName(a[i]), getWeaponDamage(a[i]));
    }
}

// MAIN GAME LOOP (THE CORE LOOP)

int main(void) {
    int backpack[MAX_BACKPACK];
    int n = 0;

    // Player stats & starter weapon (ID 101: Rusty Dagger)
    int playerHP = 70;
    int equippedWeaponID = 101;
    n = insert(backpack, n, 0, equippedWeaponID);

    // 1. Encounter: Spawn monster linked list
    addMonster("Hallway Rat", 20, 5, 102);
    addMonster("Skeleton Guard", 35, 10, 103);
    addMonster("Dungeon Warden", 60, 15, 104);

    printf("=========================================\n");
    printf("        WELCOME TO HALLWAY COMBAT        \n");
    printf("=========================================\n");

    int choice;
    while (playerHP > 0 && monsterHead != NULL) {
        displayMonsterLine();
        displayLinkedStack();
        printf("\nPlayer HP: %d | Equipped: [ID: %d] %s (DMG: %d)\n",
               playerHP, equippedWeaponID,
               getWeaponName(equippedWeaponID), getWeaponDamage(equippedWeaponID));

        printf("\n1. Fight Front Monster (Linked List + Queue Log)\n");
        printf("2. Collect Top Loot (Pop Linked Stack -> Array Insert)\n");
        printf("3. Organize Backpack (Bubble Sort)\n");
        printf("4. Equip Weapon by ID (Linear Search)\n");
        printf("5. Drop Weapon by ID (Delete By Value)\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // 2. Combat: Fight front target & Enqueue turn events (FIFO)
            int dmg = getWeaponDamage(equippedWeaponID);
            monsterHead->hp -= dmg;
            enqueueLinked(dmg); // Positive integer = Player damage dealt

            if (monsterHead->hp <= 0) {
                enqueueLinked(0); // 0 = Monster defeated event
                // 3. Victory: Push dropped loot onto Linked Stack (LIFO)
                pushLinkedStack(monsterHead->lootID);
                removeFrontMonster();
            } else {
                playerHP -= monsterHead->damage;
                enqueueLinked(-(monsterHead->damage)); // Negative integer = Monster counter-attack
            }

            // Dequeue & read combat log chronologically after round
            displayAndClearCombatNotebook();

        } else if (choice == 2) {
            // Pop newest loot from Linked Stack & insert into fixed 5-slot array
            if (lStackTop == NULL) {
                printf("Loot Pile is empty!\n");
            } else if (n >= MAX_BACKPACK) {
                printf("Backpack Full (5/5)! Drop old gear first.\n");
            } else {
                int lootID = popLinkedStack();
                n = insert(backpack, n, n, lootID);
                printf("Collected [ID: %d] %s into backpack!\n", lootID, getWeaponName(lootID));
            }

        } else if (choice == 3) {
            // 4. Armory: Bubble Sort (Weakest Left -> Strongest Right)
            bubbleSort(backpack, n);
            printf("Backpack organized using Bubble Sort!\n");
            printBackpack(backpack, n);

        } else if (choice == 4) {
            // 4. Armory: Linear Search by Weapon ID
            printBackpack(backpack, n);
            int targetID, comps = 0;
            printf("Enter Weapon ID to equip: ");
            scanf("%d", &targetID);

            int idx = linearSearch(backpack, n, targetID, &comps);
            if (idx != -1) {
                equippedWeaponID = backpack[idx];
                printf("Equipped [ID: %d] %s from Slot %d (Comparisons: %d)\n",
                       equippedWeaponID, getWeaponName(equippedWeaponID), idx, comps);
            } else {
                printf("Weapon ID %d not found (Comparisons: %d)\n", targetID, comps);
            }

        } else if (choice == 5) {
            // Drop old gear from 5-slot backpack
            printBackpack(backpack, n);
            int delID;
            printf("Enter Weapon ID to drop: ");
            scanf("%d", &delID);
            int oldN = n;
            n = deleteByValue(backpack, n, delID);
            if (n < oldN) {
                printf("Dropped Weapon ID %d.\n", delID);
            } else {
                printf("Weapon ID %d not found in backpack.\n", delID);
            }

        } else if (choice == 0) {
            break;
        }
    }

    if (playerHP <= 0) {
        printf("\nGAME OVER! You were defeated in the hallway.\n");
    } else if (monsterHead == NULL) {
        printf("\nVICTORY! You cleared the entire hallway!\n");
    }

    return 0;
