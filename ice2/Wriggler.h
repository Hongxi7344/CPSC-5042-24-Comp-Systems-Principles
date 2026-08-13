/**
 * @file Wriggler.h - A Wriggling Worm!
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 */

#pragma once
#include "PixelMatrix.h"

/**
 * @class Wriggler - Critter that wriggles around like an inch worm on the screen.
 *
 * Rendered as an 11-pixel pink and red body whose midsection oscillates
 * on each movement. There are four body states that are cycled through as
 * time passes.
 */
class Wriggler {
public:
    const static int ROW = 10, COLUMN = 20;  // where the wriggler wriggles
    Wriggler() : state(A) {}  // wriggler starts out in state A
    virtual ~Wriggler() {};
    virtual void move();
    virtual void render(PixelMatrix &pxm) const;
protected:
    enum State {A, B, C, D};  // four oscillation position states
    State state;

};



