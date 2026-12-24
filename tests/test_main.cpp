#include <cassert>
#include <cstdio>
#include "enemy.hpp"
#include "types.hpp"
#include<vector>
#include "random.hpp"
#include "raylib.h"
int main()
{
  std::vector<Enemy> enemies;
  Vector2 playerPos = {0,0};

  for (int i = 0; i < 200; i++) spawnEnemy(enemies, playerPos);
  assert(enemies.size() == 200);
  printf("All tests passed\n");
  return 0;
}