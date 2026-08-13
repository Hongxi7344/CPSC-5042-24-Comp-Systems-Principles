/**
 * @file ice2_wiggler.cpp - in-class exercise to have two worms each in their own thread
 * @author Kevin Lundeen
 * @see "Seattle University, CPSC 5042, Spring 2024"
 * This will continue on from ICE1 where we had one wriggler worm. Here we'll have two
 * worms: The Wriggler and The Wiggler. Each will run in its own thread and we'll use
 * the main thread to paint the terminal window. This adds the use of a mutex to protect
 * the pixel matrix and a barrier to synchronize the generations.
 */

#include <iostream>
#include <future>
#include <barrier>
#include "Terminal.h"
#include "Wriggler.h"
#include "Wiggler.h"

using namespace std;

/**
 * @class ScreenManager handles the game play, synchronizing with the other threads
 */
class ScreenManager {
public:
    ScreenManager(Wriggler *worm, PixelMatrix *pxm, mutex *m, barrier<> *b) : worm(worm), pxm(pxm), lock(m), meetup(b) {}

    /**
     * This is the method running in the threads.
     * @return number of generations drawn
     */
    int play() {
        int generations = 0;
        while (!stop.test()) {
            generations++;

            // paint myself on the canvas (but avoid "mixed bodies" with the mutex)
            lock->lock();
            worm->render(*pxm);
            lock->unlock();


            // once we've all met up, all the rendering is done; wait for resumption point
            meetup->arrive_and_wait();

            // once the previous generation has been painted, move worm to next state
            meetup->arrive_and_wait();
            worm->move();
        }
        meetup->arrive_and_drop();
        return generations;
    }

public:
    atomic_flag stop;

private:
    Wriggler *worm;
    PixelMatrix *pxm;
    mutex *lock;
    barrier<> *meetup;
};


/**
 * main thread
 */
int main() {
    const RGB BG_COLOR = RGB::BLACK;
    const int WAIT_TIME = 1;  // seconds to wait before starting
    const int THROTTLE = 50;  // milliseconds of pause between generations

    cout << "Stop the wrigglers by typing any key." << endl;
    cout << "Try making them wiggle exactly 100 times!" << endl;
    this_thread::sleep_for(chrono::seconds(WAIT_TIME));

    // set up the terminal and the pixel matrix feeding it
    Terminal *t = new Terminal(false);  // false: makes hasKey work as expected
    int rows, cols;
    t->getSize(rows, cols);
    PixelMatrix pxm(rows, cols, BG_COLOR);

    // set up the synchronization
    barrier meetup(3);
    mutex lock;

    // set up the worms and their managers and get them all going
    // set up Jake, Jill and their managers
    Wriggler jake;
    ScreenManager jakeManager(&jake, &pxm, &lock, &meetup);
    future<int> jakeHandle = async(&ScreenManager::play, &jakeManager);
    Wiggler jill;
    ScreenManager jillManager(&jill, &pxm, &lock, &meetup);
    future<int> jillHandle = async(&ScreenManager::play, &jillManager);

    // in the main thread wait for a key from the user
    while (!t->hasKey()) {
        this_thread::sleep_for(chrono::milliseconds(THROTTLE)); // pause for human to see
        meetup.arrive_and_wait();  // main thread waits for everyone to render
        t->paint(pxm); // paint the rendered pixel matrix
        pxm.paint(0, 0, rows, cols, BG_COLOR);  // fresh screen
        meetup.arrive_and_wait();  // now release everyone from their second wait
    }
    // tell the wrigglers to stop
    jakeManager.stop.test_and_set();
    jillManager.stop.test_and_set();

    // make sure nobody is stuck at the barrier
    meetup.arrive_and_wait(); // first stop
    meetup.arrive_and_wait(); // second stop

    // keep final screen up for a second
    this_thread::sleep_for(chrono::seconds(WAIT_TIME));

    // get the wrigglers' values
    int jakePlayed = jakeHandle.get();
    int jillPlayed = jillHandle.get();

    delete t;  // destruction of the Terminal object returns the screen to normal shell mode

    cout << "Jake wriggled " << jakePlayed << " times!" << endl;
    cout << "Jill wiggled " << jillPlayed << " times!" << endl;
    return EXIT_SUCCESS;
}


