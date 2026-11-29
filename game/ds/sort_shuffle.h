/*
 * ds/sort_shuffle.h  -  Fisher-Yates shuffle (gate buffs, wish rewards) and insertion sort (top-5 leaderboard)
 * Owner: Sushanto
 */
#ifndef DS_SORT_SHUFFLE_H
#define DS_SORT_SHUFFLE_H

// =============================================================
//  5. FISHER-YATES SHUFFLE  (mix an array randomly)
// =============================================================
void shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// =============================================================
//  6. INSERTION SORT  (highest score first)
// =============================================================
void insertionSort(ScoreEntry arr[], int n) {
    for (int i = 1; i < n; i++) {
        ScoreEntry key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].score < key.score) {
            arr[j + 1] = arr[j];      // shift smaller scores to the right
            j--;
        }
        arr[j + 1] = key;
    }
}

#endif
