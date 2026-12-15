#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>

// 2D-вектор: используется для координат и скоростей
typedef struct {
    float x;            // координата / скорость по горизонтали (вправо +)
    float y;            // координата / скорость по вертикали (вниз +)
} Vec2;

// [S1] Платформа игрока
typedef struct {
    Vec2 pos;           // левый верхний угол платформы
    float width;        // текущая ширина (может меняться power-up'ом S3)
    float basewidth;    // базовая ширина для сброса после power-up и рестарта
    float height;       // высота платформы
    float speed;        // скорость движения по горизонтали (px/sec)
} Paddle;

// [S1] Игровой мяч
typedef struct {
    Vec2 pos;           // координаты центра мяча
    Vec2 vel;           // вектор скорости (px/sec)
    float speed;        // постоянный модуль скорости мяча (px/sec)
    float radius;       // радиус мяча
    bool attached;      // true = мяч на платформе и ждёт запуска (Space)
} Ball;

// Текущий экран / состояние игры
typedef enum {
    STATE_MENU,         // стартовый экран
    STATE_PLAYING,      // активная игра
    STATE_PAUSED,       // пауза (обновления остановлены)
    STATE_GAME_OVER,    // проигрыш (жизни закончились)
    STATE_VICTORY       // победа (пройдены все 3 уровня)
} GamePhase;

// [S3] Временное усиление (расширение платформы)
typedef struct {
    int dummy;          // заполнит Студент 3
} Powerup;

// [S2] Один кирпич
typedef struct {
    int dummy;          // заполнит Студент 2
} Brick;

// [S2] Динамический массив кирпичей текущего уровня
typedef struct {
    int dummy;          // заполнит Студент 2
} Brickgrid;

// Общее состояние всей игры (передаётся во все функции по указателю)
typedef struct {
    GamePhase phase;    // текущий экран: меню, игра, пауза, проигрыш, победа
    int score;          // набранные очки
    int lives;          // оставшиеся жизни (старт = 3)
    int current_level;  // текущий уровень: 0, 1 или 2 (всего 3)
    bool test_mode;     // флаг тест-режима для защиты

    // Указатели на все модули (выделяются через malloc/calloc на куче)
    Paddle *paddle;
    Ball *ball;
    Brickgrid *bricks;
    Powerup *powerup;
} GameState;

#endif