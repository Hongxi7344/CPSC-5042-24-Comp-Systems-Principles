/**
 * @file Wriggler.cpp - A Wriggling Worm!
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 */

#include "Wriggler.h"

void Wriggler::render(PixelMatrix &pxm) const {
    const int N = 11;
    const RGB PINK(0xff, 0x00, 0xff);
    const RGB BLOOD(0x8a, 0x03, 0x03);
    int row[N], col[N];
    int c = COLUMN;
    switch(state) {
        case A:
        case C:
            for (int i = 0; i < N; i++) {
                row[i] = ROW;
                col[i] = c++;
            }
            break;
        case B:
            row[0] = row[1] = row[4] = ROW;
            row[5] = row[6] = row[9] = ROW;
            row[10] = ROW;
            row[2] = row[3] = ROW + 1;
            row[7] = row[8] = ROW + 1;
            col[0] = COLUMN + 1;
            col[1] = col[2] = col[0] + 1;
            col[3] = col[4] = col[1] + 1;
            col[5] = col[3] + 1;
            col[6] = col[7] = col[5] + 1;
            col[8] = col[9] = col[6] + 1;
            col[10] = col[8] + 1;
            break;
        case D:
            row[0] = row[1] = row[4] = ROW;
            row[5] = row[6] = row[9] = ROW;
            row[10] = ROW;
            row[2] = row[3] = ROW - 1;
            row[7] = row[8] = ROW - 1;
            col[0] = COLUMN + 3;
            col[1] = col[2] = col[0] + 1;
            col[3] = col[4] = col[1] + 1;
            col[5] = col[3] + 1;
            col[6] = col[7] = col[5] + 1;
            col[8] = col[9] = col[6] + 1;
            col[10] = col[8] + 1;
            break;
    }
    for (int i = 0; i < N; i++)
        pxm.paint(row[i], col[i], i % 2 == 0 ? BLOOD : PINK);
}

void Wriggler::move() {
    switch(state) {
        case A:
            state = B;
            break;
        case B:
            state = C;
            break;
        case C:
            state = D;
            break;
        case D:
            state = A;
            break;
    }
}

