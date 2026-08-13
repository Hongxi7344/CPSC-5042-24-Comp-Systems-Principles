/**
 * @file Worm.h - class for controlling worm-like entities in a game environment
 * @author Hongxi Zhang
 * @Time: 04/21/2024
 */

#ifndef TERMINAL_INCHWORM_H
#define TERMINAL_INCHWORM_H
#pragma once
#include <atomic>
#include <future>
#include "RGB.h"
#include "PixelMatrix.h"

using namespace std;

/**
 * @class Worm - controls a worm-like entity in a graphical game environment
 *
 * This class manages the behavior, rendering, and state of a worm in the game.
 * It uses atomic operations to safely manage state changes in a multithreaded
 * context.
 */
class Worm {
public:
    /**
     * Constructor to initialize a worm with its starting position, speed,
     * color, and associated PixelMatrix.
     * @param startRow Initial row position of the worm.
     * @param startCol Initial column position of the worm.
     * @param speed Movement speed of the worm.
     * @param color Color of the worm.
     * @param pxm Reference to the PixelMatrix where the worm is displayed.
     */
    Worm(int startRow, int startCol, int speed, const RGB& color, PixelMatrix& pxm);

    /**
     * Virtual destructor to allow proper cleanup in derived classes.
     */
    virtual ~Worm();

    /**
     * Move the worm in its current direction in the PixelMatrix.
     * @param pxm Reference to the PixelMatrix for updating worm's position.
     */
    void move(PixelMatrix& pxm);

    /**
     * Marks the worm as destroyed, making it inactive in the game.
     */
    void destroy();

    /**
     * Checks if the worm is still active (not destroyed).
     * @return true if the worm is alive, false otherwise.
     */
    bool isAlive() const;

    /**
     * Renders the worm on the PixelMatrix.
     * @param pxm Reference to the PixelMatrix where the worm will be drawn.
     */
    void render(PixelMatrix& pxm);

    /**
     * Clears the worm's rendering from the PixelMatrix, usually called before
     * a move or when destroyed.
     * @param pxm Reference to the PixelMatrix where the worm will be cleared.
     */
    void clearRender(PixelMatrix& pxm);

    /**
     * Get the current row of the worm's head.
     * @return The row number where the worm's head is located.
     */
    int getRow() const;

    /**
     * Get the current column of the worm's head.
     * @return The column number where the worm's head is located.
     */
    int getCol() const;

protected:
    std::atomic<bool> deathFlag;  // Atomic flag to safely manage the alive/dead state across threads
    int row, col;                 // The current head location of the worm
    int wormSpeed;                // The speed at which the worm moves
    RGB wormColor;                // The color of the worm, used in rendering
    bool movingRight;             // Direction of movement: true if moving right, false if left
    int length = 5;               // Length of the worm, default is 5 segments
    int maxRows, maxCols;         // Maximum dimensions of the PixelMatrix where the worm can move
};


#endif //TERMINAL_INCHWORM_H
