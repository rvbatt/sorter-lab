#include "sorting.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int compare_unsigned(const void *left, const void *right);
void swap(unsigned *array, short position_a, short position_b);

double sort_array(const char *algorithm, unsigned *array, short len) {
    clock_t startTick, endTick;

    if (strcmp(algorithm, "benchmark") == 0) {
        startTick = clock();
        qsort(array, len, sizeof(unsigned), compare_unsigned);
        endTick = clock();
    } else if (strcmp(algorithm, "no") == 0) {
        return 0.0;
    } else if (strcmp(algorithm, "selection") == 0) {
        startTick = clock();
        selection_sort(array, len);
        endTick = clock();
    } else if (strcmp(algorithm, "doubleSelection") == 0) {
        startTick = clock();
        double_selection_sort(array, len);
        endTick = clock();
    } else {
        printf("Unknown sorting algorithm: %s\n", algorithm);
        return -1;
    }

    return (double)(endTick - startTick) / CLOCKS_PER_SEC;
}

void selection_sort(unsigned *array, short len) {
    short currPos, minPos, pos;
    unsigned currVal, minVal, val;

    for (currPos = 0; currPos < len; ++currPos) {
        currVal = array[currPos];

        minPos = currPos;
        minVal = currVal;

        for (pos = currPos + 1; pos < len; ++pos) {
            val = array[pos];
            if (val < minVal) {
                minVal = val;
                minPos = pos;
            }
        }

        array[currPos] = minVal;
        array[minPos] = currVal;
    }
}

void double_selection_sort(unsigned *array, short len) {
    short step, minPos, maxPos, pos;
    unsigned minVal, maxVal, val;

    for (step = 0; step < len / 2; ++step) {
        minVal = array[step];
        maxVal = array[len - 1 - step];

        if (maxVal < minVal) { // swap min and max
            val = minVal;
            minVal = maxVal;
            maxVal = val;

            minPos = len - 1 - step;
            maxPos = step;
        } else {
            minPos = step;
            maxPos = len - 1 - step;
        }

        for (pos = step + 1; pos < len - 1 - step; ++pos) {
            val = array[pos];
            if (val < minVal) {
                minVal = val;
                minPos = pos;
            }
            if (val > maxVal) {
                maxVal = val;
                maxPos = pos;
            }
        }

        swap(array, step, minPos);
        if (maxPos == step) {
            swap(array, len - 1 - step, minPos);
        } else {
            swap(array, len - 1 - step, maxPos);
        }
    }
}

int compare_unsigned(const void *left, const void *right) {
    return (*(unsigned *)left - *(unsigned *)right);
}

void swap(unsigned *array, short position_a, short position_b) {
    unsigned valA;
    if (position_a != position_b) {
        valA = array[position_a];
        array[position_a] = array[position_b];
        array[position_b] = valA;
    }
}