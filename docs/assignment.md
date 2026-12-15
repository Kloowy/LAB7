# Final C Project: Breakout (3 persons)

- **Course:** FAF.PC26.1 (Programarea Calculatoarelor, UTM)
- **Team size:** 3 students
- **Maximum score:** 100 points
- **Deadline:** Thursday, 17 December 2026, 12:00 AM

## Task

Build a paddle-and-ball game in which the player destroys bricks, keeps the ball in play, and clears three levels before running out of lives.

## Required Scope

- One paddle, one ball, three fixed brick layouts, normal and two-hit bricks, and one temporary paddle-widening power-up.
- Use rectangles and circles. No multiball, editor, or realistic physics engine is required.

## Technical Requirements

- Write the game in **C** using structs, dynamic memory, functions, loops, and conditions meaningfully. Use strings for menu text and messages.
- Use **raylib** for graphics and input.
- Separate input, updates, and drawing. Use multiple `.c` / `.h` files and avoid putting the entire game in `main()`.
- **Structures:** model every game entity as a struct and group the whole game in one `GameState` struct passed by pointer (no global variables). Use `typedef` and at least one nested struct or enum.
- **Dynamic memory:** entity collections and the game state must be allocated on the heap (`malloc`/`calloc`, and `realloc` where needed). Check every allocation for `NULL`, keep explicit capacity and active count, prevent out-of-bounds access, and free all memory on exit, restart, and level change. Provide `*_create` / `*_destroy` functions per module.
- **Timing:** movement must be driven by elapsed time (`dt`) or fixed update interval. Pausing must stop simulation updates.

## Grading Rubric (100 points)

### Game Features (85 points)

| Feature | Acceptance criteria & point split | Points |
| --- | --- | ---: |
| Paddle controls | Responsive left/right keyboard controls (5); keep paddle inside play area (3) | 8 |
| Ball movement & paddle response | Consistent timed movement (5); bounce off side/top walls and correct penetration (5); vary upward rebound direction by hit position on paddle, with minimum upward component (8) | 18 |
| Brick representation | Heap-allocated array of brick structs sized per level, freed & reallocated on level change, draw active bricks (5); normal and two-hit bricks with distinguishable states (7) | 12 |
| Ball-brick collision resolution | Detect hits and reduce durability once per contact (6); choose and reverse appropriate velocity component (6); resolve overlaps and avoid repeated damage or stuck balls at max speed (6) | 18 |
| Lives & relaunch | Remove exactly one life when ball falls below play area (3); controlled relaunch preserving remaining bricks (2) | 5 |
| Levels & victory | Three distinct predefined layouts (4); advance when cleared and win after third (4) | 8 |
| One power-up | Designated brick releases falling pickup (3); catching widens paddle temporarily (3); restore width after timer and reset correctly on restart (2) | 8 |
| Game states | Start screen (1); pause/resume (2); game-over/win screen and complete restart (2) | 5 |
| Score & HUD | Award score only when a brick is destroyed (2); show score, lives, and current level (1) | 3 |

### Shared Quality Criteria (15 points)

| Criterion | Acceptance criteria & point split | Points |
| --- | --- | ---: |
| C design & reliability | Well-designed structs + `GameState` passed by pointer (2); clear functions & separation (2); checked dynamic memory, safe bounds, no leaks/double-frees on exit and restart (3) | 7 |
| Submission & explanation | README with dependencies, build/run commands, controls (1); test checklist with results, known issues, and Valgrind/ASan memory report (1); contribution table & explanation of main data structures (1) | 3 |
| Git management | Regular meaningful commits from every member (2); feature branches merged into `main`, no single all-in-one commit (2); issues used to track tasks/bugs and referenced from commits/PRs (1) | 5 |

## Team Responsibilities

- **Student 1 (Илья):** Paddle, ball movement, wall and paddle response, life loss, and relaunch.
- **Student 2 (Вова):** Brick data, ball-brick collision resolution, durability, and level progression.
- **Student 3 (Леша):** Power-up behaviour, menus, HUD, pause/restart, and integration/test scenarios.

## Demonstration & Test Checklist

- [ ] Hit the paddle near its centre and near each end; verify different rebound directions.
- [ ] Strike brick sides, tops, and boundaries between adjacent bricks at the maximum allowed speed.
- [ ] Verify that a two-hit brick survives one hit and that sustained overlap does not remove both hits immediately.
- [ ] Lose one ball and verify exactly one lost life; confirm bricks remain unchanged on relaunch.
- [ ] Clear all three layouts and verify victory; lose all lives and verify game over.
- [ ] Catch a power-up near a wall, wait for expiry, then restart while it is active.
- [ ] Change levels and restart repeatedly under a memory checker; confirm the brick array is freed each time with no leaks.
- [ ] Pause and verify that the ball, pickups, and power-up timer stop.
