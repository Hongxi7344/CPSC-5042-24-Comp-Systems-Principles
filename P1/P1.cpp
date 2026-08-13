/**
 * @file P1.cpp - class exercise to simulate a simple shooting game with worms
 * and bullets each moving and interacting in their own threads.
 * @author Hongxi Zhang
 * @Time: 04/24/2024
 * This simulation involves multiple threads handling game objects like worms
 * and bullets. Collisions are checked, and objects are rendered in a terminal
 * window using threads and synchronization mechanisms like mutex and barrier.
 */


#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <mutex>
#include <barrier>
#include <atomic>
#include "Terminal.h"
#include "PixelMatrix.h"
#include "RGB.h"
#include "Worm.h"
#include "Bullet.h"

using namespace std;

/**
 * Check if there is a collision between a worm and a bullet.
 * @param worm The worm object.
 * @param bullet The bullet object.
 * @return true if there's a collision, false otherwise.
 */
bool checkCollision(const Worm& worm, const Bullet& bullet) {
    return worm.isAlive() && bullet.isAlive() &&
           abs(worm.getRow() - bullet.getRow()) < 5 &&
           abs(worm.getCol() - bullet.getCol()) < 5;
}
/**
 * Main function where game setup and main loop are initialized.
 * @return Execution status.
 */
int main() {
    int rowCount, colCount;
    Terminal terminal;  // Initialize terminal
    terminal.getSize(rowCount, colCount);  // Get terminal size
    // Create PixelMatrix based on terminal size
    PixelMatrix pxm(rowCount, colCount, RGB::TRANSPARENT);

    std::mutex mtx;
    // Create Worms and Bullets
    Worm worms[] = {
            Worm(10, colCount / 2, 3, RGB::GREEN, pxm),
            Worm(4, colCount - 2, 3, RGB::YELLOW, pxm),
            Worm(17, colCount / 2 - 5, 2, RGB::YELLOW, pxm)
    };
    Bullet bullets[] = {
            Bullet(rowCount - 1, colCount / 2, 1, RGB::RED, pxm),
            Bullet(rowCount - 1, colCount - 5, 2, RGB::RED, pxm),
            Bullet(rowCount - 1, colCount / 2 - 30, 3, RGB::RED, pxm)
    };

    // Set up synchronization point for all threads involved
    barrier sync_point(7);

    bool gameRunning = true;

    // Main game loop
    while (gameRunning) {
        std::vector<std::thread> threads;

        // Handle worm movements
        for (auto& worm : worms) {
            threads.emplace_back([&worm, &pxm, &sync_point, &mtx]() {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    worm.move(pxm);
                }
                sync_point.arrive_and_wait();
            });
        }

        // Handle bullet movements
        for (auto& bullet : bullets) {
            threads.emplace_back([&bullet, &pxm, &sync_point, &mtx]() {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    bullet.move(pxm);
                }
                sync_point.arrive_and_wait();
            });
        }

        sync_point.arrive_and_wait();

        // Check collisions between all worms and bullets
        for (auto& worm : worms) {
            for (auto& bullet : bullets) {
                if (checkCollision(worm, bullet)) {
                    std::lock_guard<std::mutex> lock(mtx);
                    worm.clearRender(pxm);
                    bullet.clearRender(pxm);
                    worm.destroy();
                    bullet.destroy();
                }
            }
        }

        // Render all alive game objects
        {
            std::lock_guard<std::mutex> lock(mtx);
            for (auto& worm : worms) if (worm.isAlive()) worm.render(pxm);
            for (auto& bullet : bullets) if (bullet.isAlive()) bullet.render(pxm);
        }

        // Render PixelMatrix to terminal
        terminal.paint(pxm);

        // Check if game should continue
        gameRunning = false;
        for (auto& worm : worms) if (worm.isAlive()) gameRunning = true;
        for (auto& bullet : bullets) if (bullet.isAlive()) gameRunning = true;

        // Wait for all threads to complete
        for (auto& t : threads) {
            if (t.joinable()) {
                t.join();
            }
        }

        // Throttle game speed
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << "Game Over!" << endl;
    return 0;
}

