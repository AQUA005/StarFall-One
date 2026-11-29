/*
 * ds/stack.h  -  array stack (LIFO) for menu navigation
 * Owner: Snigdha Chakma
 */
#ifndef DS_STACK_H
#define DS_STACK_H

// =============================================================
//  4. STACK  (menu navigation)  Last In, First Out
//  Opening a page PUSHES it. The Back button POPS it.
//  The page on TOP is the one you see.
// =============================================================
const int MAX_SCREENS = 16;

struct ScreenStack {
    int items[MAX_SCREENS];
    int top;                          // -1 = empty
};

void initStack(ScreenStack& s)    { s.top = -1; }
bool isStackEmpty(ScreenStack& s) { return s.top == -1; }
bool isStackFull(ScreenStack& s)  { return s.top == MAX_SCREENS - 1; }

void push(ScreenStack& s, int value) {
    if (isStackFull(s)) return;       // overflow -> ignore
    s.top++;
    s.items[s.top] = value;
}

int pop(ScreenStack& s) {
    if (isStackEmpty(s)) return -1;   // underflow
    int value = s.items[s.top];
    s.top--;
    return value;
}

int peek(ScreenStack& s) {
    if (isStackEmpty(s)) return -1;
    return s.items[s.top];
}

#endif
