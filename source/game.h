#ifndef GAME_H
#define GAME_H

struct game;

int game_connect(struct game **g);
int game_run(struct game *g);

#endif // GAME_H
