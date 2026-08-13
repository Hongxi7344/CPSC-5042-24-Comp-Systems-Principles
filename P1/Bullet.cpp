/**
 * @file Bullet.cpp
 * @author Hongxi Zhang
 * @Time: 04/21/2024
 */
#include "Bullet.h"
Bullet::Bullet(int startRow, int startCol, int speed, const RGB& color, PixelMatrix& pxm)
        : row(startRow), col(startCol), bulletSpeed(speed), bulletColor(color), movingUp(true) {
    pxm.getSize(maxRow, maxCol);
    deathFlag = false;
}

/**
 * Destructor for the Bullet class.
 */
Bullet::~Bullet() {}

/**
 * Marks the bullet as destroyed by setting its death flag.
 */
void Bullet::destroy() {
    deathFlag = true;
}

/**
 * Checks if the bullet is still active (not destroyed).
 * @return True if the bullet is alive, otherwise false.
 */
bool Bullet::isAlive() const {
    return !deathFlag;
}

/**
 * Moves the bullet in the PixelMatrix based on its current direction and speed.
 * Clears the previous position and renders at the new position.
 * @param pxm Reference to the PixelMatrix where the bullet is rendered.
 */
void Bullet::move(PixelMatrix& pxm) {
    // Stop movement if the bullet is not alive
    if (!isAlive()) return;

    // Clear the bullet's current rendering
    clearRender(pxm);
    int oldRow = row;
    if (movingUp) {
        row = (row - bulletSpeed + maxRow) % maxRow;
    } else {
        row = (row + bulletSpeed) % maxRow;
    }
    // Render at new position
    render(pxm);

    // Clear the tail segment of the bullet
    if (movingUp) {
        pxm.paint((oldRow + Length) % maxRow, col, RGB::TRANSPARENT);
    } else {
        pxm.paint((oldRow - 1 + maxRow) % maxRow, col, RGB::TRANSPARENT);
    }
}

/**
 * Renders the bullet on the PixelMatrix using its color and position.
 * @param pxm Reference to the PixelMatrix where the bullet will be drawn.
 */
void Bullet::render(PixelMatrix& pxm) {
    for (int i = 0; i < Length; ++i) {
        int pos = (row - i + maxRow) % maxRow;
        if (!movingUp) pos = (row + i) % maxRow;
        pxm.paint(pos, col, bulletColor);
    }
}

/**
 * Clears the rendering of the bullet from the PixelMatrix.
 * Typically used before a move to erase the previous position.
 * @param pxm Reference to the PixelMatrix where the bullet is cleared.
 */
void Bullet::clearRender(PixelMatrix& pxm) {
    for (int i = 0; i < Length; ++i) {
        pxm.paint((row - i + maxRow) % maxRow, col, RGB::BLACK);
    }
}

int Bullet::getRow() const {
    return row;
}

int Bullet::getCol() const {
    return col;
}

