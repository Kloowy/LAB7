#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    float x;
    float y;
} Vec2;

typedef enum {
    STATE_START = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER,
    STATE_WIN
} ScreenState;

typedef struct {
    Vec2 pos;
    float width;
    float base_width;
    float height;
    float speed;
} Paddle;

typedef struct {
    Vec2 pos;
    Vec2 vel;
    float radius;
    float speed;
    bool attached; // true = сидит на платформе и ждёт Space
} Ball;

typedef struct {
    Vec2 pos;
    float width;
    float height;
    int hp;          // 0 = сломан, 1 = обычный, 2 = двойной
    int max_hp;      // чтобы знать, как красить и сколько очков дать
    bool has_powerup;
} Brick;

typedef struct {
    Brick *items;     // malloc/calloc на куче под каждый уровень
    size_t count;     // сколько кирпичей всего в уровне
    size_t capacity;  // выделенная вместимость
    size_t active;    // сколько живых осталось (0 -> след. уровень)
} BrickGrid;

typedef struct {
    Vec2 pos;
    float width;
    float height;
    float fall_speed;
    bool active;      // летит ли сейчас пикап по экрану
    bool effect_on;   // расширена ли сейчас платформа
    float timer;      // оставшееся время эффекта в секундах
} PowerUp;

typedef struct {
    ScreenState screen;
    int score;
    int lives;
    int current_level; // 0, 1, 2 (всего 3 уровня)
    bool test_mode;    // флаг для демонстрации на защите

    // Все модули живут на куче (создаются через *_create)
    Paddle *paddle;
    Ball *ball;
    BrickGrid *bricks;
    PowerUp *powerup;
} GameState;

#endif
