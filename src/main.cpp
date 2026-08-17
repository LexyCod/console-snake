#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib> 
#include <ctime>   
#include <algorithm>
#include <SFML/Window/Keyboard.hpp>

struct GameSettings {
    int width;
    int height;
    int speedMs;
};

struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y; // чтобы точки не совпали
    }
};

enum Direction { UP, DOWN, LEFT, RIGHT };

void generateFruit(Point& fruit, const std::vector<Point>& snake, const GameSettings& settings) {
    while (true) {
        fruit.x = rand() % settings.width;
        fruit.y = rand() % settings.height;

        // Проверяем, не попал ли фрукт на змейку
        bool onSnake = std::any_of(snake.begin(), snake.end(), [&](const Point& part) {
            return part == fruit;
        });

        if (!onSnake) break; // Нашли свободное место
    }
}

bool isOnlyText(const std::string& str) {
    if (str.empty()) return false; 
    for (char const &c : str) {
        if (!std::isalpha(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

void render(const std::vector<Point>& snake, const Point& fruit, const GameSettings& settings) {
    std::cout << "\033[H"; 

    std::string buffer = "";
    buffer.reserve((settings.width + 3) * (settings.height + 2));

    // верхняя граница
    buffer.append(settings.width + 2, '#');
    buffer += "\n";

    for (int i = 0; i < settings.height; i++) {
        buffer += "#"; 
        for (int j = 0; j < settings.width; j++) {
            Point currentTile{j, i};

            if (currentTile == snake.front()) {
                buffer += "O"; // голова
            } else if (currentTile == fruit) {
                buffer += "*"; // фрукт
            } else {
                auto it = std::find(snake.begin() + 1, snake.end(), currentTile);
                if (it != snake.end()) {
                    buffer += "o"; // тело
                } else {
                    buffer += " ";
                }
            }
        }
        buffer += "#\n";
    }

    buffer.append(settings.width + 2, '#');
    buffer += "\n";

    std::cout << buffer << std::flush;
}

int main() {
    std::string diff = "";
    GameSettings settings;

    std::cout << "!CONSOLE SNAKE!\n" << "set difficulty EASY | NORMAL | HARD\n";
    std::cin >> diff;

    if (isOnlyText(diff)) {
        for (char &c : diff) c = std::tolower(static_cast<unsigned char>(c));
    } else {
        diff = "normal";
    }

    if (diff == "easy") {
        std::cout << "easy selected.\n";
        settings.width = 40; settings.height = 20; settings.speedMs = 150; 
    } 
    else if (diff == "normal") {
        std::cout << "normal selected.\n"; 
        settings.width = 30; settings.height = 15; settings.speedMs = 100;
    } 
    else if (diff == "hard") {
        std::cout << "hard selected.\n";

        settings.width = 40; settings.height = 20; settings.speedMs = 60;
    } 
    else {
        std::cout << "not found diff. Set: normal\n";
        settings.width = 30; settings.height = 15; settings.speedMs = 100;
    }

    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif

    srand(static_cast<unsigned int>(time(0))); 
    bool gameOver = false;

    std::vector<Point> snake = {
        {settings.width / 2,     settings.height / 2},
        {settings.width / 2 - 1, settings.height / 2},
        {settings.width / 2 - 2, settings.height / 2}
    };

    Direction dir = RIGHT;
    Point fruit;
    generateFruit(fruit, snake, settings);

    while (!gameOver) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && dir != DOWN) dir = UP;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) && dir != UP) dir = DOWN;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) && dir != RIGHT) dir = LEFT;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) && dir != LEFT) dir = RIGHT;

        Point nextHead = snake.front();
        if (dir == UP) nextHead.y--;
        if (dir == DOWN) nextHead.y++;
        if (dir == LEFT) nextHead.x--;
        if (dir == RIGHT) nextHead.x++;

        if (nextHead.x < 0 || nextHead.x >= settings.width || nextHead.y < 0 || nextHead.y >= settings.height) {
            gameOver = true;
            break; 
        }

        if (std::find(snake.begin(), snake.end(), nextHead) != snake.end()) {
            gameOver = true;
            break;
        }

        snake.insert(snake.begin(), nextHead); 

        if (nextHead == fruit) {
            if (settings.speedMs > 20) {
                settings.speedMs -= 5; 
            }
            generateFruit(fruit, snake, settings); 
        } else {
            snake.pop_back();
        }

        render(snake, fruit, settings);

        std::this_thread::sleep_for(std::chrono::milliseconds(settings.speedMs)); 
    }

    std::cout << "\nGAME OVER! Your score: " << (snake.size() - 3) << "\n";
    return 0;
}
