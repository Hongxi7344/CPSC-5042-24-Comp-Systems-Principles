/**
 * @file Wiggler.cpp - A Wiggling Worm!
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 */

#include "Wiggler.h"

void Wiggler::render(PixelMatrix &pxm) const {
    const int N = 11;
    int col[N], row[N];
    int c = ROW;
    switch(state) {
        case A:
        case C:
            for (int i = 0; i < N; i++) {
                col[i] = COLUMN;
                row[i] = c++;
            }
            break;
        case B:
            col[0] = col[1] = col[4] = COLUMN;
            col[5] = col[6] = col[9] = COLUMN;
            col[10] = COLUMN;
            col[2] = col[3] = COLUMN + 1;
            col[7] = col[8] = COLUMN + 1;
            row[0] = ROW + 1;
            row[1] = row[2] = row[0] + 1;
            row[3] = row[4] = row[1] + 1;
            row[5] = row[3] + 1;
            row[6] = row[7] = row[5] + 1;
            row[8] = row[9] = row[6] + 1;
            row[10] = row[8] + 1;
            break;
        case D:
            col[0] = col[1] = col[4] = COLUMN;
            col[5] = col[6] = col[9] = COLUMN;
            col[10] = COLUMN;
            col[2] = col[3] = COLUMN - 1;
            col[7] = col[8] = COLUMN - 1;
            row[0] = ROW + 3;
            row[1] = row[2] = row[0] + 1;
            row[3] = row[4] = row[1] + 1;
            row[5] = row[3] + 1;
            row[6] = row[7] = row[5] + 1;
            row[8] = row[9] = row[6] + 1;
            row[10] = row[8] + 1;
            break;
    }
    for (int i = 0; i < N; i++)
        pxm.paint(row[i], col[i], i % 2 == 0 ? RGB::WHITE : RGB::GREEN);
}


