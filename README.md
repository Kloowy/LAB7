# PC - LAB7 (Breakout)

Лабораторная работа #7 (Programarea Calculatoarelor, UTM).
Полное условие и рубрика оценивания: [docs/assignment.md](docs/assignment.md).

## Роли и вклад

| Студент | Роль | Модули |
| --- | --- | --- |
| Илья | Student 1 | `paddle`, `ball` (движение, стены, отскок, жизни, перезапуск мяча) |
| Вова | Student 2 | `bricks`, `levels` (динамическая сетка кирпичей, 2-hit, коллизии, 3 уровня) |
| Леша | Student 3 | `powerup`, `ui`, `game`, `main` (бонус расширения, меню, HUD, пауза/рестарт, тест-мод) |

## Зависимости

- GCC (Windows: MSYS2 UCRT64)
- `raylib` (`pacman -S mingw-w64-ucrt-x86_64-raylib` в MSYS2 UCRT64)

## Сборка и запуск

Windows (PowerShell):

```powershell
New-Item -ItemType Directory -Force build | Out-Null
gcc -Wall -Wextra -g -Iinclude src/*.c -o build/app.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\build\app.exe
```

Через `make` (MSYS2 / Linux / macOS):

```bash
make
make run
```

Запуск автотестов модулей S2 и S3:

```powershell
gcc -Wall -Wextra -g -Iinclude tests/test_s2.c src/game.c src/paddle.c src/ball.c src/bricks.c src/levels.c src/powerup.c src/ui.c -o build/test_s2.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm
.\build\test_s2.exe

gcc -Wall -Wextra -g -Iinclude tests/test_s3.c src/game.c src/paddle.c src/ball.c src/bricks.c src/levels.c src/powerup.c src/ui.c -o build/test_s3.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm
.\build\test_s3.exe
```

## Управление

- `ENTER` / `SPACE` - старт игры (и запуск мяча)
- `A` / `D` или `Left` / `Right` - движение платформы
- `P` - пауза / продолжить
- `R` - полный рестарт
- `T` - включить/выключить тестовый режим (`U` - спавн бонуса, `L` - минус жизнь, `K` - след. уровень, `1-3` - выбор уровня, `B` - +100 очков)
- `ESC` - выход

## Как подключиться одногруппникам

1. Склонировать репозиторий:
   ```bash
   git clone https://github.com/Kloowy/LAB7.git
   cd LAB7
   ```
2. Создать свою ветку для работы:
   ```bash
   git checkout -b feature/<твое-имя>
   ```
3. После изменений запушить ветку и открыть Pull Request:
   ```bash
   git add .
   git commit -m "feat: описание изменений"
   git push -u origin feature/<твое-имя>
   ```
