/*
 * ds/linked_list.h  -  singly linked lists for enemies (insert at end) and bullets (insert at front)
 * Owner: Md Asif
 */
#ifndef DS_LINKED_LIST_H
#define DS_LINKED_LIST_H

// =============================================================
//  1. LINKED LIST OF ENEMIES  (insert at END)
// =============================================================
struct EnemyNode {
    Enemy data;
    EnemyNode* next;
};

void addEnemy(EnemyNode*& head, Enemy e) {
    EnemyNode* newNode = new EnemyNode;
    newNode->data = e;
    newNode->next = NULL;

    if (head == NULL) {               // empty list -> new node is the head
        head = newNode;
        return;
    }
    EnemyNode* temp = head;           // walk to the last node
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;             // link it at the end
}

int countEnemies(EnemyNode* head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

// delete every enemy marked dead, using the prev / current pointer method
void removeDeadEnemies(EnemyNode*& head) {
    EnemyNode* prev = NULL;
    EnemyNode* cur = head;
    while (cur != NULL) {
        if (cur->data.dead) {
            EnemyNode* toDelete = cur;
            if (prev == NULL) head = cur->next;     // deleting the first node
            else prev->next = cur->next;            // deleting a middle / last node
            cur = cur->next;
            delete toDelete;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}

void clearEnemies(EnemyNode*& head) {
    while (head != NULL) {
        EnemyNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// =============================================================
//  2. LINKED LIST OF BULLETS  (insert at FRONT -> O(1))
// =============================================================
struct BulletNode {
    Bullet data;
    BulletNode* next;
};

void addBullet(BulletNode*& head, Bullet b) {
    BulletNode* newNode = new BulletNode;
    newNode->data = b;
    newNode->next = head;             // point to the old first node
    head = newNode;                   // become the new first node
}

int countBullets(BulletNode* head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

void removeDeadBullets(BulletNode*& head) {
    BulletNode* prev = NULL;
    BulletNode* cur = head;
    while (cur != NULL) {
        if (cur->data.dead) {
            BulletNode* toDelete = cur;
            if (prev == NULL) head = cur->next;
            else prev->next = cur->next;
            cur = cur->next;
            delete toDelete;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}

void clearBullets(BulletNode*& head) {
    while (head != NULL) {
        BulletNode* temp = head;
        head = head->next;
        delete temp;
    }
}

#endif
