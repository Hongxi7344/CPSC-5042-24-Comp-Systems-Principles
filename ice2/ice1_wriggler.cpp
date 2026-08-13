/**
 * @file ice1_wriggler.cpp - in-class exercise to have a wriggling worm in a thread
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 */

#include <string>
#include <sstream>
#include <future>
#include <atomic>
#include "Terminal.h"
#include "Wriggler.h"

using namespace std;

int play(Terminal *t, PixelMatrix *pxm, Wriggler *jake, atomic_flag *flag) {
    const RGB BG_COLOR = RGB::BLACK;
    const int THROTTLE = 50;  // milliseconds of pause between generations
    // const int GENERATIONS = 40; // number of wriggles

    int rows, cols;
    t->getSize(rows, cols);

    int generations = 0;
    while (!flag->test()) {
    //for (int generation = 0; generation < GENERATIONS; generation++) {
        // this generation
        generations++;
        pxm->paint(0, 0, rows, cols, BG_COLOR);  // fresh screen
        jake->render(*pxm);  // have Jake paint himself on the canvas
        t->paint(*pxm);      // transfer the canvas to the screen

        // prepare for next generation:
        this_thread::sleep_for(chrono::milliseconds(THROTTLE));
        jake->move();       // move Jake to next state
    }
    return generations;
}

int main() {
    Terminal *t = new Terminal;
    int rows, cols;
    t->getSize(rows, cols);
    if (rows < Wriggler::ROW + 5 || cols < Wriggler::COLUMN + 8)
        throw invalid_argument("terminal is too small!");

    // std::cout won't work now, but you can print out stuff on the terminal:
    //     stringstream message;
    //     message << "(rows, cols): " << rows << ", " << cols << endl;
    //     t->setText(10, 5, message.str());
    //     t->getKey();

    PixelMatrix *pxm = new PixelMatrix(rows, cols);
    t->paint(*pxm);
    Wriggler *jake = new Wriggler();

    atomic_flag *stop = new atomic_flag();
    future<int> handle = async(play, t, pxm, jake, stop);  // thread creation
    // first try this: this_thread::sleep_for(chrono::seconds(3));
    // but the following is how to block on keyboard input on the terminal
    t->getKey();
    stop->test_and_set();
    int generations = handle.get();
    delete stop;

    delete t;
    delete pxm;
    delete jake;
    cout << "You played " << generations << " generations" << endl;
    return EXIT_SUCCESS;
}
