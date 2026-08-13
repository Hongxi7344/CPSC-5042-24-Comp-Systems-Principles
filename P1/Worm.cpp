/**
 * @file Worm.cpp
 * @author Hongxi Zhang
 * @Time: 04/21/2024
 */
#include "Worm.h"

Worm::Worm(int startRow, int startCol, int speed, const RGB& color, PixelMatrix& pxm)
        : row(startRow), col(startCol), wormSpeed(speed), wormColor(color), movingRight(true) {
    pxm.getSize(maxRows, maxCols);
    deathFlag = false;
}

/**
 * Destructor for the Worm class.
 */
Worm::~Worm() {}

/**
 * Marks the worm as destroyed by setting its death flag.
 */
void Worm::destroy() {
    deathFlag = true;
}

/**
 * Checks if the worm is still alive (not destroyed).
 * @return True if the worm is alive, otherwise false.
 */
bool Worm::isAlive() const {
    return !deathFlag;
}


/**
 * Moves the worm in the PixelMatrix based on its current direction and speed.
 * Clears the previous position and renders at the new position.
 * @param pxm Reference to the PixelMatrix where the worm is rendered.
 */
void Worm::move(PixelMatrix& pxm) {
    // Stop movement if the worm is not alive
    if (!isAlive()) return;

    // Clear the worm's current rendering
    clearRender( pxm);
    int oldCol = col;
    if (movingRight) {
        // Move right and wrap around
        col = (col + wormSpeed) % maxCols;
    } else {
        // Move left and wrap around
        col = (col - wormSpeed + maxCols) % maxCols;
    }
    // Render at new position
    render(pxm);
    // Clear the tail segment of the worm
    if (movingRight) {
        pxm.paint(row, (oldCol - 1 + maxCols) % maxCols, RGB::TRANSPARENT);
    } else {
        pxm.paint(row, (oldCol + length) % maxCols, RGB::TRANSPARENT);
    }
}

/**
 * Renders the worm on the PixelMatrix using its color and position.
 * @param pxm Reference to the PixelMatrix where the worm is drawn.
 */
void Worm::render(PixelMatrix& pxm) {
    for (int i = 0; i < length; ++i) {
        int pos = (col + i) % maxCols;
        if (!movingRight) pos = (col - i + maxCols) % maxCols;
        pxm.paint(row, pos, wormColor);
    }
}

/**
 * Clears the rendering of the worm from the PixelMatrix.
 * Typically used before a move to erase the previous position.
 * @param pxm Reference to the PixelMatrix where the worm is cleared.
 */
void Worm::clearRender(PixelMatrix& pxm){
    for(int i = 0; i < length; ++i){
        pxm.paint(row, (col+i) % maxCols, RGB::BLACK);
    }
}
int Worm::getRow() const {
    return row;
}

int Worm::getCol() const {
    return col;
}
