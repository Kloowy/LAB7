#ifndef CONFIG_H
#define CONFIG_H

// Окно и игровое поле (сверху место под HUD)
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define HUD_HEIGHT 40
#define PLAY_TOP HUD_HEIGHT
#define TARGET_FPS 60
#define MAX_DT 0.05f

// Базовые правила игры
#define STARTING_LIVES 3
#define TOTAL_LEVELS 3
#define SCORE_NORMAL_BRICK 100
#define SCORE_STRONG_BRICK 200

// Параметры бонуса (расширение платформы)
#define POWERUP_WIDTH 36.0f
#define POWERUP_HEIGHT 16.0f
#define POWERUP_FALL_SPEED 180.0f
#define POWERUP_DURATION 8.0f
#define PADDLE_WIDEN_FACTOR 1.5f

// Параметры платформы и мяча [S1]
#define PADDLE_WIDTH 100.0f
#define PADDLE_HEIGHT 16.0f
#define PADDLE_SPEED 500.0f
#define PADDLE_Y (SCREEN_HEIGHT - 35.0f)

#define BALL_RADIUS 8.0f
#define BALL_SPEED 380.0f
#define BALL_MAX_BOUNCE_ANGLE 60.0f

#endif // CONFIG_H
