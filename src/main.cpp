#include <SFML/Graphics.hpp>
#include <deque>
#include <random>
#include <string>

constexpr int CELL_SIZE = 30;
constexpr int GRID_W    = 20;
constexpr int GRID_H    = 20;

enum class State { Waiting, Playing, Dead };

sf::Vector2i randomFood(std::mt19937& rng, const std::deque<sf::Vector2i>& snake) {
    std::uniform_int_distribution<int> distX(0, GRID_W - 1);
    std::uniform_int_distribution<int> distY(0, GRID_H - 1);
    sf::Vector2i pos;
    do {
        pos = {distX(rng), distY(rng)};
    } while (std::find(snake.begin(), snake.end(), pos) != snake.end());
    return pos;
}

void resetGame(std::deque<sf::Vector2i>& snake, sf::Vector2i& direction,
               sf::Vector2i& nextDirection, sf::Vector2i& food,
               int& score, std::mt19937& rng) {
    snake.clear();
    snake.push_front({GRID_W / 2,     GRID_H / 2});
    snake.push_front({GRID_W / 2 - 1, GRID_H / 2});
    snake.push_front({GRID_W / 2 - 2, GRID_H / 2});
    direction     = {1, 0};
    nextDirection = {1, 0};
    score         = 0;
    food          = randomFood(rng, snake);
}

int main() {
    sf::RenderWindow window(
        sf::VideoMode({GRID_W * CELL_SIZE, GRID_H * CELL_SIZE}),
        "Snake Game"
    );
    window.setFramerateLimit(60);

    sf::Font font;
#ifdef _WIN32
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) return 1;
#else
    if (!font.openFromFile("/System/Library/Fonts/Geneva.ttf")) return 1;
#endif

    std::mt19937 rng(std::random_device{}());

    std::deque<sf::Vector2i> snake;
    sf::Vector2i direction, nextDirection, food;
    int score = 0;
    State state = State::Waiting;

    resetGame(snake, direction, nextDirection, food, score, rng);

    sf::Clock clock;
    const float MOVE_INTERVAL = 0.15f;

    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1.f, CELL_SIZE - 1.f));

    sf::Text scoreText(font, "Score: 0", 20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({10.f, 10.f});

    sf::Text gameOverText(font, "GAME OVER\nPress R to restart", 32);
    gameOverText.setFillColor(sf::Color::White);
    {
        auto b = gameOverText.getLocalBounds();
        gameOverText.setOrigin({b.size.x / 2.f, b.size.y / 2.f});
        gameOverText.setPosition({GRID_W * CELL_SIZE / 2.f, GRID_H * CELL_SIZE / 2.f});
    }

    sf::Text waitingText(font, "Press an arrow key to start", 24);
    waitingText.setFillColor(sf::Color(200, 200, 200));
    {
        auto b = waitingText.getLocalBounds();
        waitingText.setOrigin({b.size.x / 2.f, b.size.y / 2.f});
        waitingText.setPosition({GRID_W * CELL_SIZE / 2.f, GRID_H * CELL_SIZE / 2.f});
    }

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto* kp = event->getIf<sf::Event::KeyPressed>()) {
                switch (kp->code) {
                    case sf::Keyboard::Key::Escape:
                        window.close(); break;
                    case sf::Keyboard::Key::R:
                        if (state == State::Dead) {
                            state = State::Waiting;
                            resetGame(snake, direction, nextDirection, food, score, rng);
                            scoreText.setString("Score: 0");
                        }
                        break;
                    case sf::Keyboard::Key::Up:
                        if (direction.y != 1) {
                            nextDirection = {0, -1};
                            if (state == State::Waiting) { direction = nextDirection; state = State::Playing; clock.restart(); }
                        } break;
                    case sf::Keyboard::Key::Down:
                        if (direction.y != -1) {
                            nextDirection = {0,  1};
                            if (state == State::Waiting) { direction = nextDirection; state = State::Playing; clock.restart(); }
                        } break;
                    case sf::Keyboard::Key::Left:
                        if (direction.x != 1) {
                            nextDirection = {-1, 0};
                            if (state == State::Waiting) { direction = nextDirection; state = State::Playing; clock.restart(); }
                        } break;
                    case sf::Keyboard::Key::Right:
                        if (direction.x != -1) {
                            nextDirection = {1,  0};
                            if (state == State::Waiting) { direction = nextDirection; state = State::Playing; clock.restart(); }
                        } break;
                    default: break;
                }
            }
        }

        if (state == State::Playing && clock.getElapsedTime().asSeconds() >= MOVE_INTERVAL) {
            clock.restart();
            direction = nextDirection;

            sf::Vector2i newHead = snake.front() + direction;

            bool wallHit = newHead.x < 0 || newHead.x >= GRID_W ||
                           newHead.y < 0 || newHead.y >= GRID_H;
            bool selfHit = std::find(snake.begin(), snake.end(), newHead) != snake.end();

            if (wallHit || selfHit) {
                state = State::Dead;
            } else {
                snake.push_front(newHead);
                if (newHead == food) {
                    ++score;
                    scoreText.setString("Score: " + std::to_string(score));
                    food = randomFood(rng, snake);
                } else {
                    snake.pop_back();
                }
            }
        }

        window.clear(sf::Color(20, 20, 20));

        cell.setFillColor(sf::Color(220, 80, 80));
        cell.setPosition(sf::Vector2f(food.x * CELL_SIZE, food.y * CELL_SIZE));
        window.draw(cell);

        for (std::size_t i = 0; i < snake.size(); ++i) {
            cell.setPosition(sf::Vector2f(snake[i].x * CELL_SIZE, snake[i].y * CELL_SIZE));
            cell.setFillColor(i == 0 ? sf::Color(100, 220, 100) : sf::Color(60, 160, 60));
            window.draw(cell);
        }

        window.draw(scoreText);

        if (state == State::Dead)
            window.draw(gameOverText);
        if (state == State::Waiting)
            window.draw(waitingText);

        window.display();
    }

    return 0;
}
