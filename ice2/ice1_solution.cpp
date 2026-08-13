/**
 * @file ice1_wriggler.cpp - in-class exercise to have a wriggling worm in a thread
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 * This is the solution to the lab that has the wriggling done in a thread while
 * the main thread waits for a user keystroke.
 */

#include <string>
#include <sstream>
#include <future>
#include "Terminal.h"
#include "Wriggler.h"

using namespace std;

/**
 * This is the function running in the other thread.
 * @param t     the terminal emulator
 * @param pxm   the pixel matrix modeling the terminal window
 * @param jake  the wriggler
 * @param stop  signal to watch; exit when set
 * @return number of generations drawn
 */
int play(Terminal *t, PixelMatrix *pxm, Wriggler *jake, atomic_flag *stop) {
    const RGB BG_COLOR = RGB::BLACK;
    const int THROTTLE = 50;  // milliseconds of pause between generations

    int rows, cols;
    pxm->getSize(rows, cols);

    int generations = 0;
    while (!stop->test()) {
        generations++;

        // this generation
        pxm->paint(0, 0, rows, cols, BG_COLOR);  // fresh screen
        jake->render(*pxm);  // have Jake paint himself on the canvas
        t->paint(*pxm);      // transfer the canvas to the screen

        // prepare for next generation:
        this_thread::sleep_for(chrono::milliseconds(THROTTLE));
        jake->move();       // move Jake to next state
    }
    return generations;
}

/**
 * main thread
 * @return
 * @throws invalid_argument if the terminal is too small to play
 */
int main() {
    const int WAIT_TIME = 3;  // seconds to wait before telling Jake to stop
    cout << "Stop the wriggler by typing any key." << endl;
    cout << "Try making it wriggle exactly 100 times!" << endl;
    this_thread::sleep_for(chrono::seconds(WAIT_TIME));

    Terminal *t = new Terminal();
    int rows, cols;
    t->getSize(rows, cols);
    PixelMatrix *pxm = new PixelMatrix(rows, cols);
    t->paint(*pxm);
    Wriggler *jake = new Wriggler();
    atomic_flag *stop = new atomic_flag();
    future<int> player = std::async(play, t, pxm, jake, stop);

    // in the main thread wait for a key from the user
    t->getKey();
    stop->test_and_set();
    int played = player.get();  // blocks waiting for play's thread to finish

    delete t;
    delete pxm;
    delete jake;
    delete stop;

    cout << "Jake wriggled " << played << " times!" << endl;
    return EXIT_SUCCESS;
}


