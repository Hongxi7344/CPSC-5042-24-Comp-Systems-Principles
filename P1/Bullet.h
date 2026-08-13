/**
 * @file Bullet.h - class for controlling bullet-like entities in a game
 *                  environment
 * @author Hongxi Zhang
 * @Time: 04/21/2024
 */

#ifndef P1_TEST_BULLET_H
#define P1_TEST_BULLET_H

#pragma once
#include "RGB.h"
#include "PixelMatrix.h"
#include <atomic>

/**
 * @class Bullet - controls a bullet-like entity in a graphical game environment
 *
 * This class manages the behavior, rendering, and state of a bullet in the game.
 * It uses atomic operations to safely manage state changes in a multithreaded
 * context, ensuring thread-safe interactions when bullets are moved or their
 * state is changed.
 */
class Bullet {
public:
    /**
     * Constructor to initialize a bullet with its starting position, speed,
     * color, and associated PixelMatrix.
     * @param startRow Initial row position of the bullet.
     * @param startCol Initial column position of the bullet.
     * @param speed Movement speed of the bullet.
     * @param color Color of the bullet.
     * @param pxm Reference to the PixelMatrix where the bullet is displayed.
     */
    Bullet(int startRow, int startCol, int speed, const RGB& color, PixelMatrix& pxm);

    /**
     * Virtual destructor to allow proper cleanup in derived classes.
     */
    virtual ~Bullet();

    /**
     * Moves the bullet in its current direction within the PixelMatrix.
     * @param pxm Reference to the PixelMatrix for updating bullet's position.
     */
    void move(PixelMatrix& pxm);

    /**
     * Marks the bullet as destroyed, making it inactive in the game.
     */
    void destroy();

    /**
     * Checks if the bullet is still active (not destroyed).
     * @return true if the bullet is alive, false otherwise.
     */
    bool isAlive() const;

    /**
     * Renders the bullet on the PixelMatrix.
     * @param pxm Reference to the PixelMatrix where the bullet will be drawn.
     */
    void render(PixelMatrix& pxm);

    /**
     * Clears the bullet's rendering from the PixelMatrix, usually called before
     * a move or when destroyed.
     * @param pxm Reference to the PixelMatrix where the bullet will be cleared.
     */
    void clearRender(PixelMatrix& pxm);

    /**
     * Get the current row of the bullet's head.
     * @return The row number where the bullet's head is located.
     */
    int getRow() const;

    /**
     * Get the current column of the bullet's head.
     * @return The column number where the bullet's head is located.
     */
    int getCol() const;

protected:
    std::atomic<bool> deathFlag;  // Atomic flag to safely manage the alive/dead state across threads
    int row, col;                 // The current location of the bullet
    int bulletSpeed;              // The speed at which the bullet moves
    RGB bulletColor;              // The color of the bullet, used in rendering
    bool movingUp;                // Direction of movement: true if moving up, false if down
    int Length = 5;               // Length of the bullet, assumed to represent its size for collision detection
    int maxRow, maxCol;           // Maximum dimensions of the PixelMatrix where the bullet can move
};
#endif //P1_TEST_BULLET_H
