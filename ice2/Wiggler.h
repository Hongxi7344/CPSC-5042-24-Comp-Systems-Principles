/**
 * @file Wiggler.h - A Wiggling Worm!
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 */

#pragma once
#include "Wriggler.h"

/**
 * @class Wiggler - Critter that wiggles around like an inch worm on the screen.
 *
 * Rendered as a 7-pixel green and white body whose midsection oscillates
 * on each movement. There are four body states that are cycled through as
 * time passes.
 */
class Wiggler : public Wriggler{
public:
    const static int ROW = 6, COLUMN = 25;  // where the wiggler wiggles
    Wiggler() : Wriggler() {}  // wiggler starts out in state A
    void render(PixelMatrix &pxm) const override;
};


